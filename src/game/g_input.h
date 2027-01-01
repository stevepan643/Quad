/*
 * g_input.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 *
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_G_INPUT_H
#define QUAD_G_INPUT_H

typedef enum Key {
    QUAD_KEY_UNKNOWN = 0,
    QUAD_KEY_A,
    QUAD_KEY_B,
    QUAD_KEY_C,
    QUAD_KEY_D,
    QUAD_KEY_E,
    QUAD_KEY_F,
    QUAD_KEY_G,
    QUAD_KEY_H,
    QUAD_KEY_I,
    QUAD_KEY_J,
    QUAD_KEY_K,
    QUAD_KEY_L,
    QUAD_KEY_M,
    QUAD_KEY_N,
    QUAD_KEY_O,
    QUAD_KEY_P,
    QUAD_KEY_Q,
    QUAD_KEY_R,
    QUAD_KEY_S,
    QUAD_KEY_T,
    QUAD_KEY_U,
    QUAD_KEY_V,
    QUAD_KEY_W,
    QUAD_KEY_X,
    QUAD_KEY_Y,
    QUAD_KEY_Z,
    QUAD_KEY_0,
    QUAD_KEY_1,
    QUAD_KEY_2,
    QUAD_KEY_3,
    QUAD_KEY_4,
    QUAD_KEY_5,
    QUAD_KEY_6,
    QUAD_KEY_7,
    QUAD_KEY_8,
    QUAD_KEY_9,
    QUAD_KEY_ESC,
    QUAD_KEY_BACKSPACE,
    QUAD_KEY_TAB,
    QUAD_KEY_ENTER,
    QUAD_KEY_SPACE,
    QUAD_KEY_MINUS,
    QUAD_KEY_EQUAL,
    QUAD_KEY_LEFT_SHIFT,
    QUAD_KEY_RIGHT_SHIFT,
    QUAD_KEY_BACKSLASH,
    QUAD_KEY_UP,
    QUAD_KEY_DOWN,
    QUAD_KEY_LEFT,
    QUAD_KEY_RIGHT,
    QUAD_KEY_MOUSE_LEFT,
    QUAD_KEY_MOUSE_RIGHT,
    QUAD_KEY_MOUSE_MIDDLE,
    QUAD_KEY_COUNT
} Key;

typedef struct KeyState {
    bool held;
    bool pressed;
    bool released;
} KeyState;

typedef struct Input {
    KeyState keys[QUAD_KEY_COUNT];
    vec2 mousePosition;
    vec2 mouseDelta;
} Input;

#endif // QUAD_G_INPUT_H
