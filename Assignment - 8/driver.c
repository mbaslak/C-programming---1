#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define NUMC 10


typedef enum{ RGB, BGR, GRAY }Color;

void push(char stack[][NUMC], int  *top, char *input);
void pop(int *top);
int max_operation(int *chunk, int *corresponding_chunk_part, int chunk_size);
int avg_operation(int *chunk, int *corresponding_chunk_part, int chunk_size);
void print_output_file(int *chunk, int *line, int chunk_size, int (*operation)(int*, int*, int), int line_size, int value, int result[][80], Color color);
void create_input_file(); 
void getting_input(char stack[][NUMC], int *top, Color color);



int main() {

    char stack[3][NUMC];
    int i;
    int top = 0;
    char option[10];
    int flag;
    Color color;

    srand(time(NULL));

    printf("Please, enter three operation. (max, or avg)\n");
    i = 0;
    while(i < 3) {
        scanf("%s", option);
        if(strcmp(option, "max") == 0 || strcmp(option, "avg") == 0) {
            push(stack, &top, option);
            i++;
        }
        else printf("Please, enter operation in given format : (👍max, or avg)(❌ %s).\n", option);
    }

    flag = 1;
    while(flag) {
        printf("Please, enter an operation for the color. (rgb, bgr, or gray)\n");
        scanf("%s", option);
        if(strcmp(option, "rgb") == 0 || strcmp(option, "bgr") == 0 || strcmp(option, "gray") == 0) flag = 0;
        else printf("Please, enter operation in given format : (👍rgb, bgr, or gray)(❌ %s).\n\n", option);
    }
    

    
    if(strcmp(option, "rgb") == 0) color = RGB;
    if(strcmp(option, "bgr") == 0) color = BGR;
    if(strcmp(option, "gray") == 0) color = GRAY;

    create_input_file();

    getting_input(stack, &top, color);

    return 0;
    
}

void push(char stack[][NUMC], int  *top, char *input) {

    if(*top + 1 <= 3) {
        strcpy(stack[*top], input);
        *top += 1;
    }
    else printf("Max number of inputs was reached.\n");
}

void pop(int *top) {

    if(*top - 1 >= 0) {
        *top -= 1;
    }
    else printf("Whole operations have been applied.\n");
}

void create_input_file() {

    FILE *fp;
    int size_1;
    int size_2;
    int i;


    fp = fopen("input.txt", "w");

    if(fp != NULL) {

        size_1 = rand() % 3 + 1;
        
        switch(size_1) {
            case 1: size_1 = 3; break;
            case 2: size_1 = 6; break;
            case 3: size_1 = 9; break;
        }

        size_2 = rand() % 3 + 1;

        switch(size_2) {
            case 1: size_2 = 20; break;
            case 2: size_2 = 50; break;
            case 3: size_2 = 80; break;
        }

        fprintf(fp, "%d", rand() % 100 + 1);
        for(i = 0; i < size_1 - 1; i++) fprintf(fp, ",%d", rand() % 100 + 1);
        fprintf(fp, "\n");

        fprintf(fp, "%d", rand() % 100 + 1);
        for(i = 0; i < size_2 - 1; i++) fprintf(fp, ",%d", rand() % 100 + 1);
        fprintf(fp, "\n");

        fprintf(fp, "%d", rand() % 100 + 1);
        for(i = 0; i < size_2 - 1; i++) fprintf(fp, ",%d", rand() % 100 + 1);
        fprintf(fp, "\n");

        fprintf(fp, "%d", rand() % 100 + 1);
        for(i = 0; i < size_2 - 1; i++) fprintf(fp, ",%d", rand() % 100 + 1);
        fprintf(fp, "\n");
       
    }

    else {
        printf("The file did not open.\n");
        exit(1);
    }

    fclose(fp);
}

int max_operation(int *chunk, int *corresponding_chunk_part, int chunk_size) {

    int i;
    int great;
    int array[10];

    for(i = 0; i < chunk_size; i++) {
        array[i] = chunk[i] * corresponding_chunk_part[i];
    }

    
    great = 0;
    for(i = 0; i < chunk_size; i++) {
        if(great < array[i]) {
            great = array[i];
        }
    }

    return great;

}

int avg_operation(int *chunk, int *corresponding_chunk_part, int chunk_size) {

    int i;
    int sum;
    int avrg;
    int array[10];

    sum = 0;
    for(i = 0; i < chunk_size; i++) {
        array[i] = chunk[i] * corresponding_chunk_part[i];
        sum += array[i];
    }

    avrg = sum / chunk_size;

    return avrg;

}

