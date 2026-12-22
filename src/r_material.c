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

void useMaterial(const Shader *shader, const GPUMaterial *m) {
    if (shader->loc_baseColor != -1)
        glUniform3fv(shader->loc_baseColor, 1, m->baseColor);
    if (shader->loc_roughness != -1)
        glUniform1f(shader->loc_roughness, m->roughness);
    if (shader->loc_metallic != -1)
        glUniform1f(shader->loc_metallic, m->metallic);
    if (shader->loc_alpha != -1)
        glUniform1f(shader->loc_alpha, m->alpha);

    glActiveTexture(GL_TEXTURE0 + TEX_UNIT_ALBEDO);
    glBindTexture(GL_TEXTURE_2D, m->albedoMap->id);

    glActiveTexture(GL_TEXTURE0 + TEX_UNIT_NORMAL);
    glBindTexture(GL_TEXTURE_2D, m->normalMap->id);

    glActiveTexture(GL_TEXTURE0 + TEX_UNIT_ROUGHNESS);
    glBindTexture(GL_TEXTURE_2D, m->roughnessMap->id);

    glActiveTexture(GL_TEXTURE0 + TEX_UNIT_SPECULAR);
    glBindTexture(GL_TEXTURE_2D, m->specularMap->id);
}
