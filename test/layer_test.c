/* 
 * layer_test.c
 *
 * Copyright (c) 2026 Steve Pan
 * SPDX-License-Identifier: MIT
 * 
 * This file is part of Quad.
 * Created at 12/29/2026
 */

#include <stdio.h>

#include "layer/l_layer.h"
#include "layer/l_stack.h"

Result l1_join(Layer *self) {
    printf("Join\n");
    return RESULT_OK;
}

void l1_leave(Layer *self) {
    printf("Leave\n");
}

int main(void) {
    LayerStack stack;
    initLayerStack(&stack);

    Layer l1 = {
        .name = "l1",
        .ops = {
            .join = l1_join,
            .leave = l1_leave,
        }
    };
    addLayer(&stack, &l1);

    destroyLayerStack(&stack);
    return 0;
}
