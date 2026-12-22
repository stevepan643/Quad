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

static void setCursorCaptured(Game *game, bool captured) {
    game->cursorCaptured = captured;
    if (captured) {
        glfwSetInputMode(game->window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        game->camera.firstMouse = true;
    } else {
        glfwSetInputMode(game->window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}

static void keyCallback(GLFWwindow *win, int key, int scancode, int action, int mods) {
    (void)scancode;
    (void)mods;
    Game *game = glfwGetWindowUserPointer(win);
    if (!game) return;

    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        setCursorCaptured(game, !game->cursorCaptured);
    }
}

static void mouseButtonCallback(GLFWwindow *win, int button, int action, int mods) {
    (void)mods;
    Game *game = glfwGetWindowUserPointer(win);
    if (!game) return;

    if (action == GLFW_PRESS) {
        if (button == GLFW_MOUSE_BUTTON_LEFT)   game->mouseState.leftButton = true;
        if (button == GLFW_MOUSE_BUTTON_RIGHT)  game->mouseState.rightButton = true;
        if (button == GLFW_MOUSE_BUTTON_MIDDLE) game->mouseState.middleButton = true;
    } else if (action == GLFW_RELEASE) {
        if (button == GLFW_MOUSE_BUTTON_LEFT)   game->mouseState.leftButton = false;
        if (button == GLFW_MOUSE_BUTTON_RIGHT)  game->mouseState.rightButton = false;
        if (button == GLFW_MOUSE_BUTTON_MIDDLE) game->mouseState.middleButton = false;
    }
}

static void cursorPosCallback(GLFWwindow *win, double x, double y) {
    Game *game = glfwGetWindowUserPointer(win);
    if (!game) return;
    Camera *c = &game->camera;

    game->mouseState.position[0] = x;
    game->mouseState.position[1] = y;

    if (!game->cursorCaptured) {
        c->lastMouseX = (float)x;
        c->lastMouseY = (float)y;
        return;
    }

    if (c->firstMouse) {
        c->lastMouseX = (float)x;
        c->lastMouseY = (float)y;
        c->firstMouse = false;
        return;
    }

    float dx = (float)x - c->lastMouseX;
    float dy = c->lastMouseY - (float)y;
    c->lastMouseX = (float)x;
    c->lastMouseY = (float)y;

    const float sens = 0.002f;
    c->yaw   += dx * sens;
    c->pitch += dy * sens;

    const float limit = 1.55f;
    if (c->pitch >  limit) c->pitch =  limit;
    if (c->pitch < -limit) c->pitch = -limit;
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

    setCursorCaptured(game, true);

    glfwGetFramebufferSize(game->window, &game->width, &game->height);

    initResourceManager(&game->manager);
}
void endGame(Game *game) {
    releaseResourceManager(&game->manager);
    if (game->window) glfwDestroyWindow(game->window);
    glfwTerminate();
}

static void processInput(Game *game) {
    GLFWwindow *w = game->window;

    game->inputState = 0;
    if (!game->cursorCaptured) return;

    if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) game->inputState |= KEY_W;
    if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS) game->inputState |= KEY_S;
    if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS) game->inputState |= KEY_A;
    if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS) game->inputState |= KEY_D;
    if (glfwGetKey(w, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) game->inputState |= KEY_LEFT_SHIFT;
    if (glfwGetKey(w, GLFW_KEY_SPACE) == GLFW_PRESS) game->inputState |= KEY_SPACE;
    if (glfwGetKey(w, GLFW_KEY_ESCAPE) == GLFW_PRESS) game->inputState |= KEY_ESCAPE;
}

void runGame(Game *game, void(*inLoop)(Game *game, float deltaTime, float time, InputState inputState, void *user), void *user) {
    glEnable(GL_DEPTH_TEST);
    glfwSwapInterval(1);
    float lastTime = glfwGetTime();
    while (!glfwWindowShouldClose(game->window)) {
        float now = (float)glfwGetTime();
        float dt  = now - lastTime;
        lastTime  = now;
        if (dt > 0.1f) dt = 0.1f;

        processInput(game);

        glClearColor(.2f, .2f, .2f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        inLoop(game, dt, now, game->inputState, user);

        glfwSwapBuffers(game->window);
        glfwPollEvents();
    }
}
