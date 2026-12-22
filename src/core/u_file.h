/* 
 * u_file.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/18/2026
 */

#ifndef QUAD_U_FILE_H
#define QUAD_U_FILE_H

#include "g_error.h"
#include <stddef.h>

// char *readFile(const char *fileName);

Result readFile(const char *fileName, char **content, size_t *length);

#endif //QUAD_U_FILE_H
