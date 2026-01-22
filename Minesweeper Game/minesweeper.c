#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUMC 20
#define NUMR 20
#define NUM 150
#define FILE_NOT_OPENED 1001

int board_create(char board[][NUMC], int N);
int player(char board_game[][NUMC], char board[][NUMC], int N, int number);
void grid(char board_game[][NUMC], int N);
void pop(int *top, int *cnt);
void comparison(char board[][NUMC], char board_game[][NUMC], int N, int x, int y, int *cnt, int flag);
void push(int rows[], int columns[], int *top, int x, int y);
int checking(char board_game[][NUMC], int N, int x, int y, int number);
void erasing(char board_game[][NUMC], int rows[], int columns[], int *top, int N, int x, int y, int *cnt); 
int control_stack(int rows[], int columns[], int *top, int x, int y);

int main() {
    char option;
    char board[NUMR][NUMC];
    int N;
    char board_game[NUMR][NUMC];
    int flag = 1, flag_1 = 1;
    int number;

    srand(time(NULL));
    while(flag) {
        printf("Welcome to Minesweeper Game!!\n");
       
        N = rand() % 10 + 2;
        number = board_create(board, N);
        player(board_game, board, N, number);
        while(getchar() != '\n');

        flag_1 = 1;
        while(flag_1) {
            printf("Enter 'E' to new game, or enter 'X' to quit\n");
            scanf("%c", &option);

            switch(option) {
                case 'X': flag = 0; flag_1 = 0; break;
                case 'E': flag_1 = 0; break;
                default: printf("Please, enter proper input.\n");
                         while(getchar() != '\n');
                
            }
        }
    }

    return 0;
}

int board_create(char board[][NUMC], int N) {

    int i, j, x;
    int r;
    int counter = 0;
    FILE *fp;

    fp = fopen("map.txt", "wt");

    if(fp != NULL) {
        
        
        for(i = 0; i < N; i++) {

            for(j = 0; j < N; j++) {

                x = rand() % 3 + 1;
                if(x == 2) board[i][j] = '*';
                    
                
                else if(x == 1 || x == 3) {
                    board[i][j] = '.';
                    counter++;
                }

                fprintf(fp, "%c ", board[i][j]);
            }

            fprintf(fp, "\n");
        }
        fclose(fp);
        r = counter;
    }
    else {
        printf("The file did not open.\n");
        r = FILE_NOT_OPENED;
    }

    return r;

}

int player(char board_game[][NUMC], char board[][NUMC], int N, int number) {

    int x;
    int y;
    char option[10];
    int rows[NUM];
    int columns[NUM];
    int top, flag, st, r, i, j, cnt, flg;
    FILE *fp;

    for(i = 0; i < N; i++) {
        for(j = 0; j < N; j++) {
           board_game[i][j] = '#';
        }
    }
    grid(board_game, N);
    

    top = 0;
    cnt = 0;
    flag = 1;
    rows[0] = 0;
    columns[0] = 0;
    flg = 0;
    while(flag) {

        printf("Enter move (row col) or 'undo': ");

        

        if((st = scanf("%d %d", &x, &y)) != 2) {

            scanf("%s", option);
            while(getchar() != '\n');

            if(strcmp(option, "undo") == 0) {
                pop(&top, &cnt);
                if(board_game[rows[top]][columns[top]] == '0') {
                    board_game[rows[top]][columns[top]] = '#';
                    erasing(board_game, rows, columns, &top, N, rows[top], columns[top], &cnt);
                } 
                else {
                    board_game[rows[top]][columns[top]] = '#';
                }
                
                grid(board_game, N);
            }
            else if(strcmp(option, "quit") == 0) flag = 0;

            else printf("Please, enter valid option.\n");

        }
        else if(st == 2) {
            if(checking(board_game, N, x, y, 1)) {
                comparison(board, board_game, N, x, y, &cnt, flg);
                push(rows, columns, &top, x, y);
                grid(board_game, N);

                if(board_game[x][y] == 'X') {
                    printf("BOOM! You hit a mine. Game Over. \n");
                    flag = 0;
                }
                else if(cnt == number) {
                    printf("Congratulations! You won the game. Any mines were not hit.\n");
                    flag = 0;
                }
            }
            else printf("Please, enter valid coordinates.\n");
            
        }
        
    }

    fp = fopen("moves.txt", "wt");

    if(fp != NULL) {
        fprintf(fp, "--- Game Moves ---\n");

        r = 0;
        for(i = 0; i < top; i++) {
            fprintf(fp, "Move %d: (Row %d, Col %d)\n", (i + 1), rows[i], columns[i]);
        }

        fprintf(fp, "Total Moves: %d\n", top );

        fclose(fp);
    }
    else {
        printf("The file did not open\n");
        r = FILE_NOT_OPENED;
    }

    return r;
}

