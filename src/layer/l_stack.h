/* 
 * l_stack.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/29/2026
 */

#ifndef QUAD_L_STACK_H
#define QUAD_L_STACK_H

#include "l_layer.h"

#include <stddef.h>

typedef struct LayerStack {
    Layer *layers;
    size_t count;
    size_t capacity;
} LayerStack;

Result initLayerStack(LayerStack *layerStack);

void destroyLayerStack(LayerStack *layerStack);

/* We don't need release yet */
Result addLayer(LayerStack * layerStack, Layer * layer);

void updateLayerStack(LayerStack *layerStack, float delta);

void drawLayerStack(LayerStack *layerStack);

void eventLayerStack(LayerStack *layerStack);

#endif //QUAD_L_STACK_H
