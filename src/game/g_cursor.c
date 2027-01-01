/* 
 * g_cursor.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/30/2026
 */

#include "g_cursor.h"

#include <string.h>

void initCursor(Cursor *cursor, GLFWwindow *window) {
    memset(cursor, 0, sizeof *cursor);
    cursor->window = window;

    double x, y;
    glfwGetCursorPos(window, &x, &y);
    cursor->position[0] = (float)x;
    cursor->position[1] = (float)y;
}

void cursorSetTracking(Cursor *cursor, bool tracking) {
    if (cursor->tracking == tracking) return;

    cursor->tracking = tracking;
    cursor->hasLastPosition = false;
    cursor->pendingDelta[0] = cursor->pendingDelta[1] = 0.f;
    cursor->delta[0] = cursor->delta[1] = 0.f;
}

void cursorSetHidden(Cursor *cursor, bool hidden) {
    if (cursor->hidden == hidden) return;

    cursor->hidden = hidden;
    glfwSetInputMode(cursor->window, GLFW_CURSOR,
                     hidden ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);

    cursor->hasLastPosition = false;
}

void cursorOnMove(Cursor *cursor, double x, double y) {
    float fx = (float)x;
    float fy = (float)y;

    cursor->position[0] = fx;
    cursor->position[1] = fy;

    if (!cursor->tracking) {
        cursor->hasLastPosition = false;
        return;
    }

    if (cursor->hasLastPosition) {
        cursor->pendingDelta[0] += fx - cursor->lastPosition[0];
        cursor->pendingDelta[1] += cursor->lastPosition[1] - fy;
    }

    cursor->lastPosition[0] = fx;
    cursor->lastPosition[1] = fy;
    cursor->hasLastPosition = true;
}

void cursorBeginFrame(Cursor *cursor) {
    if (!cursor->tracking) {
        cursor->delta[0] = cursor->delta[1] = 0.f;
        cursor->pendingDelta[0] = cursor->pendingDelta[1] = 0.f;
        return;
    }

    cursor->delta[0] = cursor->pendingDelta[0];
    cursor->delta[1] = cursor->pendingDelta[1];
    cursor->pendingDelta[0] = cursor->pendingDelta[1] = 0.f;
}