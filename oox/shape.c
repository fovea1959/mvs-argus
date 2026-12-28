#include <stdlib.h>
#include "shape.h"

/* --- Base Class Implementation --- */
void shp_init(Shape *self, const ShapeVtbl *vptr, int x, int y) {
    self->vptr = vptr;
    self->x = x;
    self->y = y;
}

void shp_move(Shape *self, int dx, int dy) {
    if (self) {
        self->x += dx;
        self->y += dy;
    }
}

int shp_area(const Shape *self) {
    return (self && self->vptr && self->vptr->area)
         ? self->vptr->area(self)
         : 0;
}

void shp_free(Shape *self) {
    if (self && self->vptr && self->vptr->destroy) {
        self->vptr->destroy(self);
    }
}

const char *shp_type(const Shape *self) {
    return (self && self->vptr && self->vptr->type_name)
         ? self->vptr->type_name
         : "Unknown";
}

/* --- Derived Class 1: Rect --- */
static int rct_area(const Shape *self) {
    const Rect *r = (const Rect *)self;
    return r->width * r->height;
}

static void rct_destroy(Shape *self) {
    free(self);
}

static const ShapeVtbl rect_vtable = {
    "Rect",
    rct_area,
    rct_destroy
};

Rect *rct_new(int x, int y, int w, int h) {
    Rect *r = malloc(sizeof(Rect));
    if (r) {
        shp_init(&r->base, &rect_vtable, x, y);
        r->width = w;
        r->height = h;
    }
    return r;
}

int shp_is_r(const Shape *self) {
    return self != NULL && self->vptr == &rect_vtable;
}

Rect *rct_cast(Shape *self) {
    return shp_is_r(self) ? (Rect *)self : NULL;
}

/* --- Derived Class 2: Circle --- */
static int cir_area(const Shape *self) {
    const Circle *c = (const Circle *)self;
    return (314 * c->radius * c->radius) / 100;
}

static void cir_destroy(Shape *self) {
    free(self);
}

static const ShapeVtbl circle_vtable = {
    "Circle",
    cir_area,
    cir_destroy
};

Circle *cir_new(int x, int y, int radius) {
    Circle *c = malloc(sizeof(Circle));
    if (c) {
        shp_init(&c->base, &circle_vtable, x, y);
        c->radius = radius;
    }
    return c;
}

int shp_is_c(const Shape *self) {
    return self != NULL && self->vptr == &circle_vtable;
}

Circle *cir_cast(Shape *self) {
    return shp_is_c(self) ? (Circle *)self : NULL;
}
