/* 
 * g_game.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#include "g_game.h"

#include <stdio.h>
#include <stdlib.h>

#include "../render/r_camera.h"
#include "glad/glad.h"

static const Key k_glfwKeyMap[GLFW_KEY_LAST + 1] = {
    [GLFW_KEY_A] = QUAD_KEY_A, [GLFW_KEY_B] = QUAD_KEY_B,
    [GLFW_KEY_C] = QUAD_KEY_C, [GLFW_KEY_D] = QUAD_KEY_D,
    [GLFW_KEY_E] = QUAD_KEY_E, [GLFW_KEY_F] = QUAD_KEY_F,
    [GLFW_KEY_G] = QUAD_KEY_G, [GLFW_KEY_H] = QUAD_KEY_H,
    [GLFW_KEY_I] = QUAD_KEY_I, [GLFW_KEY_J] = QUAD_KEY_J,
    [GLFW_KEY_K] = QUAD_KEY_K, [GLFW_KEY_L] = QUAD_KEY_L,
    [GLFW_KEY_M] = QUAD_KEY_M, [GLFW_KEY_N] = QUAD_KEY_N,
    [GLFW_KEY_O] = QUAD_KEY_O, [GLFW_KEY_P] = QUAD_KEY_P,
    [GLFW_KEY_Q] = QUAD_KEY_Q, [GLFW_KEY_R] = QUAD_KEY_R,
    [GLFW_KEY_S] = QUAD_KEY_S, [GLFW_KEY_T] = QUAD_KEY_T,
    [GLFW_KEY_U] = QUAD_KEY_U, [GLFW_KEY_V] = QUAD_KEY_V,
    [GLFW_KEY_W] = QUAD_KEY_W, [GLFW_KEY_X] = QUAD_KEY_X,
    [GLFW_KEY_Y] = QUAD_KEY_Y, [GLFW_KEY_Z] = QUAD_KEY_Z,

    [GLFW_KEY_0] = QUAD_KEY_0, [GLFW_KEY_1] = QUAD_KEY_1,
    [GLFW_KEY_2] = QUAD_KEY_2, [GLFW_KEY_3] = QUAD_KEY_3,
    [GLFW_KEY_4] = QUAD_KEY_4, [GLFW_KEY_5] = QUAD_KEY_5,
    [GLFW_KEY_6] = QUAD_KEY_6, [GLFW_KEY_7] = QUAD_KEY_7,
    [GLFW_KEY_8] = QUAD_KEY_8, [GLFW_KEY_9] = QUAD_KEY_9,

    [GLFW_KEY_ESCAPE]      = QUAD_KEY_ESC,
    [GLFW_KEY_BACKSPACE]   = QUAD_KEY_BACKSPACE,
    [GLFW_KEY_TAB]         = QUAD_KEY_TAB,
    [GLFW_KEY_ENTER]       = QUAD_KEY_ENTER,
    [GLFW_KEY_SPACE]       = QUAD_KEY_SPACE,
    [GLFW_KEY_MINUS]       = QUAD_KEY_MINUS,
    [GLFW_KEY_EQUAL]       = QUAD_KEY_EQUAL,
    [GLFW_KEY_LEFT_SHIFT]  = QUAD_KEY_LEFT_SHIFT,
    [GLFW_KEY_RIGHT_SHIFT] = QUAD_KEY_RIGHT_SHIFT,
    [GLFW_KEY_BACKSLASH]   = QUAD_KEY_BACKSLASH,
    [GLFW_KEY_UP]          = QUAD_KEY_UP,
    [GLFW_KEY_DOWN]        = QUAD_KEY_DOWN,
    [GLFW_KEY_LEFT]        = QUAD_KEY_LEFT,
    [GLFW_KEY_RIGHT]       = QUAD_KEY_RIGHT,
};

static const Key k_glfwMouseMap[GLFW_MOUSE_BUTTON_LAST + 1] = {
    [GLFW_MOUSE_BUTTON_LEFT]   = QUAD_KEY_MOUSE_LEFT,
    [GLFW_MOUSE_BUTTON_RIGHT]  = QUAD_KEY_MOUSE_RIGHT,
    [GLFW_MOUSE_BUTTON_MIDDLE] = QUAD_KEY_MOUSE_MIDDLE,
};

void setCursorCaptured(Game *game, bool captured) {
    game->cursorCaptured = captured;
    glfwSetInputMode(game->window, GLFW_CURSOR,
                     captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);

    game->hasMousePosition = false;
    game->pendingMouseDelta[0] = 0.f;
    game->pendingMouseDelta[1] = 0.f;
}

static void keyCallback(GLFWwindow *win, int glfwKey, int scancode, int action, int mods) {
    Game *g = glfwGetWindowUserPointer(win);
    if (!g || glfwKey < 0 || glfwKey > GLFW_KEY_LAST) return;

    Key k = k_glfwKeyMap[glfwKey];
    if (k == QUAD_KEY_UNKNOWN) return;

    if      (action == GLFW_PRESS)   g->pending[k] |= KEY_EV_PRESSED;
    else if (action == GLFW_RELEASE) g->pending[k] |= KEY_EV_RELEASED;
}

static void beginInputFrame(Game *g) {
    for (int k = 1; k < QUAD_KEY_COUNT; k++) {
        KeyEvents ev = g->pending[k];
        KeyState *s  = &g->input.keys[k];
        s->pressed  = (ev & KEY_EV_PRESSED)  != 0;
        s->released = (ev & KEY_EV_RELEASED) != 0;
        s->held     = (s->held || s->pressed) && !s->released;
        g->pending[k] = 0;
    }

    g->input.mousePosition[0] = g->pendingMousePosition[0];
    g->input.mousePosition[1] = g->pendingMousePosition[1];
    g->input.mouseDelta[0]    = g->pendingMouseDelta[0];
    g->input.mouseDelta[1]    = g->pendingMouseDelta[1];
    g->input.wheel            = g->pendingWheel;

    g->pendingMouseDelta[0] = g->pendingMouseDelta[1] = 0.f;
    g->pendingWheel = 0.f;
}

static void mouseButtonCallback(GLFWwindow *win, int button, int action, int mods) {
    (void)mods;
    Game *g = glfwGetWindowUserPointer(win);
    if (!g || button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return;

    Key k = k_glfwMouseMap[button];
    if (k == QUAD_KEY_UNKNOWN) return;

    if      (action == GLFW_PRESS)   g->pending[k] |= KEY_EV_PRESSED;
    else if (action == GLFW_RELEASE) g->pending[k] |= KEY_EV_RELEASED;
}

static void cursorPosCallback(GLFWwindow *win, double x, double y) {
    Game *g = glfwGetWindowUserPointer(win);
    if (!g) return;

    g->pendingMousePosition[0] = (float)x;
    g->pendingMousePosition[1] = (float)y;

    if (!g->cursorCaptured) {
        g->hasMousePosition = false;
        return;
    }
    if (g->hasMousePosition) {
        g->pendingMouseDelta[0] += (float)x - g->lastMouseX;
        g->pendingMouseDelta[1] += g->lastMouseY - (float)y;
    }
    g->lastMouseX = (float)x;
    g->lastMouseY = (float)y;
    g->hasMousePosition = true;
}

static void framebufferCallback(GLFWwindow *win, int w, int h) {
    (void)win;
    glViewport(0, 0, w, h);
    Game *game = glfwGetWindowUserPointer(win);
    updateCameraAspect(&game->camera, (float) w / h);
    game->width = w;
    game->height = h;
}

void initGame(Game *game) {
    if (!glfwInit()) {
        fprintf(stderr, "Failed to initialize GLFW\n");
        exit(1);
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    game->window = glfwCreateWindow(640, 480, "Quad", NULL, NULL);
    if (!game->window) {
        fprintf(stderr, "Failed to create GLFW window\n");
        glfwTerminate();
        exit(1);
    }

    glfwMakeContextCurrent(game->window);
    glfwSetWindowUserPointer(game->window, game);

    glfwSetMouseButtonCallback(game->window, mouseButtonCallback);
    glfwSetCursorPosCallback(game->window, cursorPosCallback);
    glfwSetFramebufferSizeCallback(game->window, framebufferCallback);
    glfwSetKeyCallback(game->window, keyCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        fprintf(stderr, "Failed to initialize GLAD\n");
        glfwDestroyWindow(game->window);
        glfwTerminate();
        exit(1);
    }

    glViewport(0, 0, 640, 480);
    initCamera(&game->camera, (float [3]){0}, -1.5707963f, 0.f);
    updateCameraAspect(&game->camera, (float) 640 / 480);

    glfwGetFramebufferSize(game->window, &game->width, &game->height);

    initResourceManager(&game->manager);
}
void endGame(Game *game) {
    releaseResourceManager(&game->manager);
    if (game->window) glfwDestroyWindow(game->window);
    glfwTerminate();
}

void runGame(Game *game, void(*inLoop)(Game *game, float deltaTime, float time, void *user), void *user) {
    glEnable(GL_DEPTH_TEST);
    glfwSwapInterval(1);
    float lastTime = glfwGetTime();
    while (!glfwWindowShouldClose(game->window)) {
        glfwPollEvents();
        beginInputFrame(game);
        float now = (float)glfwGetTime();
        float dt  = now - lastTime;
        lastTime  = now;
        if (dt > 0.1f) dt = 0.1f;

        glClearColor(.2f, .2f, .2f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        inLoop(game, dt, now, user);

        glfwSwapBuffers(game->window);
    }
}