void pop(int *top, int *cnt) {

    if(*top - 1 >= 0) {
        *top -= 1;
        *cnt -= 1;
        printf("Last move undone.\n");
    }
    else printf("Undo cannot be done !\n");
}

void comparison(char board[][NUMC], char board_game[][NUMC], int N, int x, int y, int *cnt, int flag) {

    char counter = '0';

    if(board[x][y] == '*') counter = 'X';

    else {
        if((y + 1) < N && board[x][y + 1] == '*') counter++;
        if((x + 1) < N && board[x + 1][y] == '*') counter++;
        if((y - 1) >= 0 && board[x][y - 1] == '*') counter++;
        if((x - 1) >= 0 && board[x - 1][y] == '*') counter++;
        if((x - 1) >= 0 && (y + 1) < N && board[x - 1][y + 1] == '*') counter++;
        if((x + 1) < N && (y + 1) < N && board[x + 1][y + 1] == '*') counter++;
        if((x + 1) < N && (y - 1) >= 0 && board[x + 1][y - 1] == '*') counter++;
        if((x - 1) >= 0 && (y - 1) >= 0 && board[x - 1][y - 1] == '*') counter++;
    }

    board_game[x][y] = counter;
    *cnt += 1;

    if(counter == '0') {
        
        if(checking(board_game, N, x, y + 1, 1)) comparison(board, board_game, N, x, y + 1, cnt, flag);
        if(checking(board_game, N, x + 1, y, 1)) comparison(board, board_game, N, x + 1, y, cnt, flag);
        if(checking(board_game, N, x, y - 1, 1)) comparison(board, board_game, N, x, y - 1, cnt, flag);
        if(checking(board_game, N, x - 1, y, 1)) comparison(board, board_game, N, x - 1, y, cnt, flag);
        if(checking(board_game, N, x - 1, y + 1, 1)) comparison(board, board_game, N, x - 1, y + 1, cnt, flag);
        if(checking(board_game, N, x + 1, y + 1, 1)) comparison(board, board_game, N, x + 1, y + 1, cnt, flag);
        if(checking(board_game, N, x + 1, y - 1, 1)) comparison(board, board_game, N, x + 1, y - 1, cnt, flag);
        if(checking(board_game, N, x - 1, y - 1, 1)) comparison(board, board_game, N, x - 1, y - 1, cnt, flag);
    }

   

}

void grid(char board_game[][NUMC], int N) {

    int i;
    int j;

    
    printf("  ");
    for(i = 0; i < N; i++) {

        printf("%d ", i);
    }
    printf("\n");
    for(i = 0; i < N; i++) {
        printf("%d ", i);

        for(j = 0; j < N; j++) {
            printf("%c ", board_game[i][j]);
        }
        printf("\n");
    }
}

void push(int rows[], int columns[], int *top, int x, int y) {

    if(*top < NUM) {
        
        rows[*top] = x;
        columns[*top] = y;

        *top += 1;
    }
    else printf("New coordinate cannot be inserted\n");
}

int checking(char board_game[][NUMC], int N, int x, int y, int number) {

    int i;
    int j;
    int r = 1;

    if(!(x < N && x >= 0 && y < N && y >= 0)) r = 0;

    else { 

        if(number == 1) {
            if(board_game[x][y] != '#') r = 0;
        }
        else if(number == 0) {
            if(board_game[x][y] == '#') r = 0;
        }

    }
   

    return r;
    
}

