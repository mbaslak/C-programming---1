#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void placement_ships(int value);
void grid();
void menu();
int comparison(int y, int x, int *counter, int *cnt_2, int *cnt_3, int *cnt_4, int *cnt);
void update_counters(int *counter, int *cnt_2, int *cnt_3, int *cnt_4, int *cnt);
int checking(int y, int x);
int isThere_data();
void reset();


int main() {

    srand(time(NULL));
    menu();

    return 0;

}

void menu() {

    char option; 
    char option_1; 
    int y, x;
    int cnt_2 = 0, cnt_3 = 0, cnt_4 = 0, counter = 0, cnt = 0;
    int control;
    int status;
    int value;
    
    printf("📢Welcome to Battleship Game!\n\n");
    
    value = isThere_data();
    if(value == 1) {
        placement_ships(2);
        placement_ships(3);
        placement_ships(3);
        placement_ships(4);
    }
    grid();

    while(1) {
       
    
        printf("Enter coordinates (X to quit): ");

        if(scanf("%d %d", &y, &x) != 2) {
            scanf("%c", &option);
            while(getchar() != '\n');
            if(option != 'X') {
                printf("Please, enter X to quit\n");
                continue;
            }
        }
        else {
            control = checking(y, x);
            if(control == 1) continue;
        }


        
       
        if(option == 'X') {
            while(1) {
                printf("Is your round saved or not? (Y / N) ");
                scanf("%c", &option_1);
                while(getchar() != '\n');

                if(option_1 == 'Y') {
                    printf("Battleship game is being closed...(The game is saved)");
                    exit(0);
                }
                else if(option_1 == 'N') {
                    reset();
                    printf("Battleship game is being closed...(The game is not saved)");
                    exit(0);
                }
                else {
                    printf("Please, enter proper input.\n");
                }
        }
            
        }

        

        value = comparison(y, x, &counter, &cnt_2, &cnt_3, &cnt_4, &cnt);
        if(value == 0) {
            while(1) {
                while(getchar() != '\n');
                printf("Press 'N' to play again or 'X' to exit: ");
                scanf("%c", &option_1);
                

                if(option_1 != 'X' && option_1 != 'N') {
                    printf("Please,  enter proper input!\n");
                    continue;
                }
                reset();
                if(option_1 == 'N') {
                    printf("The new game is created...\n");
                    placement_ships(2);
                    placement_ships(3);
                    placement_ships(3);
                    placement_ships(4);
                    menu();
                }
                else if(option_1 == 'X') {
                    printf("Battleship game is being closed...");
                    exit(0);
                }
            }
        }

    }
}

