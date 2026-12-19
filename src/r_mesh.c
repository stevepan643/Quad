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

GPUMesh installMesh(const CPUMesh *mesh) {
    GPUMesh m = {0};
    m.mode         = GL_TRIANGLES;
    m.index_count  = (GLsizei)mesh->ic;
    m.vertex_count = (GLsizei)mesh->vc;
    m.loc_pos = 0;
    m.loc_uv  = 1;
    m.loc_col = 2;

    glGenVertexArrays(1, &m.vao);
    glBindVertexArray(m.vao);

    upload_attrib(&m.vbo_pos, m.loc_pos, mesh->v, mesh->vc, mesh->vs);

    if (mesh->t && mesh->tc)
        upload_attrib(&m.vbo_uv, m.loc_uv, mesh->t, mesh->tc, mesh->ts);

    if (mesh->c && mesh->cc)
        upload_attrib(&m.vbo_col, m.loc_col, mesh->c, mesh->cc, mesh->cs);

    if (mesh->i && mesh->ic) {
        glGenBuffers(1, &m.ebo);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     (GLsizeiptr)(mesh->ic * sizeof(unsigned int)),
                     mesh->i, GL_STATIC_DRAW);
    }

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    return m;
}

void uninstallMesh(const GPUMesh *mesh) {
    glDeleteVertexArrays(1, &mesh->vao);
    if (mesh->vbo_pos) glDeleteBuffers(1, &mesh->vbo_pos);
    if (mesh->vbo_uv)  glDeleteBuffers(1, &mesh->vbo_uv);
    if (mesh->vbo_col) glDeleteBuffers(1, &mesh->vbo_col);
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



void freeCPUMesh(CPUMesh *mesh) {
    if (!mesh) return;
    free(mesh->v);  mesh->v = NULL;
    free(mesh->t);  mesh->t = NULL;
    free(mesh->c);  mesh->c = NULL;
    free(mesh->i);  mesh->i = NULL;
    mesh->vc = mesh->tc = mesh->cc = mesh->ic = 0;
}