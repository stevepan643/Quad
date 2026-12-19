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
    GLuint id;
} Texture;

typedef struct {
    GLenum minFilter;
    GLenum magFilter;
    GLenum wrapS;
    GLenum wrapT;
    bool   generateMipmap;
} TextureOptions;

#define TEXTURE_OPTIONS_WORLD ((TextureOptions){ \
.minFilter = GL_LINEAR_MIPMAP_LINEAR, \
.magFilter = GL_LINEAR, \
.wrapS = GL_REPEAT, \
.wrapT = GL_REPEAT, \
.generateMipmap = true \
})

#define TEXTURE_OPTIONS_PIXEL ((TextureOptions){ \
.minFilter = GL_NEAREST, \
.magFilter = GL_NEAREST, \
.wrapS = GL_CLAMP_TO_EDGE, \
.wrapT = GL_CLAMP_TO_EDGE, \
.generateMipmap = false \
})

#define TEXTURE_OPTIONS_PIXEL_WORLD ((TextureOptions){ \
.minFilter = GL_NEAREST_MIPMAP_NEAREST, \
.magFilter = GL_NEAREST, \
.wrapS = GL_CLAMP_TO_EDGE, \
.wrapT = GL_CLAMP_TO_EDGE, \
.generateMipmap = true \
})

Result loadTexture(const char *path, Texture *texture, TextureOptions options);
void unloadTexture(Texture *texture);

#endif