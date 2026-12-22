/* 
 * re_material.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/22/2026
 */

#ifndef QUAD_RE_MATERIAL_H
#define QUAD_RE_MATERIAL_H

#include <stdbool.h>

#include "re_key.h"
#include "../render/material_types.h"

typedef struct {
    float baseColor[3];
    float roughness;
    float metallic;
    float alpha;

    CPUTextureKey albedoMap;
    CPUTextureKey normalMap;
    CPUTextureKey roughnessMap;
    CPUTextureKey specularMap;

    AlphaMode alphaMode;
    bool doubleSided;
} CPUMaterial;

CPUMaterial newCPUMaterial(void);

#endif //QUAD_RE_MATERIAL_H
