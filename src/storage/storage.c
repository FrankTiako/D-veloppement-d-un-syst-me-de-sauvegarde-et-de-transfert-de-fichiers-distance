#define _POSIX_C_SOURCE 200809L

#include "storage.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdint.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#ifdef _WIN32
#include <io.h>
#include <windows.h>
#endif

#define STORAGE_NAME_MAX 255
#define STORAGE_PATH_MAX 4096
#define TEMP_PREFIX ".upload_tmp_"

typedef struct {
    FILE *file;
    char temp_path[STORAGE_PATH_MAX];
    char final_path[STORAGE_PATH_MAX];
} storage_handle;

static char storage_root[STORAGE_PATH_MAX];
static unsigned long temp_counter = 0;
static int storage_ready = 0;

static int make_path(char *out, size_t capacity, const char *name)
{
    int result = snprintf(out, capacity, "%s/%s", storage_root, name);

    if (result < 0 || (size_t)result >= capacity)
        return RB_ERR_TOO_LARGE;

    return RB_OK;
}

/* Initialize the authorized storage directory. */
int storage_init(const char *root_dir)
{
    struct stat info;

    if (root_dir == NULL || root_dir[0] == '\0')
        return RB_ERR_ARG;

    if (strlen(root_dir) >= sizeof(storage_root))
        return RB_ERR_TOO_LARGE;

#ifdef _WIN32
    if (mkdir(root_dir) != 0 && errno != EEXIST)
        return RB_ERR_IO;
#else
    if (mkdir(root_dir, 0700) != 0 && errno != EEXIST)
        return RB_ERR_IO;
#endif

    if (stat(root_dir, &info) != 0 || !S_ISDIR(info.st_mode))
        return RB_ERR_IO;

    strcpy(storage_root, root_dir);
    storage_ready = 1;

    return RB_OK;
}

/* Reject unsafe logical filenames. */
int storage_validate_name(const char *logical_name)
{
    size_t length;

    if (logical_name == NULL || logical_name[0] == '\0')
        return RB_ERR_BAD_NAME;

    length = strlen(logical_name);

    if (length > STORAGE_NAME_MAX)
        return RB_ERR_BAD_NAME;

    if (strcmp(logical_name, ".") == 0 ||
        strcmp(logical_name, "..") == 0)
        return RB_ERR_BAD_NAME;

    for (size_t i = 0; i < length; i++) {
        unsigned char c = (unsigned char)logical_name[i];

        if (c < 32 || c == 127 ||
            c == '/' || c == '\\' || c == ':')
            return RB_ERR_BAD_NAME;
    }

    return RB_OK;
}

/* Check whether a regular stored file exists. */
int storage_exists(const char *logical_name)
{
    char path[STORAGE_PATH_MAX];
    struct stat info;

    if (!storage_ready)
        return RB_ERR_INTERNAL;

    if (storage_validate_name(logical_name) != RB_OK)
        return RB_ERR_BAD_NAME;

    if (make_path(path, sizeof(path), logical_name) != RB_OK)
        return RB_ERR_TOO_LARGE;

    if (stat(path, &info) == 0)
        return S_ISREG(info.st_mode) ? RB_OK : RB_ERR_IO;

    return errno == ENOENT ? RB_ERR_NOT_FOUND : RB_ERR_IO;
}

/* Begin an upload using a unique temporary file. */
int storage_begin(const char *logical_name, void **handle)
{
    storage_handle *h;
    char temp_name[128];
    int fd = -1;
    int result;

    if (!storage_ready || handle == NULL)
        return RB_ERR_ARG;

    *handle = NULL;

    result = storage_validate_name(logical_name);
    if (result != RB_OK)
        return result;

    h = calloc(1, sizeof(*h));
    if (h == NULL)
        return RB_ERR_NOMEM;

    result = make_path(h->final_path, sizeof(h->final_path),
                       logical_name);

    if (result != RB_OK) {
        free(h);
        return result;
    }

    for (int attempt = 0; attempt < 100; attempt++) {
        snprintf(temp_name, sizeof(temp_name),
                 TEMP_PREFIX "%ld_%lu.tmp",
                 (long)getpid(), ++temp_counter);

        result = make_path(h->temp_path, sizeof(h->temp_path),
                           temp_name);

        if (result != RB_OK) {
            free(h);
            return result;
        }

        fd = open(h->temp_path, O_WRONLY | O_CREAT | O_EXCL, 0600);

        if (fd >= 0)
            break;

        if (errno != EEXIST) {
            free(h);
            return RB_ERR_IO;
        }
    }

    if (fd < 0) {
        free(h);
        return RB_ERR_IO;
    }

    h->file = fdopen(fd, "wb");

    if (h->file == NULL) {
        close(fd);
        unlink(h->temp_path);
        free(h);
        return RB_ERR_IO;
    }

    *handle = h;

    return RB_OK;
}

/* Write a block of data to the temporary file. */
int storage_write(void *handle, const void *data, size_t len)
{
    storage_handle *h = handle;

    if (h == NULL || h->file == NULL ||
        (data == NULL && len != 0))
        return RB_ERR_ARG;

    if (len == 0)
        return RB_OK;

    if (fwrite(data, 1, len, h->file) != len)
        return RB_ERR_IO;

    return RB_OK;
}

