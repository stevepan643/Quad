/*
 * g_player.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 *
 * This file is part of Quad.
 * Created at 12/19/2026
 */

#include "g_player.h"

void setPlayerPosition(Player *player, vec3 position) {
    glm_vec3_copy(position, player->position);
}
