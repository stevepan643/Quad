/* 
 * g_key.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/22/2026
 */

#ifndef QUAD_G_KEY_H
#define QUAD_G_KEY_H

#include <stdint.h>

/* Keys */
typedef struct {
    uint64_t key;
} CPUMeshKey;

typedef struct {
    uint64_t key;
} CPUTextureKey;

typedef struct {
    uint64_t key;
} GPUMeshKey;

typedef struct {
    uint64_t key;
} GPUTextureKey;

typedef struct {
    uint64_t key;
} MaterialKey;

typedef struct {
    uint64_t key;
} ShaderKey;

#define CPUMeshKeyNone      ((CPUMeshKey) {0})
#define CPUTextureKeyNone   ((CPUTextureKey) {0})
#define GPUMeshKeyNone      ((GPUMeshKey) {0})
#define GPUTextureKeyNone   ((GPUTextureKey) {0})
#define MaterialKeyNone     ((MaterialKey) {0})
#define ShaderKeyNone       ((ShaderKey) {0})

#endif //QUAD_G_KEY_H
