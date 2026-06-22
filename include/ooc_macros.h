#ifndef OOC_MACROS_H
#define OOC_MACROS_H

/*
 * OOC Macros - C语言面向对象宏框架
 *
 * 设计原则：
 *   1. 宏用于减少重复样板代码，不隐藏复杂逻辑
 *   2. 展开后的代码清晰可读，便于调试
 *   3. 所有宏生成的都是标准C代码，兼容普通C编译器
 *
 * 使用方法：
 *   在头文件中：
 *     OOC_DECLARE_CLASS(Shape)
 *
 *     #define Shape_METHODS(X) \
 *         X(Shape, ReturnType, MethodName, (ParamList))
 *
 *     OOC_DECLARE_VTABLE(Shape)
 *
 *     OOC_BASE_CLASS_BEGIN(Shape)
 *         int x;
 *         int y;
 *         OOC_VTABLE_MEMBER(Shape)
 *     OOC_BASE_CLASS_END
 *
 *     OOC_DECLARE_METHODS(Shape)
 *     OOC_DECLARE_CONSTRUCTOR(Shape, (Shape* self, ...))
 *
 *   派生类头文件：
 *     OOC_CLASS_BEGIN(Circle, Shape)
 *         int radius;
 *     OOC_CLASS_END(Circle)
 *
 *   在源文件中：
 *     OOC_DEFINE_DEFAULT_IMPL(Shape, void, Draw, (Shape* self)) { ... }
 *     void Shape_Init(Shape* self, ...) {
 *         ...
 *         OOC_INIT_VTABLE(Shape, self)
 *     }
 *     OOC_DEFINE_VOID_METHOD(Shape, Draw, (Shape* self))
 */

/* ============================================================
 * 辅助宏：连接标识符与间接展开
 * ============================================================ */
#define OOC_CONCAT_(a, b) a##b
#define OOC_CONCAT(a, b) OOC_CONCAT_(a, b)
#define OOC_EXPAND(x) x

/* ============================================================
 * 类声明部分
 * ============================================================ */

/* 前向声明类 */
#define OOC_DECLARE_CLASS(ClassName) \
    typedef struct ClassName ClassName;

/* 派生类结构体开始（带继承）
 * Usage:
 *   OOC_CLASS_BEGIN(Circle, Shape)
 *       int radius;
 *   OOC_CLASS_END(Circle)
 *
 * 展开后:
 *   typedef struct {
 *       Shape base;
 *       int radius;
 *   } Circle;
 */
