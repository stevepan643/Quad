/* 
 * p_aabb.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_P_AABB_H
#define QUAD_P_AABB_H
#include "../resource/re_mesh.h"
#include "../render/r_mesh.h"
#include "cglm/cglm.h"

typedef struct {
    vec3 min;
    vec3 max;
} AABB;

AABB makeAABB(vec3 min, vec3 max);
AABB makeAABBFromMesh(CPUMesh *mesh);
AABB makeAABBFromObject(CPUMesh *mesh, mat4 model);
AABB makeAABBFromAABBWithModel(AABB aabb, mat4 model);

inline bool aabbIntersect(const AABB *a, const AABB *b) {
    return a->min[0] <= b->max[0] && a->max[0] >= b->min[0] &&
           a->min[1] <= b->max[1] && a->max[1] >= b->min[1] &&
           a->min[2] <= b->max[2] && a->max[2] >= b->min[2];
}

static bool aabbOverlap(const AABB *a, const AABB *b) {
    return a->min[0] <= b->max[0] && a->max[0] >= b->min[0] &&
           a->min[1] <= b->max[1] && a->max[1] >= b->min[1] &&
           a->min[2] <= b->max[2] && a->max[2] >= b->min[2];
}

#endif //QUAD_P_AABB_H
