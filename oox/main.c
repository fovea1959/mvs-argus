#include <stdio.h>
#include "shape.h"

int main(void) {
    Shape *shapes[2];
    int i;

    shapes[0] = (Shape *)rct_new(10, 20, 5, 4);
    shapes[1] = (Shape *)cir_new(0, 0, 10);

    for (i = 0; i < 2; i++) {
        if (shapes[i]) {
            shp_move(shapes[i], 2, 3);
            printf("Shape %d -> Pos: (%d,%d), Area: %d\n",
                   i, shapes[i]->x, shapes[i]->y, shp_area(shapes[i]));
            shp_free(shapes[i]);
        }
    }

    return 0;
}
