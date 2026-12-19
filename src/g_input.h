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

#define BIT(x) (1ull << x)

#define KEY_W   BIT(0)
#define KEY_S   BIT(1)
#define KEY_A   BIT(2)
#define KEY_D   BIT(3)
#define KEY_SPACE BIT(4)
#define KEY_LEFT_SHIFT  BIT(5)
#define KEY_ESCAPE BIT(6)

typedef unsigned long long InputState;
typedef struct {
    bool leftButton;
    bool rightButton;
    bool middleButton;

    vec2 position;
} MouseState;

#endif //QUAD_G_INPUT_H
