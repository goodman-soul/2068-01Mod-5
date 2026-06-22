#ifndef SHAPE_H
#define SHAPE_H

#include "ooc_macros.h"

/* 前向声明 */
OOC_DECLARE_CLASS(Shape)

/*
 * 方法列表 (X-Macro 模式)
 * 开发者只需写这一份列表，宏自动生成：
 *   - 方法索引枚举 (Shape_Draw_IDX, Shape_Area_IDX, ...)
 *   - 函数指针类型 (Shape_Draw_Fn, Shape_Area_Fn, ...)
 *   - 方法声明 (Shape_Draw, Shape_Area, ...)
 */
#define Shape_METHODS(X) \
    X(Shape, void, Draw, (Shape* self)) \
    X(Shape, double, Area, (Shape* self))

/* VTABLE 声明必须在结构体之前，因为结构体要用到 Shape_VTABLE_SIZE */
OOC_DECLARE_VTABLE(Shape)

/* 结构体声明 - 开发者写成员变量，宏处理样板 */
OOC_BASE_CLASS_BEGIN(Shape)
    int x;
    int y;
    OOC_VTABLE_MEMBER(Shape)
OOC_BASE_CLASS_END

/* 宏自动生成：多态方法声明
 *   void Shape_Draw(Shape* self);
 *   double Shape_Area(Shape* self);
 */
OOC_DECLARE_METHODS(Shape)

/* 构造函数声明 */
OOC_DECLARE_CONSTRUCTOR(Shape, (Shape* self, int x, int y))

#endif
