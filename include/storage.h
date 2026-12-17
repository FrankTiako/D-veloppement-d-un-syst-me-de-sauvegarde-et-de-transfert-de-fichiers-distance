#ifndef STORAGE_H
#define STORAGE_H

#include <stddef.h>
#include <stdint.h>
#include "errors.h"

typedef struct {
    char name[256];
    uint64_t size;
} storage_entry;

int storage_init(const char *root_dir);
int storage_validate_name(const char *logical_name);
int storage_exists(const char *logical_name);

int storage_begin(const char *logical_name, void **handle);
int storage_write(void *handle, const void *data, size_t len);
int storage_commit(void *handle);
void storage_abort(void *handle);

int storage_open_read(const char *logical_name, void **handle,
                      uint64_t *size);
int storage_read(void *handle, void *buf, size_t cap, size_t *nread);
void storage_close(void *handle);

int storage_list(storage_entry **entries, size_t *count);
void storage_list_free(storage_entry *entries);

#endif