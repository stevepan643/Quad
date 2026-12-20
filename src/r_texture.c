/* 
 * r_texture.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#include "r_texture.h"

#include "g_error.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

Result loadCPUTexture(const char *path, CPUTexture *texture) {
    if (path == NULL) return RESULT_ERR_NULL_POINTER;
    if (texture == NULL) return RESULT_ERR_NULL_POINTER;

    stbi_set_flip_vertically_on_load(1);

    uint8_t *data = stbi_load(path, &texture->w, &texture->h, &texture->channels, 4);
    if (data == NULL) return RESULT_ERR_IO_OPEN;

    texture->data = data;

    return RESULT_OK;
}
void   releaseCPUTexture(const CPUTexture *texture) {
    if (texture == NULL) return;
    if (texture->data == NULL) return;
    stbi_image_free(texture->data);
}

Result loadGPUTexture(const CPUTexture *cpu, GPUTexture *gpu, const TextureOptions options) {
    if (cpu == NULL || gpu == NULL) return RESULT_ERR_NULL_POINTER;

    glGenTextures(1, &gpu->id);
    glBindTexture(GL_TEXTURE_2D, gpu->id);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
        cpu->w, cpu->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, cpu->data);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, options.wrapS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, options.wrapT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, options.minFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, options.magFilter);

    if (options.generateMipmap)
        glGenerateMipmap(GL_TEXTURE_2D);

    return RESULT_OK;
}
void   releaseGPUTexture(GPUTexture *gpu) {
    if (gpu == NULL) return;
    glDeleteTextures(1, &gpu->id);
}