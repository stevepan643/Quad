/* 
 * re_mesh.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/22/2026
 */

#ifndef QUAD_RE_MESH_H
#define QUAD_RE_MESH_H
#include <stdint.h>
#include <stddef.h>

#include "../core/g_error.h"
#include "../render/r_mesh.h"

typedef struct {
    float    *positions;   /* 3 * vc */
    float    *uvs;         /* 2 * vc, optional */
    float    *colors;      /* 4 * vc, optional */
    float    *normals;     /* 3 * vc, optional */
    uint32_t *indices;     /* ic, optional */

    size_t vc;
    size_t ic;
} CPUMesh;

void   releaseCPUMesh(CPUMesh *mesh);
Result loadGPUMesh(const CPUMesh *cpu, GPUMesh *gpu);

#endif //QUAD_RE_MESH_H
