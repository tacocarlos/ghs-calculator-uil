#include <math.h>
#define PI 3.14159

double __hemisphere_diameter_surface(double surfaceArea) {
    // SA = 3 PI r^2
    double radius = sqrt(surfaceArea / (3 * PI));
    return radius * 2;
}
