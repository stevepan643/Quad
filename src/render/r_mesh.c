/*
 * r_mesh.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 *
 * This file is part of Quad.
 * Created at 12/18/2026
 */
#include "render/r_mesh.h"

void releaseGPUMesh(const GPUMesh *mesh) {
    glDeleteVertexArrays(1, &mesh->vao);
    if (mesh->vbo_pos) glDeleteBuffers(1, &mesh->vbo_pos);
    if (mesh->vbo_uv)  glDeleteBuffers(1, &mesh->vbo_uv);
    if (mesh->vbo_color) glDeleteBuffers(1, &mesh->vbo_color);
    if (mesh->vbo_normal) glDeleteBuffers(1, &mesh->vbo_normal);
    if (mesh->ebo)     glDeleteBuffers(1, &mesh->ebo);
}

void drawMesh(const GPUMesh *mesh) {
    glBindVertexArray(mesh->vao);
    if (mesh->ebo)
        glDrawElements(mesh->mode, mesh->index_count, GL_UNSIGNED_INT, (void *)0);
    else
        glDrawArrays(mesh->mode, 0, mesh->vertex_count);
    glBindVertexArray(0);
}