#include <stdio.h>
#define PI 3.14

int main() {

    float diameter;
    printf("Please, enter the diameter of the circle.\n\n");
    scanf("%f",&diameter);

    float radius = (diameter / 2);
    printf("r = %.1f\n\n", radius);

    float area = 4 * PI * radius * radius;
    printf("Area of sphere: %.2f", area);

    return 0;
}