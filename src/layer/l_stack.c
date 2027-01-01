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
    if (layerStack == NULL) return RESULT_ERR_NULL_POINTER;

    layerStack->count = 0;
    layerStack->capacity = 8;
    layerStack->layers = malloc(sizeof(Layer) * layerStack->capacity);

    if (layerStack->layers == NULL) return RESULT_ERR_OUT_OF_MEMORY;

    return RESULT_OK;
}

void destroyLayerStack(LayerStack *layerStack) {
    for (size_t i = 0; i < layerStack->count; i++) {
        if (layerStack->layers[i].ops.leave != NULL)
            layerStack->layers[i].ops.leave(&layerStack->layers[i]);
    }
    free(layerStack->layers);
    layerStack->layers = NULL;
    layerStack->count = 0;
    layerStack->capacity = 0;
}

Result addLayer(LayerStack *layerStack, Layer *layer) {
    Result r = RESULT_OK;
    if (layer->ops.join != NULL) r = layer->ops.join(layer);
    if (r != RESULT_OK) return r;
    layerStack->layers[layerStack->count++] = *layer;
    return r;
}

void updateLayerStack(LayerStack *layerStack, float delta) {
    for (size_t i = 0; i < layerStack->count; i++) {
        if (layerStack->layers[i].ops.update != NULL)
            layerStack->layers[i].ops.update(&layerStack->layers[i], delta);
    }
}

void drawLayerStack(LayerStack *layerStack) {
    for (size_t i = 0; i < layerStack->count; i++) {
        if (layerStack->layers[i].ops.draw != NULL)
            layerStack->layers[i].ops.draw(&layerStack->layers[i]);
    }
}

void eventLayerStack(LayerStack *layerStack) {
    for (size_t i = 0; i < layerStack->count; i++) {
    }
}