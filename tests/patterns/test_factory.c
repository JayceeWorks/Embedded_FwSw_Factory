#include <stdlib.h>

#include "csf/csf_factory.h"
#include "csf_test.h"

typedef struct {
    int (*area)(int size);
    int size;
} shape_t;

static int s_live;

static int square_area(int size)
{
    return size * size;
}

static int triangle_area(int size)
{
    return size * size / 2;
}

static void *shape_create(int (*area)(int), const void *arg)
{
    shape_t *shape = malloc(sizeof(*shape));
    if (shape != NULL) {
        shape->area = area;
        shape->size = *(const int *)arg;
        s_live++;
    }
    return shape;
}

static void *square_create(const void *arg)
{
    return shape_create(square_area, arg);
}

static void *triangle_create(const void *arg)
{
    return shape_create(triangle_area, arg);
}

static void *broken_create(const void *arg)
{
    (void)arg;
    return NULL;
}

static void shape_destroy(void *object)
{
    free(object);
    s_live--;
}

static int shape_area(const void *object)
{
    const shape_t *shape = object;
    return shape->area(shape->size);
}

static const csf_factory_product_t SQUARE = {"square", square_create, shape_destroy};
static const csf_factory_product_t TRIANGLE = {"triangle", triangle_create, shape_destroy};
static const csf_factory_product_t BROKEN = {"broken", broken_create, shape_destroy};

CSF_TEST(creates_the_requested_product)
{
    csf_factory_t factory;
    const int size = 4;
    void *square = NULL;
    void *triangle = NULL;
    csf_factory_init(&factory);
    ASSERT_INT_EQ(CSF_OK, csf_factory_register(&factory, &SQUARE));
    ASSERT_INT_EQ(CSF_OK, csf_factory_register(&factory, &TRIANGLE));
    ASSERT_INT_EQ(CSF_OK, csf_factory_create(&factory, "square", &size, &square));
    ASSERT_INT_EQ(CSF_OK, csf_factory_create(&factory, "triangle", &size, &triangle));
    ASSERT_INT_EQ(16, shape_area(square));
    ASSERT_INT_EQ(8, shape_area(triangle));
    ASSERT_INT_EQ(2, s_live);
    ASSERT_INT_EQ(CSF_OK, csf_factory_destroy(&factory, "square", square));
    ASSERT_INT_EQ(CSF_OK, csf_factory_destroy(&factory, "triangle", triangle));
    ASSERT_INT_EQ(0, s_live);
}

CSF_TEST(errors_are_reported)
{
    csf_factory_t factory;
    void *object = NULL;
    csf_factory_init(&factory);
    ASSERT_INT_EQ(CSF_OK, csf_factory_register(&factory, &BROKEN));
    ASSERT_INT_EQ(CSF_ERR_EXISTS, csf_factory_register(&factory, &BROKEN));
    ASSERT_INT_EQ(CSF_ERR_NOT_FOUND, csf_factory_create(&factory, "circle", NULL, &object));
    ASSERT_INT_EQ(CSF_ERR_NOMEM, csf_factory_create(&factory, "broken", NULL, &object));
    ASSERT_NULL(object);
}

CSF_TEST(registry_capacity_is_enforced)
{
    static const char NAMES[CSF_FACTORY_MAX_PRODUCTS + 1][2] = {
        "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q"};
    csf_factory_t factory;
    csf_factory_init(&factory);
    for (size_t i = 0; i <= CSF_FACTORY_MAX_PRODUCTS; i++) {
        csf_factory_product_t product = {NAMES[i], square_create, shape_destroy};
        csf_status_t expected = (i < CSF_FACTORY_MAX_PRODUCTS) ? CSF_OK : CSF_ERR_FULL;
        ASSERT_INT_EQ(expected, csf_factory_register(&factory, &product));
    }
}

int main(void)
{
    CSF_RUN(creates_the_requested_product);
    CSF_RUN(errors_are_reported);
    CSF_RUN(registry_capacity_is_enforced);
    return csf_test_summary();
}
