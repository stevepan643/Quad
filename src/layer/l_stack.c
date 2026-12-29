/* 
 * l_stack.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/29/2026
 */

#include "l_stack.h"

#include <stdlib.h>

Result initLayerStack(LayerStack *layerStack) {
    layerStack->count = 0;
    layerStack->capacity = 8;
    layerStack->layers = malloc(sizeof(Layer) * layerStack->capacity);

    return RESULT_OK;
}
void destroyLayerStack(LayerStack *layerStack) {
    for (size_t i = 0; i < layerStack->count; i++) {
        layerStack->layers[i].ops.leave(&layerStack->layers[i]);
    }
    free(layerStack->layers);
}
void addLayer(LayerStack *layerStack, Layer *layer) {
    layerStack->layers[layerStack->count++] = *layer;
    layer->ops.join(layer);
}