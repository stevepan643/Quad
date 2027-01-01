/* 
 * l_layer.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/25/2026
 */

#ifndef QUAD_L_LAYER_H
#define QUAD_L_LAYER_H

#include <stdbool.h>

#include "core/g_error.h"

typedef struct Layer Layer;

typedef struct LayerOps {
    Result (*join)(Layer *self);

    void (*leave)(Layer *self);

    void (*update)(Layer *self, float delta);

    void (*draw)(Layer *self);

    bool (*onEvent)(Layer *self);
} LayerOps;

struct Layer {
    const char *name;
    LayerOps ops;
    void *user;
};

#endif //QUAD_L_LAYER_H
