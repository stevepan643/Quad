/* 
 * r_material.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_R_MATERIAL_H
#define QUAD_R_MATERIAL_H

#include "r_shader.h"
#include "r_texture.h"

#include "cglm/cglm.h"

typedef struct {
    float baseColor[3];
    float roughness;
    float metallic;
    float alpha;

    const GPUTexture *albedoMap;
    const GPUTexture *normalMap;
    const GPUTexture *roughnessMap;
} Material;

Material newMaterial(void);

void useMaterial(const Shader *shader, const Material *m);

#endif //QUAD_R_MATERIAL_H
