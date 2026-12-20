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

#include "g_error.h"
#include "glad/glad.h"
#include <stdbool.h>

typedef struct {
    uint8_t *data;
    int w, h;
    int channels;
} CPUTexture;

typedef struct {
    GLuint id;
} GPUTexture;

typedef struct {
    GLint minFilter;
    GLint magFilter;
    GLint wrapS;
    GLint wrapT;
    bool   generateMipmap;
} TextureOptions;

Result loadCPUTexture(const char *path, CPUTexture *texture);
void   releaseCPUTexture(const CPUTexture *texture);

Result loadGPUTexture(const CPUTexture *cpu, GPUTexture *gpu, TextureOptions options);
void   releaseGPUTexture(GPUTexture *gpu);

#endif