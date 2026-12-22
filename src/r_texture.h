/*
 * r_texture.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 *
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_R_TEXTURE_H
#define QUAD_R_TEXTURE_H

#include "glad/glad.h"

typedef struct {
    GLuint id;
} GPUTexture;

void   releaseGPUTexture(GPUTexture *gpu);

#endif