#include <math.h>

double __inscribed_circle_triangle_radius(double a, double b, double c) {
    double semi_perimeter = (a + b + c) / 2;
    double numerator = (semi_perimeter - a) * (semi_perimeter - b) * (semi_perimeter - c);
    double denominator = semi_perimeter;
    double radius = sqrt(numerator / denominator);
    return radius;
}
