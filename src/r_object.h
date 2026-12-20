/* 
 * r_object.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_R_OBJECT_H
#define QUAD_R_OBJECT_H
#include "r_material.h"
#include "g_asset.h"

typedef struct {
    MeshAsset *meshAsset;
    const Material *material;
    Shader *shader;
    mat4 model;
} Object;

void drawObject(Object *obj);

#endif //QUAD_R_OBJECT_H
