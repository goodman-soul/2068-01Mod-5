#include "circle.h"
#include <stdio.h>

#define PI 3.14159

/*
 * 派生类的重写方法实现
 * 注意：函数签名必须与基类方法声明一致
 */
static void circle_draw_impl(Shape* self_ptr) {
    Circle* self = (Circle*)self_ptr;
    printf("Circle[派生类] 位于 (%d, %d) 半径为 %d\n",
           self->base.x, self->base.y, self->radius);
}

static double circle_area_impl(Shape* self_ptr) {
    Circle* self = (Circle*)self_ptr;
    return PI * self->radius * self->radius;
}

/*
 * 派生类构造函数
 * 1. 先调用基类构造函数初始化 base
 * 2. 初始化自己的成员
 * 3. 覆盖 vtable 中的方法条目
 */
void Circle_Init(Circle* self, int x, int y, int radius) {
    /* 调用基类构造函数 */
    Shape_Init((Shape*)self, x, y);

    /* 初始化派生类成员 */
    self->radius = radius;

    /* 使用宏覆盖 vtable 条目，替代手动索引和类型转换 */
    OOC_OVERRIDE_METHOD(Circle, Shape, Draw, circle_draw_impl)
    OOC_OVERRIDE_METHOD(Circle, Shape, Area, circle_area_impl)
}
