/* 
 * g_error.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_G_ERROR_H
#define QUAD_G_ERROR_H

typedef enum {
    RESULT_OK = 0,
    RESULT_ERR_INVALID_ARG,
    RESULT_ERR_NULL_POINTER,
    RESULT_ERR_IO_OPEN,
    RESULT_ERR_IO_READ,
    RESULT_ERR_IO_SEEK,
    RESULT_ERR_MEM_ALLOC,
    RESULT_ERR_MEM_REALLOC,
    RESULT_ERR_ARRAY_GROW
} Result;

#endif //QUAD_G_ERROR_H
