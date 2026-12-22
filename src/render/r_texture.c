/* 
 * r_texture.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#include "render/r_texture.h"

#include <stdio.h>

void   releaseGPUTexture(GPUTexture *gpu) {
    if (gpu == NULL) return;
    glDeleteTextures(1, &gpu->id);
}