void print_output_file(int *chunk, int *line, int chunk_size, int (*operation)(int*, int*, int), int line_size, int value, int result[][80], Color color) {


    int i;
    int j;
    int rslt[80];
    FILE *fp;

    for(i = 0; i < line_size - chunk_size + 1; i++) {
        rslt[i] = operation(chunk, &line[i], chunk_size);
    }
    
    if(color == RGB) {
        for(i = 0; i < line_size - chunk_size + 1; i++) {
            result[i][value] = rslt[i];
        }
    }
    else if(color == BGR) {
        for(i = 0; i < line_size - chunk_size + 1; i++) {
            result[i][2 - value] = rslt[i];
        }
    }
    else if(color == GRAY) {
        for(i = 0; i < line_size - chunk_size + 1; i++) {
            result[value][i] = rslt[i];
        }
    }

    if(value == 2) {

        fp = fopen("output.txt", "wt");

        if(fp == NULL) {
            printf("The file did not open.");
            exit(1);
        }

        if(color == RGB) {

            

            fprintf(fp, "RGB : -> ");
            fprintf(fp, "[%d, %d, %d]", result[0][0], result[0][1], result[0][2]);

            for(i = 1; i < line_size - chunk_size + 1; i++) {
                fprintf(fp, ", [%d, %d, %d]", result[i][0], result[i][1], result[i][2]);
            }
        }
        else if(color == BGR) {

            fprintf(fp, "BGR : -> ");
            fprintf(fp, "[%d, %d, %d]", result[0][0], result[0][1], result[0][2]);

            for(i = 1; i < line_size - chunk_size + 1; i++) {
                fprintf(fp, ", [%d, %d, %d]", result[i][0], result[i][1], result[i][2]);
            }
        }
        else if(color == GRAY) {

            fprintf(fp, "GRAY : -> ");

            for(i = 0; i < 3; i++)  {
                fprintf(fp, "[%d", result[i][0]);
                for(j = 1; j < line_size - chunk_size + 1; j++) {
                    fprintf(fp, ", %d", result[i][j]);
                }
                fprintf(fp, "]\n          ");
            }
        }

        fclose(fp);
    }

}
void getting_input(char stack[][NUMC], int *top, Color color) {

    int line[100];
    int chunk[10];
    int chunk_size;
    int line_size;
    char comma;
    int i, j;
    int rgb_bgr_gray[80][80];
    FILE *fp;

    fp = fopen("input.txt", "r");

    if(fp == NULL) {
        printf("The file did not open.");
        exit(1);
    }

    
    
    i = 1;
    fscanf(fp, "%d", &chunk[0]);
    fscanf(fp, "%c", &comma);
    
    while(comma != '\n') {
        if(fscanf(fp, "%d", &chunk[i])) i++;
        fscanf(fp, "%c", &comma);
    }
   
    
   chunk_size = i;

    
   
    for(i = 0; i < 3; i++) {
            
        j = 1;
        fscanf(fp, "%d", &line[0]);
        fscanf(fp, "%c", &comma);
        while(comma != '\n') { 
            if(fscanf(fp, "%d", &line[j])) j++;
            fscanf(fp, "%c", &comma);
        }

        if(i == 2) fclose(fp);
        
        line_size = j;

        
        if(color == RGB) {
            if(strcmp(stack[*top - 1], "max") == 0) print_output_file(chunk, line, chunk_size, max_operation, line_size, i, rgb_bgr_gray, RGB);
            else if(strcmp(stack[*top - 1], "avg") == 0) print_output_file(chunk, line, chunk_size, avg_operation, line_size, i, rgb_bgr_gray, RGB);
        }
        else if(color == BGR) {
            if(strcmp(stack[*top - 1], "max") == 0) print_output_file(chunk, line, chunk_size, max_operation, line_size, i, rgb_bgr_gray, BGR);
            else if(strcmp(stack[*top - 1], "avg") == 0) print_output_file(chunk, line, chunk_size, avg_operation, line_size, i, rgb_bgr_gray, BGR);
        }
        else if(color == GRAY) {
            if(strcmp(stack[*top - 1], "max") == 0) print_output_file(chunk, line, chunk_size, max_operation, line_size, i, rgb_bgr_gray, GRAY);
            else if(strcmp(stack[*top - 1], "avg") == 0) print_output_file(chunk, line, chunk_size, avg_operation, line_size, i, rgb_bgr_gray, GRAY);
        }

        pop(top);


    }
    

   

}