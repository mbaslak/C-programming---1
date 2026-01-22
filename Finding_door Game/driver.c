#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int main() {

    int width; /*The width of game board*/
    int heigth; /*The higth of game board*/
    int playerX; /*The x coordinate of player*/
    int playerY; /*The y coordinate of player*/
    int doorX; /*The x coordinate of door*/
    int doorY; /*The y coordinate of door*/
    char option; /*In order to move on game board, the taken input*/

    FILE *fp; 
     
    
    fp = fopen("game_state.txt", "a"); /*For a new file creating if the file does not exist.*/
    fclose(fp);

    fp = fopen("game_state.txt", "r+"); 

    if(fp == NULL) {
        printf("The file did not open.");
        return 1;
    }

    fscanf(fp, "%d %d %d %d %d %d", &width, &heigth, &playerX, &playerY, &doorX, &doorY); /*The first data is being taken from the file.*/

    srand(time(NULL)); /*In order to be indicated different coordinates on each execution*/

    if(width == 0) { /*When the game finishes, the first number in the file is entered as zero;
                     therefore, restarting of the game is provided*/

        printf("Generating a new board...\n");
        printf("Enter the width and heigth of board:\n");

        scanf("%d %d", &width, &heigth);

        if((width <= 0) || (heigth <= 0)) {
            printf("Please, enter positive integer number.");
            return 0;
        }

        playerX = rand() % width + 1;
        playerY = rand() % heigth + 1;
        doorX = rand() % width + 1;
        doorY = rand() % heigth + 1;

        printf("Width: %d, Heigth: %d, Player: (%d, %d), Door: (%d, %d)\n", width, heigth, playerX, playerY, doorX, doorY);
        rewind(fp); /*The file cursor is moved to the begining of the file every time, 
                    so the final information is always taken from the begining of the file. */
        fprintf(fp,  "%d %d %d %d %d %d\n", width, heigth, playerX, playerY, doorX, doorY);

        if((playerX == doorX) && (playerY == doorY)) {
            printf("Congratulations! You escaped!\n"); 
            printf("Generating a new board...\n");

            rewind(fp);

            fprintf(fp, "%d", 0);
           
        }
    }

    else {

        printf("Enter move (WASD) :");
        scanf("%c", &option);

        switch(option) {

            case 'W':   playerY = playerY + 1;

                        if(playerY > heigth) {
                            printf("You hit a wall!");
                            return 0;
                        }

                        printf("Player moves up to (%d, %d)\n", playerX, playerY);
                        rewind(fp);
                        fprintf(fp,  "%d %d %d %d %d %d\n", width, heigth, playerX, playerY, doorX, doorY); break;
            
            case 'A':   playerX = playerX - 1;

                        if(playerX < 1) {
                            printf("You hit a wall!");
                            return 0;
                        }

                        printf("Player moves left to (%d, %d)\n", playerX, playerY);
                        rewind(fp);
                        fprintf(fp,  "%d %d %d %d %d %d\n", width, heigth, playerX, playerY, doorX, doorY); break;
        
            case 'S':   playerY = playerY - 1;

                        if(playerY < 1) {
                            printf("You hit a wall!");
                            return 0;
                        }

                        printf("Player moves down to (%d, %d)\n", playerX, playerY);
                        rewind(fp);
                        fprintf(fp,  "%d %d %d %d %d %d\n", width, heigth, playerX, playerY, doorX, doorY); break;
            
            case 'D':   playerX = playerX + 1;

                        if(playerX > width) {
                            printf("You hit a wall!");
                            return 0;
                        }

                        printf("Player moves right to (%d, %d)\n", playerX, playerY);
                        rewind(fp);
                        fprintf(fp,  "%d %d %d %d %d %d\n", width, heigth, playerX, playerY, doorX, doorY); break;
            
            default :   printf("Please, enter valid option (WASD)!");
                        return 0;
        }


        if((playerX == doorX) && (playerY == doorY)) {
            printf("Congratulations! You escaped!\n");
            printf("Generating a new board...\n");
           
            rewind(fp);

            fprintf(fp, "%d", 0);
        }
        else {
            printf("Game continues...\n");
        }
       
    }

    fclose(fp);
    return 0;
}