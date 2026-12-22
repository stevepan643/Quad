/* 
 * p_aabb.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#include "p_aabb.h"

AABB makeAABBFromMesh(CPUMesh *mesh) {
    AABB box;
    box.min[0] = box.min[1] = box.min[2] =  FLT_MAX;
    box.max[0] = box.max[1] = box.max[2] = -FLT_MAX;

    if (!mesh || !mesh->positions || mesh->vc == 0) return box;

    for (size_t i = 0; i < mesh->vc; ++i) {
        const float *p = &mesh->positions[i * 3];

        float x = p[0];
        float y = p[1];
        float z = p[2];

        if (x < box.min[0]) box.min[0] = x;
        if (y < box.min[1]) box.min[1] = y;
        if (z < box.min[2]) box.min[2] = z;

        if (x > box.max[0]) box.max[0] = x;
        if (y > box.max[1]) box.max[1] = y;
        if (z > box.max[2]) box.max[2] = z;
    }

    return box;
}

AABB makeAABBFromObject(CPUMesh *mesh, mat4 model) {
    const AABB local = makeAABBFromMesh(mesh);
    return makeAABBFromAABBWithModel(local, model);
}

AABB makeAABBFromAABBWithModel(const AABB aabb, mat4 model) {
    vec3 box[2] = {
        { aabb.min[0], aabb.min[1], aabb.min[2] },
        { aabb.max[0], aabb.max[1], aabb.max[2] }
    };
    vec3 dest[2];

    glm_aabb_transform(box, model, dest);

    AABB result;
    glm_vec3_copy(dest[0], result.min);
    glm_vec3_copy(dest[1], result.max);
    return result;
}