/* Publish the completed file without overwriting an existing file. */
int storage_commit(void *handle)
{
    storage_handle *h = handle;
    int fd;

    if (h == NULL || h->file == NULL)
        return RB_ERR_ARG;

    if (fflush(h->file) != 0) {
        storage_abort(h);
        return RB_ERR_IO;
    }

    fd = fileno(h->file);

#ifdef _WIN32
    if (_commit(fd) != 0) {
#else
    if (fsync(fd) != 0) {
#endif
        storage_abort(h);
        return RB_ERR_IO;
    }

    if (fclose(h->file) != 0) {
        h->file = NULL;
        unlink(h->temp_path);
        free(h);
        return RB_ERR_IO;
    }

    h->file = NULL;

#ifdef _WIN32

    /* MoveFileA fails if the destination already exists. */
    if (!MoveFileA(h->temp_path, h->final_path)) {
        DWORD error = GetLastError();

        unlink(h->temp_path);
        free(h);

        return (error == ERROR_ALREADY_EXISTS ||
                error == ERROR_FILE_EXISTS)
               ? RB_ERR_EXISTS : RB_ERR_IO;
    }

#else

    /* link() prevents overwriting an existing destination. */
    if (link(h->temp_path, h->final_path) != 0) {
        int error = errno;

        unlink(h->temp_path);
        free(h);

        return error == EEXIST ? RB_ERR_EXISTS : RB_ERR_IO;
    }

    if (unlink(h->temp_path) != 0) {
        free(h);
        return RB_ERR_IO;
    }

#endif

    free(h);
    return RB_OK;
}

/* Cancel an upload and remove its temporary file. */
void storage_abort(void *handle)
{
    storage_handle *h = handle;

    if (h == NULL)
        return;

    if (h->file != NULL)
        fclose(h->file);

    unlink(h->temp_path);
    free(h);
}

/* Open a stored regular file for reading. */
int storage_open_read(const char *logical_name, void **handle,
                      uint64_t *size)
{
    storage_handle *h;
    char path[STORAGE_PATH_MAX];
    struct stat info;
    int flags = O_RDONLY;
    int fd;

    if (!storage_ready || handle == NULL || size == NULL)
        return RB_ERR_ARG;

    *handle = NULL;
    *size = 0;

    if (storage_validate_name(logical_name) != RB_OK)
        return RB_ERR_BAD_NAME;

    if (make_path(path, sizeof(path), logical_name) != RB_OK)
        return RB_ERR_TOO_LARGE;

#ifdef O_NOFOLLOW
    flags |= O_NOFOLLOW;
#endif

    fd = open(path, flags);

    if (fd < 0)
        return errno == ENOENT ? RB_ERR_NOT_FOUND : RB_ERR_IO;

    if (fstat(fd, &info) != 0 || !S_ISREG(info.st_mode)) {
        close(fd);
        return RB_ERR_IO;
    }

    h = calloc(1, sizeof(*h));

    if (h == NULL) {
        close(fd);
        return RB_ERR_NOMEM;
    }

    h->file = fdopen(fd, "rb");

    if (h->file == NULL) {
        close(fd);
        free(h);
        return RB_ERR_IO;
    }

    *size = (uint64_t)info.st_size;
    *handle = h;

    return RB_OK;
}

/* Read a block from an opened file. */
int storage_read(void *handle, void *buf, size_t cap, size_t *nread)
{
    storage_handle *h = handle;

    if (h == NULL || h->file == NULL ||
        buf == NULL || nread == NULL)
        return RB_ERR_ARG;

    *nread = fread(buf, 1, cap, h->file);

    if (ferror(h->file))
        return RB_ERR_IO;

    return RB_OK;
}

/* Close an opened file. */
void storage_close(void *handle)
{
    storage_handle *h = handle;

    if (h == NULL)
        return;

    if (h->file != NULL)
        fclose(h->file);

    free(h);
}

/* List regular files in the authorized storage directory. */
int storage_list(storage_entry **entries, size_t *count)
{
    DIR *directory;
    struct dirent *item;
    storage_entry *result = NULL;
    size_t used = 0;

    if (!storage_ready || entries == NULL || count == NULL)
        return RB_ERR_ARG;

    *entries = NULL;
    *count = 0;

    directory = opendir(storage_root);

    if (directory == NULL)
        return RB_ERR_IO;

    while ((item = readdir(directory)) != NULL) {
        char path[STORAGE_PATH_MAX];
        struct stat info;
        storage_entry *grown;

        if (storage_validate_name(item->d_name) != RB_OK)
            continue;

        if (strncmp(item->d_name, TEMP_PREFIX,
                    strlen(TEMP_PREFIX)) == 0)
            continue;

        if (make_path(path, sizeof(path), item->d_name) != RB_OK)
            continue;

        if (stat(path, &info) != 0 || !S_ISREG(info.st_mode))
            continue;

        grown = realloc(result, (used + 1) * sizeof(*result));

        if (grown == NULL) {
            free(result);
            closedir(directory);
            return RB_ERR_NOMEM;
        }

        result = grown;

        strcpy(result[used].name, item->d_name);
        result[used].size = (uint64_t)info.st_size;

        used++;
    }

    closedir(directory);

    *entries = result;
    *count = used;

    return RB_OK;
}

/* Release the list returned by storage_list(). */
void storage_list_free(storage_entry *entries)
{
    free(entries);
}