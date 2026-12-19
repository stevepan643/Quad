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

typedef struct {
    float *v;           /* vertex positions */
    size_t vs;          /* components per vertex (usually 3 or 2) */
    size_t vc;          /* vertex count */
    float *t;           /* texture coords, can be NULL */
    size_t ts;          /* components per texcoord (usually 2) */
    size_t tc;          /* texcoord count (== vc when present) */
    float *c;           /* color, can be NULL */
    size_t cs;          /* components per color (3 or 4) */
    size_t cc;          /* color count (== vc when present) */
    unsigned int *i;    /* indices, nonnull */
    size_t ic;          /* index count */
} CPUMesh;

typedef struct {
    GLuint vao;
    GLuint vbo_pos;
    GLuint vbo_uv;
    GLuint vbo_col;
    GLuint ebo;
    GLsizei index_count;
    GLsizei vertex_count;
    GLenum  mode;
    int loc_pos, loc_uv, loc_col;
} GPUMesh;

void freeCPUMesh(CPUMesh *mesh);

GPUMesh installMesh(const CPUMesh *mesh);
void   uninstallMesh(const GPUMesh *mesh);
void   drawMesh(const GPUMesh *mesh);

#endif /* QUAD_R_MESH_H */
