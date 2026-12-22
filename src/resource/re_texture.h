/* 
 * re_texture.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/22/2026
 */

#ifndef QUAD_RE_TEXTURE_H
#define QUAD_RE_TEXTURE_H
#include <stdbool.h>
#include <stdint.h>

#include "../core/g_error.h"
#include "../render/r_texture.h"
#include "glad/glad.h"

typedef struct {
    uint8_t *data;
    int w, h;
    int channels;
} CPUTexture;

typedef struct {
    GLint minFilter;
    GLint magFilter;
    GLint wrapS;
    GLint wrapT;
    bool generateMipmap;
} TextureOptions;

/* TODO: multiple CPU texture import methods */
Result loadCPUTexture(const char *path, CPUTexture *texture);
void   releaseCPUTexture(const CPUTexture *texture);

Result loadGPUTexture(const CPUTexture *cpu, GPUTexture *gpu, TextureOptions options);

#endif //QUAD_RE_TEXTURE_H
