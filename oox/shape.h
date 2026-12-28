#ifndef SHAPE_H
#define SHAPE_H

/* Forward declarations */
typedef struct Shape Shape;
typedef struct ShapeVtbl ShapeVtbl;

/* Virtual Method Table */
struct ShapeVtbl {
    int  (*area)(const Shape *self);
    void (*destroy)(Shape *self);
};

/* Base Class */
struct Shape {
    const ShapeVtbl *vptr;
    int x;
    int y;
};

/* Base Class Methods */
void shp_init(Shape *self, const ShapeVtbl *vptr, int x, int y);
void shp_move(Shape *self, int dx, int dy);
int  shp_area(const Shape *self);
void shp_free(Shape *self);

/* Derived Class 1: Rectangle */
typedef struct Rect {
    Shape base; /* Must be first member */
    int width;
    int height;
} Rect;

Rect *rct_new(int x, int y, int w, int h);

/* Derived Class 2: Circle */
typedef struct Circle {
    Shape base; /* Must be first member */
    int radius;
} Circle;

Circle *cir_new(int x, int y, int r);

#endif
