#ifndef CIRCLE_H
#define CIRCLE_H

#include "shape.h"

/* 派生类 Circle 继承自 Shape
 * 宏自动生成：typedef struct { Shape base; ... } Circle;
 */
OOC_CLASS_BEGIN(Circle, Shape)
    int radius;
OOC_CLASS_END(Circle)

/* 构造函数声明 */
OOC_DECLARE_CONSTRUCTOR(Circle, (Circle* self, int x, int y, int radius))

#endif
