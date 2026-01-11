#include <math.h>

double __rectangle_side_perimeter(double perimeter, double side) {
    // P = 2l + 2w => P - 2s = 2l => (P - 2s) / 2 = l
    return (perimeter - 2 * side) / 2;
}
