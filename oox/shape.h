#ifndef SHAPE_H
#define SHAPE_H

/* Forward declarations */
typedef struct Shape Shape;
typedef struct ShapeVtbl ShapeVtbl;

/* Virtual Method Table with Parent Link for Multi-Level RTTI */
struct ShapeVtbl {
    const ShapeVtbl *parent; /* NULL at root (Shape) */
    const char      *type_name;
    int  (*area)(const Shape *self);
    void (*destroy)(Shape *self);
};

/* Level 0 (Base): Shape */
struct Shape {
    const ShapeVtbl *vptr;
    int x;
    int y;
};

void        shp_init(Shape *self, const ShapeVtbl *vptr, int x, int y);
void        shp_move(Shape *self, int dx, int dy);
int         shp_area(const Shape *self);
void        shp_free(Shape *self);
const char *shp_type(const Shape *self);
int         shp_isa(const Shape *self, const ShapeVtbl *target);

/* Level 1: Rectangle -> Shape */
typedef struct Rect {
    Shape base;
    int width;
    int height;
} Rect;

Rect *rct_new(int x, int y, int w, int h);
int   shp_is_r(const Shape *self);
Rect *rct_cast(Shape *self);

/* Level 1: Circle -> Shape */
typedef struct Circle {
    Shape base;
    int radius;
} Circle;

void    cir_init(Circle *self, const ShapeVtbl *vptr, int x, int y, int r);
Circle *cir_new(int x, int y, int r);
int     shp_is_c(const Shape *self); /* True for Circle AND FilledCircle */
Circle *cir_cast(Shape *self);       /* Safe downcast to Circle */

/* Level 2: FilledCircle -> Circle -> Shape */
typedef struct FilledCircle {
    Circle base; /* Must be first member */
    int color;
} FilledCircle;

FilledCircle *fcir_new(int x, int y, int r, int color);
int           shp_isfc(const Shape *self); /* True only for FilledCircle */
FilledCircle *fcir_cst(Shape *self);       /* Safe downcast to FilledCircle */

#endif
