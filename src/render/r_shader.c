/* 
 * r_shader.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/18/2026
 */

#include "r_shader.h"

#include <stdio.h>
#include <stdlib.h>

#include "../core/u_file.h"

Shader newShader(const char *vertex, const char *fragment) {
    char *vertexShaderSource;
    char *fragmentShaderSource;

    if (readFile(vertex, &vertexShaderSource, NULL)) fprintf(stdout, "File read error\n");
    if (readFile(fragment, &fragmentShaderSource, NULL)) fprintf(stdout, "File read error\n");

    Shader shader = {0};
    shader.u_model          = (GLuint) -1;
    shader.u_view           = (GLuint) -1;
    shader.u_projection     = (GLuint) -1;
    shader.u_cameraPos      = (GLuint) -1;
    shader.u_normalMatrix   = (GLuint) -1;
    shader.loc_baseColor    = -1;
    shader.loc_roughness    = -1;
    shader.loc_metallic     = -1;
    shader.loc_alpha        = -1;
    shader.loc_albedoMap    = -1;
    shader.loc_normalMap    = -1;
    shader.loc_roughnessMap = -1;
    shader.loc_specularMap  = -1;

    const unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, (const char * const*)&vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    free(vertexShaderSource);
    // check for shader compile errors
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        fprintf(stderr, "VERTEX: %s\n", infoLog);
        return shader;
    }
    // fragment shader
    const unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, (const char * const*)&fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    free(fragmentShaderSource);
    // check for shader compile errors
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        fprintf(stderr, "FRAGMENT: %s\n", infoLog);
        return shader;
    }
    // link shaders
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    // check for linking errors
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        fprintf(stderr, "LINK: %s\n", infoLog);
        return shader;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    shader.id = shaderProgram;

    shader.u_model = glGetUniformLocation(shader.id, "u_model");
    shader.u_view = glGetUniformLocation(shader.id, "u_view");
    shader.u_projection = glGetUniformLocation(shader.id, "u_projection");
    shader.u_cameraPos = glGetUniformLocation(shader.id, "u_cameraPos");
    shader.u_normalMatrix = glGetUniformLocation(shader.id, "u_normalMatrix");

    shader.loc_baseColor    = glGetUniformLocation(shader.id, "u_baseColor");
    shader.loc_roughness    = glGetUniformLocation(shader.id, "u_roughness");
    shader.loc_metallic     = glGetUniformLocation(shader.id, "u_metallic");
    shader.loc_alpha        = glGetUniformLocation(shader.id, "u_alpha");
    shader.loc_albedoMap    = glGetUniformLocation(shader.id, "u_albedoMap");
    shader.loc_normalMap    = glGetUniformLocation(shader.id, "u_normalMap");
    shader.loc_roughnessMap = glGetUniformLocation(shader.id, "u_roughnessMap");
    shader.loc_specularMap  = glGetUniformLocation(shader.id, "u_specularMap");

    useShader(&shader);
    glUniform1i(shader.loc_albedoMap,    TEX_UNIT_ALBEDO);
    glUniform1i(shader.loc_normalMap,    TEX_UNIT_NORMAL);
    glUniform1i(shader.loc_roughnessMap, TEX_UNIT_ROUGHNESS);
    glUniform1i(shader.loc_specularMap,  TEX_UNIT_SPECULAR);

    return shader;
}
void deleteShader(const Shader *shader) {
    glDeleteProgram(shader->id);
}

static GLuint k_program = 0;
void useShader(const Shader *shader) {
    const GLuint p = shader ? shader->id : 0;
    if (p != k_program) { glUseProgram(p); k_program = p; }
}
