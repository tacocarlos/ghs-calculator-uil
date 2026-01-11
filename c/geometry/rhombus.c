#include <math.h>

// calculates area of rhombus using the "base-height" formula
double __rhombus_area_bh(double base, double height) {
    return base * height;
}

double __rhombus_area_diag(double diag1, double diag2) {
    return (diag1 * diag2) / 2;
}

double __rhombus_area_trig(double base, double angleRad) {
    return base*base * sin(angleRad);
}

enum RHOMBUS_AREA_CHOICE {
    BASE_HEIGHT,
    DIAGONALS,
    TRIGONOMETRY
};

double rhombus_area(enum RHOMBUS_AREA_CHOICE choice, double param1, double param2) {
    switch (choice) {
        case BASE_HEIGHT:
            return __rhombus_area_bh(param1, param2);
        case DIAGONALS:
            return __rhombus_area_diag(param1, param2);
        case TRIGONOMETRY:
            return __rhombus_area_trig(param1, param2);
        default:
            return 0.0;
    }
}
