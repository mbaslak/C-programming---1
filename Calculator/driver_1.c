#include <stdio.h>

int main() {

    float a1, b1, expect1, exper1, error1, percent1; /*a is first operand, b is second operand.*/
    float a2, b2, expect2, exper2, error2, percent2; /*exper is experimental result.*/
    float a3, b3, expect3, exper3, error3, percent3; /*expect is expected result.*/
    float a4, b4, expect4, exper4, error4, percent4; /*percent is error percentage.*/
    float avrg; /*Average of error percentages.*/

    char oprt1, oprt2, oprt3, oprt4;

    /*First Operation*/
    printf("Enter an operation (Example: 3+2): ");
    scanf("%f%c%f",&a1, &oprt1, &b1);

    if(oprt1 == '+') {
        expect1 = a1 + b1;
        exper1 = a1 - b1;
        
    }
    else if(oprt1 == '-') {
        expect1 = a1 - b1;
        exper1 = a1 * b1;
        
    }
    else if(oprt1 == '*') {
        expect1 = a1 * b1;
        exper1 = a1 + b1;
    }
    else if(oprt1 == '/') {
        expect1 = a1 / b1;
        exper1 = a1 - b1;
        if(b1 == 0) {
            printf("\n\nDenominator cannot be zero duo to undefinition.");
            printf("\n\nPlease, restart the calculator...");
            return 0;
        }
    }
    else{
        printf("\n\nPlease, select correct operation.");
        printf("Please, restart the calculator...");
        return 0;
    }
    if(expect1 == 0) { 
        printf("\n\nExpexted cannot be zero.");
        printf("\n\nPlease, restart the calculator...");
        return 0;
    }

    error1 = expect1 - exper1;
    if(error1 < 0) error1 *= -1; /*Absolute value of error is being taken.*/

    percent1 = (error1 / expect1) * 100;

    printf("\nExpected Result: %.2f", expect1);
    printf("\n\nExperimental Result: %.2f", exper1);
    printf("\n\nError:%.2f", error1);
    printf("\n\nError Percentage: %.2f%%", percent1);
    /*First Operation*/




    /*Second Operation*/
    printf("\n\nEnter an operation (Example: 3+2): ");
    scanf("%f%c%f",&a2, &oprt2, &b2);

    if(oprt2 == '+') {
        expect2 = a2 + b2;
        exper2 = a2 - b2;
    }
    else if(oprt2 == '-') {
        expect2 = a2 - b2;
        exper2 = a2 * b2;
    }
    else if(oprt2 == '*') {
        expect2 = a2 * b2;
        exper2 = a2 + b2;
    }
    else if(oprt2 == '/') {
        expect2 = a2 / b2;
        exper2 = a2 - b2;
        if(b2 == 0) {
            printf("\n\nDenominator cannot be zero duo to undefinition.");
            printf("\n\nPlease, restart the calculator...");
            return 0;
        }
    }
    else{
        printf("\n\nPlease, select correct operation.");
        printf("Please, restart the calculator...");
        return 0;
    }
    if(expect2 == 0) {
        printf("\n\nExpexted cannot be zero.");
        printf("\n\nPlease, restart the calculator...");
        return 0;
    }

    error2 = expect2 - exper2;
    if(error2 < 0) error2 *= -1;

    percent2 = (error2 / expect2) * 100;

    printf("\nExpected Result: %.2f", expect2);
    printf("\n\nExperimental Result: %.2f", exper2);
    printf("\n\nError:%.2f", error2);
    printf("\n\nError Percentage: %.2f%%", percent2);
     /*Second Operation*/



    /*Third Operation*/
    printf("\n\nEnter an operation (Example: 3+2): ");
    scanf("%f%c%f",&a3, &oprt3, &b3);

    if(oprt3 == '+') {
        expect3 = a3 + b3;
        exper3 = a3 - b3;
    }
    else if(oprt3 == '-') {
        expect3 = a3 - b3;
        exper3 = a3 * b3;
    }
    else if(oprt3 == '*') {
        expect3 = a3 * b3;
        exper3 = a3 + b3;
    }
    else if(oprt3 == '/') {
        expect3 = a3 / b3;
        exper3 = a3 - b3;
        if(b3 == 0) {
            printf("\n\nDenominator cannot be zero duo to undefinition.");
            printf("\n\nPlease, restart the calculator...");
            return 0;
        }
    }
    else{
        printf("\n\nPlease, select correct operation.");
        printf("Please, restart the calculator...");
        return 0;
    }
    if(expect3 == 0) {
        printf("\n\nExpexted cannot be zero.");
        printf("\n\nPlease, restart the calculator...");
        return 0;
    }

    error3 = expect3 - exper3;
    if(error3 < 0) error3 *= -1;

    percent3 = (error3 / expect3) * 100;

    printf("\nExpected Result: %.2f", expect3);
    printf("\n\nExperimental Result: %.2f", exper3);
    printf("\n\nError:%.2f", error3);
    printf("\n\nError Percentage: %.2f%%", percent3);
    /*Third Operation*/


    /*Fourth Operation*/
    printf("\n\nEnter an operation (Example: 3+2): ");
    scanf("%f%c%f",&a4, &oprt4, &b4);

    if(oprt4 == '+') {
        expect4 = a4 + b4;
        exper4 = a4 - b4;
    }
    else if(oprt4 == '-') {
        expect4 = a4 - b4;
        exper4 = a4 * b4;
    }
    else if(oprt4 == '*') {
        expect4 = a4 * b4;
        exper4 = a4 + b4;
    }
    else if(oprt4 == '/') {
        expect4 = a4 / b4;
        exper4 = a4 - b4;
        if(b4 == 0) {
            printf("\n\nDenominator cannot be zero duo to undefinition.");
            printf("\n\nPlease, restart the calculator...");
            return 0;
        }
    }
    else{
        printf("\n\nPlease, select correct operation.");
        printf("Please, restart the calculator...");
        return 0;
    }
    if(expect4 == 0) {
        printf("\n\nExpexted cannot be zero.");
        printf("\n\nPlease, restart the calculator...");
        return 0;
    }

    error4 = expect4 - exper4;
    if(error4 < 0) error4 *= -1;

    percent4 = (error4 / expect4) * 100;

    printf("\nExpected Result: %.2f", expect4);
    printf("\n\nExperimental Result: %.2f", exper4);
    printf("\n\nError:%.2f", error4);
    printf("\n\nError Percentage: %.2f%%", percent4);
    /*Fourth Operation*/


    
    avrg = (percent1 + percent2 + percent3 + percent4) / 4; /*The average of error percentages is being taken.*/
    printf("\n\n Average Error Value: %.2f%%", avrg);


    

    return 0;
}