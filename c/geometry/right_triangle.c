#include <math.h>


// find side length given a length and the angle is opposite the desired side
double __rtriangle_length_angle_opposite(double angleRad, double side) {
    // TAN(a) = opposite / adjacent => opp = TAN(a) * adjt
    return tan(angleRad) * side;
}


// find area given hypotenuse and angle
double __rtriangle_area_hypot_angle(double hypotenuse, double angleRad) {
    // A = 1/2 bh
    // sin(a) = opp / hpot => opp = sin(a) * hpot
    // cos(a) = adj / hpot => adj = cos(a) * hpot
    const double opposite = sin(angleRad) * hypotenuse;
    const double adjacent = cos(angleRad) * hypotenuse;
    return 0.5 * opposite * adjacent;
}
