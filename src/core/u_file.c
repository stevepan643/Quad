/* 
 * u_file.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/18/2026
 */

#include "u_file.h"

#include <stdio.h>
#include <stdlib.h>

Result readFile(const char *fileName, char **content, size_t *length) {
    FILE *f = NULL;
    char *buffer = NULL;
    Result result = RESULT_OK;

    if (!fileName || !content) {
        return RESULT_ERR_INVALID_ARG;
    }

    f = fopen(fileName, "rb");
    if (!f) {
        result = RESULT_ERR_IO_OPEN;
        goto cleanup;
    }

    if (fseek(f, 0, SEEK_END) != 0) {
        result = RESULT_ERR_IO_SEEK;
        goto cleanup;
    }
    long fsize = ftell(f);
    if (fsize < 0) {
        result = RESULT_ERR_IO_SEEK;
        goto cleanup;
    }
    rewind(f);

    buffer = malloc((size_t) fsize + 1);
    if (!buffer) {
        result = RESULT_ERR_OUT_OF_MEMORY;
        goto cleanup;
    }

    if (fread(buffer, 1, (size_t) fsize, f) != (size_t) fsize) {
        result = RESULT_ERR_IO_READ;
        goto cleanup;
    }
    buffer[fsize] = '\0';

    *content = buffer;
    if (length != NULL) *length = (size_t) fsize;
    buffer = NULL;

cleanup:
    if (f) fclose(f);
    free(buffer);
    return result;
}
