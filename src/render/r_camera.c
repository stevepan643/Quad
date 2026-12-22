/* 
 * camera.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#include "render/r_camera.h"

#include "cglm/cam.h"
#include "cglm/vec3.h"

void initCamera(Camera *camera, vec3 position, float yaw, float pitch) {
    glm_vec3_copy(position, camera->position);
    camera->yaw   = yaw;
    camera->pitch = pitch;
    camera->looking = false;
    camera->firstMouse = true;
    camera->lastMouseX = camera->lastMouseY = 0.f;
    camera->aspectRatio = 16.f / 9.f;
}
void updateCameraAspect(Camera *camera, float aspectRatio) {
    camera->aspectRatio = aspectRatio;
}

void setCameraPosition(Camera *camera, vec3 position) {
    glm_vec3_copy(position, camera->position);
}

void getProjectionMatrix(Camera *camera, mat4 *projectionMatrix) {
    glm_perspective(glm_rad(60.f), camera->aspectRatio, 0.1f, 10000.f, *projectionMatrix);
}
void getViewMatrix(Camera *camera, mat4 *viewMatrix) {
    vec3 front = {
        cosf(camera->pitch) * cosf(camera->yaw),
        sinf(camera->pitch),
        cosf(camera->pitch) * sinf(camera->yaw)
    };
    glm_vec3_normalize(front);

    vec3 target;
    glm_vec3_add(camera->position, front, target);

    glm_lookat(camera->position, target, (vec3){0.f, 1.f, 0.f}, *viewMatrix);
}