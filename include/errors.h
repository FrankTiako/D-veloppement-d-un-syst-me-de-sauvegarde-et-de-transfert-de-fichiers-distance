#ifndef ERRORS_H
#define ERRORS_H

typedef enum {
    RB_OK = 0,
    RB_ERR_ARG,
    RB_ERR_NET,
    RB_ERR_CLOSED,
    RB_ERR_IO,
    RB_ERR_PROTO,
    RB_ERR_NOT_FOUND,
    RB_ERR_EXISTS,
    RB_ERR_BAD_NAME,
    RB_ERR_TOO_LARGE,
    RB_ERR_INCOMPLETE,
    RB_ERR_INTEGRITY,
    RB_ERR_NOMEM,
    RB_ERR_INTERNAL
} rb_status;

const char *rb_strerror(int code);

#endif