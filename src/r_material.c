/* 
 * r_material.cpp
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#include "r_material.h"

Material newMaterial(void) {
    Material m = {
        .baseColor = {.5f, .5f, .5f},
        .roughness = 1.f,
        .metallic  = 0.f,
        .alpha     = 1.f,
        .albedoMap = 0, .normalMap = 0, .roughnessMap = 0
    };
    return m;
}

static GLuint g_whiteTex = 0;
GLuint getWhiteTexture(void) {
    if (g_whiteTex) return g_whiteTex;
    unsigned char px[4] = {255, 255, 255, 255};
    glGenTextures(1, &g_whiteTex);
    glBindTexture(GL_TEXTURE_2D, g_whiteTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    return g_whiteTex;
}

void useMaterial(const Shader *shader, const Material *m) {
    if (shader->loc_baseColor != -1)
        glUniform3fv(shader->loc_baseColor, 1, m->baseColor);
    if (shader->loc_roughness != -1)
        glUniform1f(shader->loc_roughness, m->roughness);
    if (shader->loc_metallic != -1)
        glUniform1f(shader->loc_metallic, m->metallic);
    if (shader->loc_alpha != -1)
        glUniform1f(shader->loc_alpha, m->alpha);

    const GLuint white = getWhiteTexture();
    glActiveTexture(GL_TEXTURE0 + TEX_UNIT_ALBEDO);
    glBindTexture(GL_TEXTURE_2D, m->albedoMap.id ? m->albedoMap.id : white);
    glActiveTexture(GL_TEXTURE0 + TEX_UNIT_NORMAL);
    glBindTexture(GL_TEXTURE_2D, m->normalMap.id ? m->normalMap.id : white);
    glActiveTexture(GL_TEXTURE0 + TEX_UNIT_ROUGHNESS);
    glBindTexture(GL_TEXTURE_2D, m->roughnessMap.id ? m->roughnessMap.id : white);
}