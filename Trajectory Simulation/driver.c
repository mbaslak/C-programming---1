#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void menu();
void rocket_parameters();
void simulating(int value);
void display(FILE *file, float f_time, float f_alt);
void graphing(int alt, int t1, int t2, int f_time, int value, FILE *fp);


int main() {

    menu();
    return 0;
}

void menu() {

    int flag = 1;
    int option;


    while(flag) { 
        
        printf("Welcome to the Rocket Launch Simulator!\n");
        printf("---------------------------------------\n");
        printf("1. Enter launch parameters\n");
        printf("2. Simulate rocket trajectory\n");
        printf("3. Save trajectory data\n");
        printf("4. Exit\n\n");
        printf("Choice: ");
        
        scanf("%d", &option);
        while(getchar() != '\n');

        switch(option) {

            case 1: rocket_parameters(); break;
            case 2: simulating(0); break;
            case 3: simulating(1); break;
            case 4: printf("Rocket Launch Simulator is being closed...\n");
                    exit(0);
            default: printf("Please, enter valid option.\n");
        }
    }
}

void rocket_parameters() {

    FILE *fp; /*rocket_data.txt*/
    float  v0; /*Initial velocity*/
    float g; /*The gravity acceleration*/
    float h; /* First position*/
    float alt = h; /*Heigth*/
    int time = 0; /*Time (seconds)*/
    float f_time; /*Fligth time*/
    int status1, status2, status3; /*To check the inputs*/
    

    fp = fopen("rocket_data.txt", "w+");

    if(fp == NULL) {

        printf("The file did not open.");

        exit(1);
    }

    while(1) {
        printf("\nEnter initial velocity (m/s): ");
        status1 = scanf("%f", &v0);
        while(getchar() != '\n');

        printf("\nEnter gravity (m/s², default 9.8): ");
        status2 = scanf("%f", &g);
        while(getchar() != '\n');

        printf("\nEnter launch heigth (m): ");
        status3 = scanf("%f", &h);
        while(getchar() != '\n');

        if(status1 == 1 && status2 == 1 && status3 == 1) break;
        else printf("\nPlease, enter proper inputs!!!\n");
    }
    fprintf(fp, "%.1f %.1f %.1f\n", v0, g, h);

    f_time = (v0 + sqrt(v0 * v0 + 2 * g * h)) / g;
    
   
    
    while(time <= f_time) {

        alt = (((-1) * g * time * time ) / 2) +  (v0 * time) + h;
        
        fprintf(fp, "%d %.1f\n", time, alt);
       
        time++;
    }

    printf("\nRocket parameters saved to rocket_data.txt!\n");
   
    fclose(fp);
    
}

void simulating(int value) {

    FILE *fp; /*rocket_data.txt*/
    FILE *file; /*list.txt*/
    FILE *garbage; /*It is sent to graphing function*/
    float f_time; /*Fligth time*/
    float f_alt; /*Max heigth*/
    float  v0; /*Initial velocity*/
    float g; /*The gravity acceleration*/
    float h; /*Initial position*/
    int time; /*Time (seconds)*/
    float alt; /*Heigth*/
    int alt_int; /*Heigth (Integer)*/
    int status = 2; /*To check the end of the file*/
    int f_alt_int; /*Max heigth (integer)*/
    int f_time_int; /*Fligth time (integer)*/
    int t, t1, t2;
    int i, j;
    int flag;  /*To properly place values of t1 and t2 in the loop*/
    
    

    fp = fopen("rocket_data.txt","r");

    if(fp == NULL) {
        printf("The file did not open\n");
        exit(1);
    }

    file = fopen("list.txt", "w");
    fclose(file);

    file = fopen("list.txt","r+");

    if(file == NULL) {
        printf("The file did not open\n");
        exit(1);
    }


    fscanf(fp, "%f %f %f", &v0, &g, &h);

    if(value == 0) {
        printf("\nReading rocket parameters from file...\n");
        printf("\nEquation: h(t) = -%.1f * t^2 + %.0f * t + %.0f\n", (g / 2), v0, h);
        printf("\nSimulating trajectory...\n\n");
    }
    

    f_time = (v0 + sqrt(v0 * v0 + 2 * g * h)) / g;
    f_alt = (v0 * v0) / (2 * g) + h;

    f_time_int = (int)(f_time + 0.5);
    f_alt_int = (int)(f_alt + 0.5);

    if(f_alt_int % 5 > 2) f_alt_int += 5;

    f_alt_int = f_alt_int - f_alt_int % 5;

    status = fscanf(fp, "%d %f", &time, &alt);
    while(status == 2) {
        
        alt += 0.5;
        alt = (int)alt;
        alt_int = alt;

        if(alt_int % 5 > 2) alt_int += 5;
        alt_int = alt_int - alt_int % 5;
       
        fprintf(file, "%d %d\n", alt_int, time);
        status = fscanf(fp, "%d %f", &time, &alt);
    }
    rewind(file);
    if(value == 1) display(file, f_time, f_alt);
   
    else {
    for(i = f_alt_int; i >= 0; i -= 5) {
        t1 = 0, t2 = 0;
        flag = 0;
        status = fscanf(file, "%d %d", &j, &t);
        while(status == 2) {
            if((i == j) && (flag == 0)) {
                t1 = t;
                flag = 1;
            }
            else if((i == j) && (flag == 1)) {
                t2 = t;
                break;
            }
            status = fscanf(file, "%d %d", &j, &t);
        }
        if(t1 == 0 && t2 == 0) {
            if(flag == 0) {
                t1 = -1;
                t2 = -1;
            }
        }
        if(t1 != 0 && t2 == 0) {
            t2 = -1;
        }
        rewind(file);
        graphing(i, t1, t2, f_time_int, 0, garbage);
        

    }
    }
    printf("\n");
    remove("list.txt");

    fclose(fp);
    fclose(file);

}

