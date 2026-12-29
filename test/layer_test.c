#include <CUnit/Basic.h>

#include "layer/l_stack.h"

static void test_init(void)
{
    LayerStack stack;

    Result result = initLayerStack(&stack);

    CU_ASSERT_EQUAL(result, RESULT_OK);
    CU_ASSERT_PTR_NOT_NULL(stack.layers);
    CU_ASSERT_EQUAL(stack.count, 0);
    CU_ASSERT_EQUAL(stack.capacity, 8);

    destroyLayerStack(&stack);
}

static void test_add_layer(void)
{
    LayerStack stack;
    initLayerStack(&stack);

    Layer a = {
        .name = "A",
        .ops = {0},
        .user = NULL
    };

    Layer b = {
        .name = "B",
        .ops = {0},
        .user = NULL
    };

    addLayer(&stack, &a);
    addLayer(&stack, &b);

    CU_ASSERT_EQUAL(stack.count, 2);

    CU_ASSERT_STRING_EQUAL(stack.layers[0].name, "A");
    CU_ASSERT_STRING_EQUAL(stack.layers[1].name, "B");

    CU_ASSERT_PTR_EQUAL(stack.layers[0].user, a.user);
    CU_ASSERT_PTR_EQUAL(stack.layers[1].user, b.user);

    destroyLayerStack(&stack);
}

static unsigned int join_count = 0;

static Result test_join(Layer *self)
{
    (void)self;

    join_count++;

    return RESULT_OK;
}

static void test_add(void)
{
    LayerStack stack;
    initLayerStack(&stack);

    join_count = 0;

    Layer a = {
        .name = "A",
        .ops = {
            .join = test_join,
            .leave = NULL
        },
        .user = NULL
    };

    Layer b = {
        .name = "B",
        .ops = {
            .join = test_join,
            .leave = NULL
        },
        .user = NULL
    };

    addLayer(&stack, &a);
    addLayer(&stack, &b);

    destroyLayerStack(&stack);

    CU_ASSERT_EQUAL(join_count, 2);
}

static unsigned int leave_count = 0;

static void test_leave(Layer *self)
{
    (void)self;
    leave_count++;
}

static void test_destroy(void)
{
    LayerStack stack;
    initLayerStack(&stack);

    leave_count = 0;

    Layer a = {
        .name = "A",
        .ops = {
            .join = NULL,
            .leave = test_leave
        },
        .user = NULL
    };

    Layer b = {
        .name = "B",
        .ops = {
            .join = NULL,
            .leave = test_leave
        },
        .user = NULL
    };

    addLayer(&stack, &a);
    addLayer(&stack, &b);

    destroyLayerStack(&stack);

    CU_ASSERT_EQUAL(leave_count, 2);
}

int main(void)
{
    if (CU_initialize_registry() != CUE_SUCCESS)
        return CU_get_error();

    CU_pSuite suite = CU_add_suite("LayerStack", NULL, NULL);

    if (suite == NULL)
    {
        CU_cleanup_registry();
        return CU_get_error();
    }

    CU_add_test(suite, "Initialization", test_init);
    CU_add_test(suite, "Add Layer", test_add_layer);
    CU_add_test(suite, "Destroy", test_destroy);

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();

    unsigned int failures = CU_get_number_of_failures();

    CU_cleanup_registry();

    return failures == 0 ? 0 : 1;
}