void erasing(char board_game[][NUMC], int rows[], int columns[], int *top, int N, int x, int y, int *cnt) {

    if(!control_stack(rows, columns, top, x, y + 1) && checking(board_game, N, x, y + 1, 0)) {
        if(board_game[x][y + 1] == '0') {
            board_game[x][y + 1] = '#';
            *cnt -= 1;
            erasing(board_game, rows, columns, top, N, x, y + 1, cnt);
        } 
        else {
            board_game[x][y + 1] = '#';
            *cnt -= 1;
        }
    } 
    if(!control_stack(rows, columns, top, x, y - 1) && checking(board_game, N, x, y - 1, 0))  {
        if(board_game[x][y - 1] == '0') {
            board_game[x][y - 1] = '#';
            *cnt -= 1;
            erasing(board_game, rows, columns, top, N, x, y - 1, cnt);
        } 
        else {
            board_game[x][y - 1] = '#';
            *cnt -= 1;
        }
    } 
    if(!control_stack(rows, columns, top, x - 1, y) && checking(board_game, N, x - 1, y, 0))  {
        if(board_game[x - 1][y] == '0') {
            board_game[x - 1][y] = '#';
            *cnt -= 1;
            erasing(board_game, rows, columns, top, N, x - 1, y, cnt);
        } 
        else {
            board_game[x - 1][y] = '#';
            *cnt -= 1;
        }
    } 
    if(!control_stack(rows, columns, top, x + 1, y) && checking(board_game, N, x + 1, y, 0))  {
        if(board_game[x + 1][y] == '0') {
            board_game[x + 1][y] = '#';
            *cnt -= 1;
            erasing(board_game, rows, columns, top, N, x + 1, y, cnt);
        } 
        else {
            board_game[x + 1][y] = '#';
            *cnt -= 1;
        }
    } 

    if(!control_stack(rows, columns, top, x + 1, y + 1) && checking(board_game, N, x + 1, y + 1, 0))  {
        if(board_game[x + 1][y + 1] == '0') {
            board_game[x + 1][y + 1] = '#';
            *cnt -= 1;
            erasing(board_game, rows, columns, top, N, x + 1, y + 1, cnt);
        } 
        else {
            board_game[x + 1][y + 1] = '#';
            *cnt -= 1;
        }
    } 
    if(!control_stack(rows, columns, top, x + 1, y - 1) && checking(board_game, N, x + 1, y - 1, 0))  {
        if(board_game[x + 1][y - 1] == '0') {
            board_game[x + 1][y - 1] = '#';
            *cnt -= 1;
            erasing(board_game, rows, columns, top, N, x + 1, y - 1, cnt);
        } 
        else {
            board_game[x + 1][y - 1] = '#';
            *cnt -= 1;
        }
    } 
    if(!control_stack(rows, columns, top, x - 1, y + 1) && checking(board_game, N, x - 1, y + 1, 0)) {
        if(board_game[x - 1][y + 1] == '0') {
            board_game[x - 1][y + 1] = '#';
            *cnt -= 1;
            erasing(board_game, rows, columns, top, N, x - 1, y + 1, cnt);
        } 
        else {
            board_game[x - 1][y + 1] = '#';
            *cnt -= 1;
        }
    } 
    if(!control_stack(rows, columns, top, x - 1, y - 1) && checking(board_game, N, x - 1, y - 1, 0)) {
        if(board_game[x - 1][y - 1] == '0') {
            board_game[x - 1][y - 1] = '#';
            *cnt -= 1;
            erasing(board_game, rows, columns, top, N, x - 1, y - 1, cnt);
        } 
        else {
            board_game[x - 1][y - 1] = '#';
            *cnt -= 1;
        }
    } 

}

int control_stack(int rows[], int columns[], int *top, int x, int y) {
    
    int r = 0;
    int i;

    for(i = 0; i < *top && !r; i++) {
        if(rows[i] == x && columns[i] == y) r = 1;
    }

    return r;
    
} 

