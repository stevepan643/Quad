/* 
 * g_asset.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_G_ASSET_H
#define QUAD_G_ASSET_H
#include "p_aabb.h"
#include "r_mesh.h"

typedef struct {
    GPUMesh gpu;
    AABB localBounds;
} MeshAsset;

#endif //QUAD_G_ASSET_H
