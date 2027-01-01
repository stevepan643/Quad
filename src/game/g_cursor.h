/* 
 * g_cursor.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/30/2026
 */

#ifndef QUAD_G_CURSOR_H
#define QUAD_G_CURSOR_H
#include <stdbool.h>

#include "cglm/cglm.h"
#include "GLFW/glfw3.h"

typedef struct Cursor {
    GLFWwindow *window;

    bool tracking;
    bool hidden;

    bool hasLastPosition;
    vec2 lastPosition;
    vec2 position;

    vec2 delta;
    vec2 pendingDelta;
} Cursor;

void initCursor(Cursor * cursor, GLFWwindow * window);

void cursorSetTracking(Cursor *cursor, bool tracking);

void cursorSetHidden(Cursor *cursor, bool hidden);

void cursorOnMove(Cursor *cursor, double x, double y);

void cursorBeginFrame(Cursor *cursor);

#endif //QUAD_G_CURSOR_H