#define OOC_CLASS_BEGIN(ClassName, ParentClass) \
    typedef struct { \
        ParentClass base;

#define OOC_CLASS_END(ClassName) } ClassName;

/* 基类结构体开始（无父类）
 * Usage:
 *   OOC_BASE_CLASS_BEGIN(Shape)
 *       int x;
 *       int y;
 *       OOC_VTABLE_MEMBER(Shape)
 *   OOC_BASE_CLASS_END
 *
 * 展开后:
 *   struct Shape {
 *       int x;
 *       int y;
 *       void (*vtable[Shape_VTABLE_SIZE])(void*);
 *   };
 */
#define OOC_BASE_CLASS_BEGIN(ClassName) \
    struct ClassName {

#define OOC_BASE_CLASS_END };

/* ============================================================
 * 方法描述宏（X-Macro 列表项）
 *
 * 用户在头文件中定义方法列表：
 *   #define Shape_METHODS(X) \
 *       X(Shape, void, Draw, (Shape* self)) \
 *       X(Shape, double, Area, (Shape* self))
 * ============================================================ */

/* 生成方法的索引枚举值
 * 例如：Shape_Draw_IDX, Shape_Area_IDX, */
#define OOC_METHOD_INDEX(Class, Ret, Name, Params) \
    OOC_CONCAT(Class, OOC_CONCAT(_, OOC_CONCAT(Name, _IDX))),

/* 生成函数指针类型定义
 * 例如：typedef void (*Shape_Draw_Fn)(Shape* self);
 *       typedef double (*Shape_Area_Fn)(Shape* self); */
#define OOC_METHOD_FN_TYPE(Class, Ret, Name, Params) \
    typedef Ret (*OOC_CONCAT(Class, OOC_CONCAT(_, OOC_CONCAT(Name, _Fn)))) Params;

/* 生成多态方法声明
 * 例如：void Shape_Draw(Shape* self);
 *       double Shape_Area(Shape* self); */
#define OOC_METHOD_DECL(Class, Ret, Name, Params) \
    Ret OOC_CONCAT(Class, OOC_CONCAT(_, Name)) Params;

/* ============================================================
 * VTable 声明
 *
 * 展开后示例：
 *   enum { Shape_Draw_IDX, Shape_Area_IDX, Shape_VTABLE_SIZE };
 *   typedef void (*Shape_Draw_Fn)(Shape* self);
 *   typedef double (*Shape_Area_Fn)(Shape* self);
 * ============================================================ */
#define OOC_DECLARE_VTABLE(ClassName) \
    enum { \
        OOC_EXPAND(ClassName##_METHODS(OOC_METHOD_INDEX)) \
        OOC_CONCAT(ClassName, _VTABLE_SIZE) \
    }; \
    OOC_EXPAND(ClassName##_METHODS(OOC_METHOD_FN_TYPE))

/* ============================================================
 * 多态方法声明
 * 展开后：所有方法的函数声明
 * ============================================================ */
#define OOC_DECLARE_METHODS(ClassName) \
    OOC_EXPAND(ClassName##_METHODS(OOC_METHOD_DECL))

/* ============================================================
 * 构造函数声明
 *
 * Usage: OOC_DECLARE_CONSTRUCTOR(Shape, (Shape* self, int x, int y))
 * 展开后：void Shape_Init(Shape* self, int x, int y);
 * ============================================================ */
#define OOC_DECLARE_CONSTRUCTOR(ClassName, Params) \
    void OOC_CONCAT(ClassName, _Init) Params;

/* ============================================================
 * 多态方法实现（用于 .c 文件）
 *
 * Usage: OOC_DEFINE_METHOD(Shape, double, Area, (Shape* self))
 * 展开后：
 *   double Shape_Area(Shape* self) {
 *       Shape_Area_Fn fn = (Shape_Area_Fn)self->vtable[Shape_Area_IDX];
 *       return fn(self);
 *   }
 * ============================================================ */
#define OOC_DEFINE_METHOD(Class, Ret, Name, Params) \
    Ret OOC_CONCAT(Class, OOC_CONCAT(_, Name)) Params { \
        OOC_CONCAT(Class, OOC_CONCAT(_, OOC_CONCAT(Name, _Fn))) fn = \
            (OOC_CONCAT(Class, OOC_CONCAT(_, OOC_CONCAT(Name, _Fn)))) \
            self->vtable[OOC_CONCAT(Class, OOC_CONCAT(_, OOC_CONCAT(Name, _IDX)))]; \
        return fn(self); \
    }

/* 针对 void 返回类型的特殊版本（避免 return 警告）
 * Usage: OOC_DEFINE_VOID_METHOD(Shape, Draw, (Shape* self)) */
#define OOC_DEFINE_VOID_METHOD(Class, Name, Params) \
    void OOC_CONCAT(Class, OOC_CONCAT(_, Name)) Params { \
        OOC_CONCAT(Class, OOC_CONCAT(_, OOC_CONCAT(Name, _Fn))) fn = \
            (OOC_CONCAT(Class, OOC_CONCAT(_, OOC_CONCAT(Name, _Fn)))) \
            self->vtable[OOC_CONCAT(Class, OOC_CONCAT(_, OOC_CONCAT(Name, _IDX)))]; \
        fn(self); \
    }

/* ============================================================
 * 默认方法实现定义
 *
 * Usage:
 *   OOC_DEFINE_DEFAULT_IMPL(Shape, void, Draw, (Shape* self)) {
 *       printf("Shape at (%d,%d)\n", self->x, self->y);
 *   }
 * 展开后：
 *   static void Shape_default_Draw_impl(Shape* self) {
 *       printf("Shape at (%d,%d)\n", self->x, self->y);
 *   }
 * ============================================================ */
#define OOC_DEFINE_DEFAULT_IMPL(Class, Ret, Name, Params) \
    static Ret OOC_CONCAT(Class, OOC_CONCAT(_default_, OOC_CONCAT(Name, _impl))) Params

/* ============================================================
 * VTable 初始化 - 在构造函数中使用
 *
 * Usage:
 *   void Shape_Init(Shape* self, int x, int y) {
 *       self->x = x;
 *       self->y = y;
 *       OOC_INIT_VTABLE(Shape, self)
 *   }
 *
 * 展开后等效于：
 *   self->vtable[Shape_Draw_IDX] = (void(*)(void*))Shape_default_Draw_impl;
 *   self->vtable[Shape_Area_IDX] = (void(*)(void*))Shape_default_Area_impl;
 * ============================================================ */
/*
 * VTable 初始化 - 约定使用 self 作为对象指针变量名
 * 要求：调用此宏的作用域中必须有名为 self 的指针变量指向当前对象
 *
 * Usage:
 *   void Shape_Init(Shape* self, int x, int y) {
 *       self->x = x;
 *       self->y = y;
 *       OOC_INIT_VTABLE(Shape)
 *   }
 */
#define OOC_VTABLE_ASSIGN(Class, Ret, Name, Params) \
    self->vtable[OOC_CONCAT(Class, OOC_CONCAT(_, OOC_CONCAT(Name, _IDX)))] = \
        (void (*)(void*))OOC_CONCAT(Class, OOC_CONCAT(_default_, OOC_CONCAT(Name, _impl)));

#define OOC_INIT_VTABLE(ClassName) \
    OOC_EXPAND(ClassName##_METHODS(OOC_VTABLE_ASSIGN))

/* ============================================================
 * 派生类覆盖 vtable 条目
 *
 * Usage (在 Circle_Init 中):
 *   OOC_OVERRIDE_METHOD(Circle, Shape, Draw, circle_draw_impl)
 *   OOC_OVERRIDE_METHOD(Circle, Shape, Area, circle_area_impl)
 *
 * 展开后等效于：
 *   ((Shape*)self)->vtable[Shape_Draw_IDX] = (void(*)(void*))circle_draw_impl;
 *   ((Shape*)self)->vtable[Shape_Area_IDX] = (void(*)(void*))circle_area_impl;
 * ============================================================ */
#define OOC_OVERRIDE_METHOD(DerivedClass, BaseClass, MethodName, ImplFn) \
    ((BaseClass*)self)->vtable[OOC_CONCAT(BaseClass, OOC_CONCAT(_, OOC_CONCAT(MethodName, _IDX)))] = \
        (void (*)(void*))ImplFn;

/* ============================================================
 * 基类 VTable 成员声明（放入基类结构体中）
 *
 * 展开后：void (*vtable[ClassName_VTABLE_SIZE])(void*);
 * ============================================================ */
#define OOC_VTABLE_MEMBER(ClassName) \
    void (*vtable[OOC_CONCAT(ClassName, _VTABLE_SIZE)])(void*);

#endif