void display(FILE *file, float f_time, float f_alt) {

    int i;
    int t, t1, t2;
    int flag;
    int status;
    int j;
    int f_time_int;
    int f_alt_int;
    FILE *fp; /*trajectory.txt*/

    fp = fopen("trajectory.txt","w");
        if(fp == NULL) {
            printf("The file did not open.");
            exit(1);
        }

    f_time_int = (int)(f_time + 0.5);
    f_alt_int = (int)(f_alt + 0.5);

    if(f_alt_int % 5 > 2) f_alt_int += 5;

    f_alt_int = f_alt_int - f_alt_int % 5;



    printf("\nSaving trajectory data...\n\n");
    printf("Maximum altitude: %.2f meters\n\n", f_alt);
    printf("Total flight duration: %.2f seconds\n\n", f_time);

    fprintf(fp, "Maximum altitude: %.2f meters\n\n", f_alt);
    fprintf(fp, "Total flight duration: %.2f seconds\n\n", f_time);



    for(i = f_alt_int; i >= 0; i -= 5) {
        t1 = 0, t2 = 0;
        flag = 0;
        status = fscanf(file, "%d %d", &j, &t);
        while(status == 2) {
            if((i == j) && (flag == 0)) {
                t1 = t;
                flag = 1;
            }
            else if((i == j) && (flag == 1)) {
                t2 = t;
                break;
            }
            status = fscanf(file, "%d %d", &j, &t);
        }
        if(t1 == 0 && t2 == 0) {
            if(flag == 0) {
                t1 = -1;
                t2 = -1;
            }
        }
        if(t1 != 0 && t2 == 0) {
            t2 = -1;
        }
        rewind(file);
        graphing(i, t1, t2, f_time_int, 1, fp);
        

    }

    printf("Graph saved to trajectory.txt!\n");

    fclose(fp);
}

void graphing(int alt, int t1, int t2, int f_time, int value, FILE *file) {

    int i;
    
    
    if(alt == 0) {

        if(value == 1) fprintf(file, "   0 ");
        else printf("   0 ");

        for(i = 0; i <= f_time; i++) {
            if(value == 1) fprintf(file, "|---");
            else printf("|---");
        }

        if(value == 1)  fprintf(file, "\n      ");
        else printf("\n      ");

        for(i = 0; i <= f_time; i++) {
            if(value == 1) fprintf(file, "%d   ", i);
            else printf("%d   ", i);
        }
        return;
    }
    
    if((alt % 10) == 5) {
        if(value == 1) fprintf(file, "      ");
        else printf("      ");
    }
    else if((alt % 10) == 0) {
        if(value == 1)  fprintf(file, "%4d |", alt);
        else printf("%4d |", alt);
    }

    for(i = 0; i <= f_time; i++) {

       if(i == t1 || i == t2) {
            if(value == 1) fprintf(file, "#   ");
            else printf("#   ");
       }
        
        else {
            if(value == 1) fprintf(file, "    ");
            else printf("    ");
        }
    }
    if(value == 1) fprintf(file, "\n");
    else printf("\n");


   
}
    
