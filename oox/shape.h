#ifndef SHAPE_H
#define SHAPE_H

/* Forward declarations */
typedef struct Shape Shape;
typedef struct ShapeVtbl ShapeVtbl;

/* Virtual Method Table */
struct ShapeVtbl {
    const char *type_name; /* Optional: useful for debugging/logging */
    int  (*area)(const Shape *self);
    void (*destroy)(Shape *self);
};

/* Base Class */
struct Shape {
    const ShapeVtbl *vptr;
    int x;
    int y;
};

/* Base Class Methods & RTTI */
void        shp_init(Shape *self, const ShapeVtbl *vptr, int x, int y);
void        shp_move(Shape *self, int dx, int dy);
int         shp_area(const Shape *self);
void        shp_free(Shape *self);
const char *shp_type(const Shape *self);

/* Derived Class 1: Rectangle */
typedef struct Rect {
    Shape base;
    int width;
    int height;
} Rect;

Rect *rct_new(int x, int y, int w, int h);
int   shp_is_r(const Shape *self); /* Returns 1 if Rect, 0 otherwise */
Rect *rct_cast(Shape *self);       /* Safe downcast: returns NULL if not Rect */

/* Derived Class 2: Circle */
typedef struct Circle {
    Shape base;
    int radius;
} Circle;

Circle *cir_new(int x, int y, int r);
int     shp_is_c(const Shape *self); /* Returns 1 if Circle, 0 otherwise */
Circle *cir_cast(Shape *self);       /* Safe downcast: returns NULL if not Circle */

#endif
