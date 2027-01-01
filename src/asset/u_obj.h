/* 
 * u_obj.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_U_OBJ_H
#define QUAD_U_OBJ_H


#include "../resource/re_mesh.h"

int loadObjMesh(const char *path, CPUMesh *out, char *errbuf, size_t errbuf_size);

Result loadObjMesh_(const char *path, CPUMesh *out);

#endif //QUAD_U_OBJ_H
