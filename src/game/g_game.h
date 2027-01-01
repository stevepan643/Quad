/* 
 * g_game.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_G_GAME_H
#define QUAD_G_GAME_H

#include "render/r_camera.h"

#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"

#include "g_input.h"
#include "g_cursor.h"
#include "resource/re_manager.h"

typedef uint8_t KeyEvents;

enum { KEY_EV_PRESSED = 1u << 0, KEY_EV_RELEASED = 1u << 1 };

typedef struct Game {
    GLFWwindow *window;
    Camera camera;

    Input input;
    KeyEvents pending[QUAD_KEY_COUNT];
    Cursor cursor;

    int width, height;

    ResourceManager manager;
} Game;

void initGame(Game *game);

void endGame(Game *game);

void runGame(Game *game, void (*inLoop)(Game *game, float deltaTime, float time, void *user), void *user);

#endif //QUAD_G_GAME_H
