#ifndef SHAPE_H
#define SHAPE_H

typedef struct Shape Shape;
typedef struct ShapeVtbl ShapeVtbl;

struct ShapeVtbl {
    const ShapeVtbl *parent;
    const char      *type_name;
    int  (*area)(const Shape *self);
    void (*draw)(const Shape *self);    /* Virtual method to override */
    void (*destroy)(Shape *self);
};

struct Shape {
    const ShapeVtbl *vptr;
    int x;
    int y;
};

/* Base Class Methods */
void        shp_init(Shape *self, const ShapeVtbl *vptr, int x, int y);
void        shp_move(Shape *self, int dx, int dy);
int         shp_area(const Shape *self);
void        shp_draw(const Shape *self); /* Calls vptr->draw */
void        shp_free(Shape *self);
const char *shp_type(const Shape *self);
int         shp_isa(const Shape *self, const ShapeVtbl *target);

/* Level 1: Rectangle */
typedef struct Rect {
    Shape base;
    int width;
    int height;
} Rect;

Rect *rct_new(int x, int y, int w, int h);
int   shp_is_r(const Shape *self);
Rect *rct_cast(Shape *self);

/* Level 1: Circle */
typedef struct Circle {
    Shape base;
    int radius;
} Circle;

void    cir_init(Circle *self, const ShapeVtbl *vptr, int x, int y, int r);
Circle *cir_new(int x, int y, int r);
int     shp_is_c(const Shape *self);
Circle *cir_cast(Shape *self);

/* Level 2: FilledCircle -> Circle -> Shape */
typedef struct FilledCircle {
    Circle base;
    int color;
} FilledCircle;

FilledCircle *fcir_new(int x, int y, int r, int color);
int           shp_isfc(const Shape *self);
FilledCircle *fcir_cst(Shape *self);

#endif
