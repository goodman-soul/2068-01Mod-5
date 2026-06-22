#include "shape.h"
#include <stdio.h>

/*
 * 默认方法实现
 * 开发者写实际逻辑，宏处理函数签名
 */
OOC_DEFINE_DEFAULT_IMPL(Shape, void, Draw, (Shape* self)) {
    printf("Shape[基类] 位于 (%d, %d)\n", self->x, self->y);
}

OOC_DEFINE_DEFAULT_IMPL(Shape, double, Area, (Shape* self)) {
    (void)self;
    return 0.0;
}

/*
 * 构造函数
 * 开发者写成员初始化，宏处理 vtable 填充
 */
void Shape_Init(Shape* self, int x, int y) {
    self->x = x;
    self->y = y;
    /* 宏自动生成所有 vtable 条目的初始化 */
    OOC_INIT_VTABLE(Shape)
}

/*
 * 多态方法分发
 * 宏自动生成从 vtable 查找并调用的代码
 */
OOC_DEFINE_VOID_METHOD(Shape, Draw, (Shape* self))
OOC_DEFINE_METHOD(Shape, double, Area, (Shape* self))
