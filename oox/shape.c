#include <stdlib.h>
#include "shape.h"

/* --- Level 0: Shape --- */
static int shp_def_area(const Shape *self) {
    (void)self;
    return 0;
}

static void shp_def_destroy(Shape *self) {
    free(self);
}

static const ShapeVtbl shape_vtable = {
    NULL,           /* Root of hierarchy */
    "Shape",
    shp_def_area,
    shp_def_destroy
};

void shp_init(Shape *self, const ShapeVtbl *vptr, int x, int y) {
    self->vptr = vptr ? vptr : &shape_vtable;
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

/* Walk vtable parent chain for multi-level is-a check */
int shp_isa(const Shape *self, const ShapeVtbl *target) {
    const ShapeVtbl *v;
    if (!self || !target) return 0;
    for (v = self->vptr; v != NULL; v = v->parent) {
        if (v == target) return 1;
    }
    return 0;
}

/* --- Level 1: Rect -> Shape --- */
static int rct_area(const Shape *self) {
    const Rect *r = (const Rect *)self;
    return r->width * r->height;
}

static const ShapeVtbl rect_vtable = {
    &shape_vtable,  /* Parent class */
    "Rect",
    rct_area,
    shp_def_destroy /* Inherit default destructor */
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
    return shp_isa(self, &rect_vtable);
}

Rect *rct_cast(Shape *self) {
    return shp_is_r(self) ? (Rect *)self : NULL;
}

/* --- Level 1: Circle -> Shape --- */
static int cir_area(const Shape *self) {
    const Circle *c = (const Circle *)self;
    return (314 * c->radius * c->radius) / 100;
}

static const ShapeVtbl circle_vtable = {
    &shape_vtable,  /* Parent class */
    "Circle",
    cir_area,
    shp_def_destroy
};

void cir_init(Circle *self, const ShapeVtbl *vptr, int x, int y, int radius) {
    shp_init(&self->base, vptr ? vptr : &circle_vtable, x, y);
    self->radius = radius;
}

Circle *cir_new(int x, int y, int radius) {
    Circle *c = malloc(sizeof(Circle));
    if (c) {
        cir_init(c, &circle_vtable, x, y, radius);
    }
    return c;
}

int shp_is_c(const Shape *self) {
    return shp_isa(self, &circle_vtable);
}

Circle *cir_cast(Shape *self) {
    return shp_is_c(self) ? (Circle *)self : NULL;
}

/* --- Level 2: FilledCircle -> Circle -> Shape --- */
static const ShapeVtbl fcircle_vtable = {
    &circle_vtable, /* Parent class is Circle */
    "FilledCircle",
    cir_area,       /* Inherits Circle's area calculation */
    shp_def_destroy
};

FilledCircle *fcir_new(int x, int y, int radius, int color) {
    FilledCircle *fc = malloc(sizeof(FilledCircle));
    if (fc) {
        cir_init(&fc->base, &fcircle_vtable, x, y, radius);
        fc->color = color;
    }
    return fc;
}

int shp_isfc(const Shape *self) {
    return shp_isa(self, &fcircle_vtable);
}

FilledCircle *fcir_cst(Shape *self) {
    return shp_isfc(self) ? (FilledCircle *)self : NULL;
}
