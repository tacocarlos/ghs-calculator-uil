
// calculates the missing side length of a rectangular prism given its volume and two side lengths
double __rectprism_length_volume(double volume, double s1, double s2) {
    // V = bwh = s1 * s2 * l
    //      =>  l = V / (s1 * s2)
    return volume / (s1 * s2);
}
