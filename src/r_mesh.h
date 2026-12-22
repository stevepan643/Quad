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

typedef struct {
    GLuint vao;
    GLuint vbo_pos;
    GLuint vbo_uv;
    GLuint vbo_color;
    GLuint vbo_normal;
    GLuint ebo;
    GLsizei index_count;
    GLsizei vertex_count;
    GLenum  mode;
    int loc_pos, loc_uv, loc_col, loc_norm;
} GPUMesh;

void releaseGPUMesh(const GPUMesh *mesh);
void drawMesh(const GPUMesh *mesh);

#endif /* QUAD_R_MESH_H */
