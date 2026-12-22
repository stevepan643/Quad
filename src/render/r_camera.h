/* 
 * r_camera.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_R_CAMERA_H
#define QUAD_R_CAMERA_H
#include <stdbool.h>

#include "cglm/ivec3.h"

typedef struct {
    vec3  position;
    float yaw;
    float pitch;

    bool  looking;
    bool  firstMouse;
    float lastMouseX, lastMouseY;

    float aspectRatio;
} Camera;

void initCamera(Camera *camera, vec3 position, float yaw, float pitch);
void updateCameraAspect(Camera *camera, float aspectRatio);
void updateCameraMovement(Camera *camera, float deltaTime);

void setCameraPosition(Camera *camera, vec3 position);

void getProjectionMatrix(Camera *camera, mat4 *projectionMatrix);
void getViewMatrix(Camera *camera, mat4 *viewMatrix);

#endif //QUAD_R_CAMERA_H
