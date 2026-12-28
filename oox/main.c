#include <stdio.h>
#include "shape.h"

int main(void) {
    Shape *fc = (Shape *)fcir_new(5, 5, 10, 42);
    if (fc) {
        shp_draw(fc); /* Prints: Shape at (5,5) [Circle r=10] [Fill color=42] */
        printf("\n");
        shp_free(fc);
    }
    return 0;
}