int isThere_data() {
    
    FILE *fp;
    FILE *file;
    

    fp = fopen("ships.txt", "a+");
    file = fopen("battleship_log.txt", "a");
    
    if(fp == NULL) {
        printf("The file did not open.");
        fclose(file);
        exit(1);
    }
    if(file == NULL) {
        printf("The file did not open.");
        fclose(fp);
        exit(1);
    }
    fclose(file);

    if(fgetc(fp) == EOF) {
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}

int checking(int y, int x) {

    FILE *fp;
    int yi;
    int xi;
    int status;
    char a;

    fp = fopen("battleship_log.txt", "r");

    if(fp == NULL) {
        printf("The file did not open.");
        exit(1);
    }

    if(y < 0 || y > 9 || x < 0 || x > 9) {
        printf("Invalid coordinates! Please enter values between 0 and 9.\n");
        fclose(fp);
        return 1;
    }
    
    while(!feof(fp)) {
        while((status = fscanf(fp, "%d %d", &yi, &xi)) != 2 && status != EOF) fscanf(fp, "%c", &a);
        if(status == EOF) {
            yi = -1;
            xi = -1;
        }

        if(yi == y && xi == x) {
            printf("This coordinates were entered. Please, enter new coordinates.\n");
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void reset() {

    FILE *fp;
    FILE *file;

    fp = fopen("ships.txt", "w");
    file = fopen("battleship_log.txt", "w");

    if(fp == NULL) {
        printf("The file did not open.");
        fclose(file);
        exit(1);
    }
    if(file == NULL) {
        printf("The file did not open.");
        fclose(fp);
        exit(1);
    }
    fclose(fp);
    fclose(file);

}

int comparison(int y, int x, int *counter, int *cnt_2, int *cnt_3, int *cnt_4, int *cnt) {

    FILE *fp;
    FILE *file;
    int yi;
    int xi;
    int size;
    int flag;

    fp = fopen("ships.txt", "r");
    file = fopen("battleship_log.txt", "a");

    if(fp == NULL) {
        printf("The file did not open.");
        fclose(file);
        exit(0);
    }
    if(file == NULL) {
        printf("The file did not open.");
        fclose(fp);
        exit(0);
    }

    flag = 0;
    while(fscanf(fp, "%d %d %d", &yi, &xi, &size) != EOF) {
        if(yi == y && xi == x) {
            fprintf(file, "Shot: %d %d - HIT\n", yi, xi);
            fclose(file);
            fclose(fp);
            printf("HIT! 🎯\n");
            update_counters(counter, cnt_2, cnt_3, cnt_4, cnt);
            if(size == *cnt_2) {
                printf("Congratulations! You sank a %d-cell ship! 🚢🔥\n", size);
                *cnt_2 = 0;
            }
            else if(size == *cnt_3) {
                printf("Congratulations! You sank a %d-cell ship! 🚢🔥\n", size);
                *cnt_3 = 0;
            }
            else if(size == *cnt_4) {
                printf("Congratulations! You sank a %d-cell ship! 🚢🔥\n", size);
                *cnt_4 = 0;
            }
            if(*counter == 12) {
                printf("\n🎉All ships are sunk! Total shots: %d\n", *cnt);
                file = fopen("battleship_log.txt", "a");
                fprintf(file, "\n🎉All ships are sunk! Total shots: %d\n", *cnt);
                grid();
                fclose(file);
                return 0;
            }
                         
            grid();
            flag = 1;
            break;
        }
            
        }
    
    if(flag == 0) {
        fprintf(file, "Shot: %d %d - MISS\n", y, x);
        fclose(file);
        fclose(fp);
        printf("MISS! ❌\n");
        grid();
        return 1;
        
    }
    return 1;
    
}

void placement_ships(int value) {

    FILE *fp;
    int flag;
    int x, xi, xj;
    int y, yi, yj;
    int i;
    int value_i;
    int counter;

   
    fp = fopen("ships.txt", "a+");

    if(fp == NULL) {
        printf("The file did not open.");
        exit(1);
    }

    flag = rand() % 2;

    if(flag == 1) { 

        x = rand() % 10;
        y = rand() % 10;
        while(y + value - 1 >= 10) y = rand() % 10;
       
        counter = 0;
        for(yj = y; yj < y + value; yj++) {
            while(fscanf(fp, "%d %d %d", &yi, &xi, &value_i) != EOF) {
                    if(yi == yj && xi == x) counter++;
            }
            rewind(fp);
        }
        if(counter != 0) {
            placement_ships(value);
            fclose(fp);
            return;
        }
        else {
            for(i = 0; i < value; i++) {
                fprintf(fp, "%d %d %d\n", y, x, value);
                y++;
            }
        }
    }

    
    
    else if(flag == 0) {

        x = rand() % 10;
        y = rand() % 10;
        while(x + value - 1 >= 10) x = rand() % 10;
       
        counter = 0;
        for(xj = x; xj < x + value; xj++) {
            while(fscanf(fp, "%d %d %d", &yi, &xi, &value_i) != EOF) {
                    if(yi == y && xi == xj) counter++;
            }
            rewind(fp);
        }
        if(counter != 0) {
            placement_ships(value);
            fclose(fp);
            return;
        }
        else {
            for(i = 0; i < value; i++) {
                fprintf(fp, "%d %d %d\n", y, x, value);
                x++;
            }
        }
    }

    fclose(fp);
}

void grid() {

    FILE *fp;
    int x;
    int y;
    int flag;
    int i;
    int k;
    int st;
    char a;
    char b;
    
    fp = fopen("battleship_log.txt", "r");
    if(fp == NULL) {
        printf("The file did not open");
        exit(1);
    }

    printf(" ");
    for(i = 0; i < 10; i++) {
        printf(" %d", i);
    }
    printf("\n");
    for(i = 0; i < 10; i++) {
        printf("%d ", i);
        for(k = 0; k < 10; k++) {
            flag = 0;
            while(!(feof(fp))) {
                while((st = fscanf(fp, "%d %d", &y, &x)) != 2 && st != EOF) fscanf(fp, "%c", &a);

                if(st == EOF) break;
                
                b = fgetc(fp);
                while(b != 'H' && b != 'M') b = fgetc(fp);
                
                if(i == y && k == x) {
                    if(b == 'H') {
                        printf("X "); 
                        flag = 1;
                    }
                     
                    else if(b == 'M') {
                        printf("O ");
                        flag = 1;
                    } 
                    break;
                }
            }
            rewind(fp);
            if(flag != 1) printf("- ");
           
        }
        printf("\n");
    }
    fclose(fp);
}

void update_counters(int *counter, int *cnt_2, int *cnt_3, int *cnt_4, int *cnt) {

    FILE *fp;
    FILE *file;
    int xi;
    int yi;
    int size;
    char a;
    int st;
    int x;
    int y;
    int flag;

    *counter = 0, *cnt_2 = 0, *cnt_3 = 0, *cnt_4 = 0, *cnt = 0;

    
    fp = fopen("ships.txt", "r");
    file = fopen("battleship_log.txt", "r");
    if(fp == NULL) {
        printf("The file did not open.");
        fclose(file);
        exit(1);
    }
    if(file == NULL) {
        printf("The file did not open.");
        fclose(fp);
        exit(1);
    }

    while(!(feof(file))) {
        while((st = fscanf(file, "%d %d", &y, &x)) != 2 && st != EOF) fscanf(file, "%c", &a);
        if(st == EOF) break;
        *cnt += 1;
        
        flag = 0;
        while(fscanf(fp, "%d %d %d", &yi, &xi, &size) != EOF) {
            if(yi == y && xi == x)  {
                switch(size) {
                    case 2: *cnt_2 += 1; 
                            *counter += 1; break;
                    case 3: *cnt_3 += 1; 
                            *counter  += 1; break;
                    case 4: *cnt_4 += 1;
                            *counter += 1; break;
                }
                break;
            }
           
        }
        rewind(fp);
        
        
    }
    rewind(file);
    
    if(*cnt_3 > 3) *cnt_3 = *cnt_3 - 3;

    fclose(fp);
    fclose(file);
    
    }


