/* 
 * r_mesh.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/18/2026
 */

#ifndef QUAD_R_MESH_H
#define QUAD_R_MESH_H

#include <glad/glad.h>
#include <stddef.h>

#include "g_error.h"

typedef struct {
    float    *positions;   /* 3 count = vc */
    float    *uvs;         /* 2 count = vc */
    float    *colors;      /* 4 count = vc */
    uint32_t *indices;     /*   count = ic */

    size_t vc;
    size_t ic;
} CPUMesh;

typedef struct {
    GLuint vao;
    GLuint vbo_pos;
    GLuint vbo_uv;
    GLuint vbo_color;
    GLuint ebo;
    GLsizei index_count;
    GLsizei vertex_count;
    GLenum  mode;
    int loc_pos, loc_uv, loc_col;
} GPUMesh;

void releaseCPUMesh(CPUMesh *mesh);

Result loadGPUMesh(const CPUMesh *cpu, GPUMesh *gpu);
void releaseGPUMesh(const GPUMesh *mesh);

void   drawMesh(const GPUMesh *mesh);

#endif /* QUAD_R_MESH_H */
