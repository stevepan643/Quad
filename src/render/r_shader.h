/* 
 * r_shader.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/18/2026
 */

#ifndef QUAD_R_SHADER_H
#define QUAD_R_SHADER_H

#include <glad/glad.h>

#define TEX_UNIT_ALBEDO    0
#define TEX_UNIT_NORMAL    1
#define TEX_UNIT_ROUGHNESS 2
#define TEX_UNIT_SPECULAR  3

typedef struct {
    GLuint id; /* program */

    GLuint u_model;
    GLuint u_view;
    GLuint u_projection;
    GLuint u_cameraPos;
    GLuint u_normalMatrix;

    GLint loc_baseColor;
    GLint loc_roughness;
    GLint loc_metallic;
    GLint loc_alpha;
    GLint loc_albedoMap;
    GLint loc_normalMap;
    GLint loc_roughnessMap;
    GLint loc_specularMap;
} Shader;

Shader newShader(const char *vertex, const char *fragment);

void deleteShader(const Shader *shader);

void useShader(const Shader *shader);

#endif //QUAD_R_SHADER_H
