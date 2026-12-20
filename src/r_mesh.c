/*
 * r_mesh.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 *
 * This file is part of Quad.
 * Created at 12/18/2026
 */
#include "r_mesh.h"

#include <stdlib.h>

static void upload_attrib(GLuint *vbo, GLint loc, const float *data,
                          size_t count, size_t comps) {
    if (!data || count == 0 || comps == 0 || comps > 4) {
        *vbo = 0;
        return;
    }
    glGenBuffers(1, vbo);
    glBindBuffer(GL_ARRAY_BUFFER, *vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(count * comps * sizeof(float)),
                 data, GL_STATIC_DRAW);
    glEnableVertexAttribArray((GLuint)loc);
    glVertexAttribPointer((GLuint)loc, (GLint)comps, GL_FLOAT, GL_FALSE, 0, (void *)0);
}

void releaseCPUMesh(CPUMesh *mesh) {
    if (!mesh) return;
    free(mesh->positions);  mesh->positions = NULL;
    free(mesh->uvs);  mesh->uvs = NULL;
    free(mesh->colors);  mesh->colors = NULL;
    free(mesh->indices);  mesh->indices = NULL;
    mesh->vc = mesh->ic = 0;
}

Result loadGPUMesh(const CPUMesh *cpu, GPUMesh *gpu) {
    gpu->mode         = GL_TRIANGLES;
    gpu->index_count  = (GLsizei)cpu->ic;
    gpu->vertex_count = (GLsizei)cpu->vc;
    gpu->loc_pos = 0;
    gpu->loc_uv  = 1;
    gpu->loc_col = 2;

    glGenVertexArrays(1, &gpu->vao);
    glBindVertexArray(gpu->vao);

    upload_attrib(&gpu->vbo_pos, gpu->loc_pos, cpu->positions, cpu->vc, 3);

    if (cpu->uvs)
        upload_attrib(&gpu->vbo_uv, gpu->loc_uv, cpu->uvs, cpu->vc, 2);

    if (cpu->colors)
        upload_attrib(&gpu->vbo_color, gpu->loc_col, cpu->colors, cpu->vc, 4);

    if (cpu->indices) {
        glGenBuffers(1, &gpu->ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, gpu->ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     (GLsizeiptr)(cpu->ic * sizeof(unsigned int)),
                     cpu->indices, GL_STATIC_DRAW);
    }

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    return RESULT_OK;
}
void releaseGPUMesh(const GPUMesh *mesh) {
    glDeleteVertexArrays(1, &mesh->vao);
    if (mesh->vbo_pos) glDeleteBuffers(1, &mesh->vbo_pos);
    if (mesh->vbo_uv)  glDeleteBuffers(1, &mesh->vbo_uv);
    if (mesh->vbo_color) glDeleteBuffers(1, &mesh->vbo_color);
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