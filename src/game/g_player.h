/* 
 * g_player.h
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#ifndef QUAD_G_PLAYER_H
#define QUAD_G_PLAYER_H

#include "../physics/p_aabb.h"

typedef struct {
    vec3 position;
    vec3 velocity;
    float halfHeight;
    bool onGround;
} Player;

void setPlayerPosition(Player *player, vec3 position);

#endif //QUAD_G_PLAYER_H
