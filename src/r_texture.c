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

Result loadTexture(const char *path, Texture *texture, TextureOptions options) {
    if (!path || !texture) return RESULT_ERR_INVALID_ARG;
    texture->id = 0;

    if (options.magFilter != GL_NEAREST && options.magFilter != GL_LINEAR)
        return RESULT_ERR_INVALID_ARG;

    bool minUsesMipmap = false;
    switch (options.minFilter) {
        case GL_NEAREST:
        case GL_LINEAR:
            break;
        case GL_NEAREST_MIPMAP_NEAREST:
        case GL_LINEAR_MIPMAP_NEAREST:
        case GL_NEAREST_MIPMAP_LINEAR:
        case GL_LINEAR_MIPMAP_LINEAR:
            minUsesMipmap = true;
            break;
        default:
            return RESULT_ERR_INVALID_ARG;
    }

    int w, h, channels;
    stbi_set_flip_vertically_on_load(1);
    unsigned char *data = stbi_load(path, &w, &h, &channels, 4);
    if (!data) return RESULT_ERR_IO_OPEN;

    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, data);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, options.wrapS);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, options.wrapT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, options.minFilter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, options.magFilter);

    if (options.generateMipmap || minUsesMipmap)
        glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
    texture->id = tex;

    return RESULT_OK;
}

void unloadTexture(Texture *texture) {
    glDeleteTextures(1, &texture->id);
    texture->id = 0;
}