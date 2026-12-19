/* 
 * r_object.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#include "r_object.h"


void drawObject(Object *obj) {
    useShader(obj->shader);
    useMaterial(obj->shader, obj->material);
    glUniformMatrix4fv(obj->shader->u_model, 1, GL_FALSE, &obj->model[0][0]);
    drawMesh(&obj->meshAsset->gpu);
}
