#include <stdio.h>
#include "shape.h"

int main(void) {
    Shape *shapes[2];
    int i;

    shapes[0] = (Shape *)rct_new(10, 20, 5, 4);
    shapes[1] = (Shape *)cir_new(0, 0, 10);

    for (i = 0; i < 2; i++) {
        Shape *s = shapes[i];
        Circle *c;
        Rect *r;

        if (!s) continue;

        printf("Type: %s | Area: %d", shp_type(s), shp_area(s));

        /* Safe dynamic cast to access derived fields */
        if ((c = cir_cast(s)) != NULL) {
            printf(" | Radius: %d\n", c->radius);
        } else if ((r = rct_cast(s)) != NULL) {
            printf(" | WxH: %dx%d\n", r->width, r->height);
        }

        shp_free(s);
    }

    return 0;
}
