/* 
 * re_material.cpp
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/22/2026
 */

#include "re_material.h"

CPUMaterial newCPUMaterial(void) {
    const CPUMaterial m = {
        .baseColor = {0.5f, 0.5f, 0.5f},
        .roughness = 1.0f,
        .metallic = 0.0f,
        .alpha = 1.0f,
        .albedoMap = GPUTextureKeyNone,
        .normalMap = GPUTextureKeyNone,
        .roughnessMap = GPUTextureKeyNone,
        .alphaMode = ALPHA_MODE_OPAQUE,
        .doubleSided = false,
    };
    return m;
}
