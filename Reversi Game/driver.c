#include <stdio.h>
#include <stdlib.h>

typedef enum {
    UP, DOWN, RIGHT, LEFT, UP_RIGHT, UP_LEFT, DOWN_RIGHT, DOWN_LEFT
}direction;

typedef struct{
    int x;
    int y;
    char item;
}coordinate;

/*This data structure is used to do attack, especially for computer.*/
typedef struct{
    coordinate point;
    direction arrow;
    int number_of_piece;
}arg;

int computer(char **board, int length, int *counter, int *cnt, int *other);
int  user(char **board, int length, int *counter, int *cnt, int *other);
void processing(int player_1(char **board, int length, int *counter, int *cnt, int *other), int player_2(char **board, int length, int *counter, int *cnt, int *other), char **board, int length, int *counter, int *cnt_player_1, int *cnt_player_2);
void initialize_board(char **board, int length);
void create_board(char **board, int length);
void print_values(int number);
coordinate find_most_suitable_attack(arg *items, int index, char **board, int length);
int seek_catch(arg *item, char **board, int length);
void ordering_array(arg *items, int index);
int find_possible_attack(arg *items, char **board, int length);
void converting_to_other(arg *item, char **board, int length, int id);
void attack(coordinate *point, char **board, int length, int id, int *cnt_player, int *other);
int check_bound(int x, int y, int length);
int check_player(char **board, int x, int y, int length);
int check_logic_2(char **board, int length, int x, int y);
int conversion(char y);
int check_logic_1(char **board, int length, int id);
int move_right(char **board, int length, int id, int x, int y);
int move_left(char **board, int length, int id, int x, int y);
int move_down(char **board, int length, int id, int x, int y);
int move_up(char **board, int length, int id, int x, int y);
int move_up_right(char **board, int length, int id, int x, int y);
int move_up_left(char **board, int length, int id, int x, int y);
int move_down_right(char **board, int length, int id, int x, int y);
int move_down_left(char **board, int length, int id, int x, int y);

int main() {

    char **board;
    int length;
    int flag;
    int counter = 4;
    int cnt_computer = 2;
    int cnt_user = 2;
    int i;

    printf("Welcome to the reversi game.\n\n");

    flag = 1;
    while(flag) {
        printf("Please, enter length of the side of the board. It should be even number (4x4, 6x6, 8x8, 10x10 ... 20x20).\n");
        
        if( scanf("%d", &length) && length % 2 == 0 && length <= 20 && length >= 4) flag = 0;
        else printf("Please, enter proper size.\n");
        while(getchar() != '\n');
    }

    board = (char**)calloc(length + 1, sizeof(char*));

    for(i = 0; i < length; i++) {
        board[i] = (char*)calloc(length + 1, sizeof(char));
    }
    
    initialize_board(board, length);
    create_board(board, length);
    processing(user, computer, board, length, &counter, &cnt_user, &cnt_computer);

    printf("User: %d    Computer: %d\n***********************\n", cnt_user, cnt_computer);
    if(cnt_computer > cnt_user) printf("Winner : Computer...\n");
    else if(cnt_computer == cnt_user) printf("Computer and user drew\n");
    else printf("Winner : User\n");

    for(i = 0; i < length + 1; i++) free(board[i]);
    free(board);
    
    return 0;
}
/*It creates first table.*/
void initialize_board(char **board, int length) {

    int i;
    int j;

    for(i = 0; i < length; i++) {
        for(j = 0; j < length; j++) {
            board[i][j] = '.';
        }
    }
    board[length / 2 - 1][length / 2 - 1] = 'X';
    board[length / 2 - 1][length / 2] = 'O';
    board[length / 2][length / 2 - 1] = 'O';
    board[length / 2][length / 2] = 'X';

}
/*It is recursive function. The gamers play respectively.*/
void processing(int player_1(char **board, int length, int *counter, int *cnt, int *other), int player_2(char **board, int length, int *counter, int *cnt, int *other), char **board, int length, int *counter, int *cnt_player_1, int *cnt_player_2) {

    int control = -1;

    if(*counter == (length * length)) control = 0;

    if(control != 0) {
        control = player_1(board, length, counter, cnt_player_1, cnt_player_2);
        if(control != 0) processing(player_2, player_1, board, length, counter, cnt_player_2, cnt_player_1);
    }
    
}
/*In this function, control, search and attack are done for computer by several functions.*/
int computer(char **board, int length, int *counter, int *cnt, int *other) {

    int control = -1;
    int id = 0;
    arg *items;
    coordinate cr;
    int index;
   

    control =  check_logic_1(board, length, id);

    if(control != 0) {

        items = (arg*)calloc(length * length, sizeof(arg));
        *counter += 1;
        index = find_possible_attack(items, board, length);
        cr = find_most_suitable_attack(items, index, board, length);
        attack(&cr, board, length, id, cnt, other);
        printf("Computer's turn:\n");
        create_board(board, length);
        printf("Computer: %d", cr.x + 1);
        print_values(cr.y + 1);
        printf("\n");
        free(items);
    }

    
    return control;

}
/*After each attack, the game board is displayed.*/
void create_board(char **board, int length) {

    int i;
    int j;

    printf("  ");
    for(i = 0; i < length; i++) {
        print_values(i + 1);
        printf(" ");
    }
    printf("\n");
    for(i = 0; i < length; i++) {
        printf("%2d", i + 1);
        for(j = 0; j < length; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}
/*The function is used so that the letter is typed corresponding to number while creating game board.*/
void print_values(int number) {

    switch(number) {
        case 1: printf("a"); break;
        case 2: printf("b"); break;
        case 3: printf("c"); break;
        case 4: printf("d"); break;
        case 5: printf("e"); break;
        case 6: printf("f"); break;
        case 7: printf("g"); break;
        case 8: printf("h"); break;
        case 9: printf("i"); break;
        case 10: printf("j"); break;
        case 11: printf("k"); break;
        case 12: printf("l"); break;
        case 13: printf("m"); break;
        case 14: printf("n"); break;
        case 15: printf("o"); break;
        case 16: printf("p"); break;
        case 17: printf("q"); break;
        case 18: printf("r"); break;
        case 19: printf("s"); break;
        case 20: printf("t"); break;
        
    }
}
/*It seeks the most suitable attack for computer.*/
coordinate find_most_suitable_attack(arg *items, int index, char **board, int length) {

    int i;
    int flag;
    coordinate r;

    ordering_array(items, index);

    flag = 0;
    for(i = 0; i < index && !flag; i++) {
        if(seek_catch((items + i), board, length)) flag = 1;
    }
    r = items[i - 1].point;
   
    return r;

}
/*It indicates catches for computer.....  _ _ O O O O O X O....  The second cell is catch.*/
/*_ X X X X X X O ....   O O O O O O O O*/
int seek_catch(arg *item, char **board, int length) {  /*For computer*/

    int r;
    int st_11 = 0, st_12 = 0, st_21 = 0, st_22 = 0;
    int x, y;
    int number;

    x = item->point.x;
    y = item->point.y;
    number = item->number_of_piece;

    switch(item->arrow) {
        case RIGHT:
            if(y - 1 >= 0) {
                if(board[x][y - 1] == '.') st_11 = 1;
                if(board[x][y - 1] == 'O') st_21 = 1;
            }
            if(y + number + 2 < length) {
                if(board[x][y + number + 2] == '.') st_22 = 1;
                if(board[x][y + number + 2] == 'O') st_12 = 1;
            }break;
        case LEFT:
            if(y + 1 < length) {
                if(board[x][y + 1] == '.') st_11 = 1;
                if(board[x][y + 1] == 'O') st_21 = 1;
            }
            if(y - number - 2 >= 0) {
                if(board[x][y - number - 2] == '.') st_22 = 1;
                if(board[x][y - number - 2] == 'O') st_12 = 1;
            }break;
        case UP:
            if(x + 1 < length) {
                if(board[x + 1][y] == '.') st_11 = 1;
                if(board[x + 1][y] == 'O') st_21 = 1;
            }
            if(x - number - 2 >= 0) {
                if(board[x - number - 2 ][y] == '.') st_22 = 1;
                if(board[x - number - 2 ][y] == 'O') st_12 = 1;
            }break;
        case DOWN:
            if(x - 1 >= 0) {
                if(board[x - 1][y] == '.') st_11 = 1;
                if(board[x - 1][y] == 'O') st_21 = 1;
            }
            if(x + number + 2 < length) {
                if(board[x + number + 2 ][y] == '.') st_22 = 1;
                if(board[x + number + 2 ][y] == 'O') st_12 = 1;
            }break;
        case UP_RIGHT:
            if((x + 1 < length) && (y - 1 >= 0)) {
                if(board[x + 1][y - 1] == '.') st_11 = 1;
                if(board[x + 1][y - 1] == 'O') st_21 = 1;
            }
            if((x - number - 2 >= 0) && (y + number + 2 < length)) {
                if(board[x - number - 2][y + number + 2] == '.') st_22 = 1;
                if(board[x - number - 2][y + number + 2] == 'O') st_12 = 1;
            }break;
        case UP_LEFT:
            if((x + 1 < length) && (y + 1 < length)) {
                if(board[x + 1][y + 1] == '.') st_11 = 1;
                if(board[x + 1][y + 1] == 'O') st_21 = 1;
            }
            if((x - number - 2 >= 0) && (y - number - 2 >= 0)) {
                if(board[x - number - 2][y - number - 2] == '.') st_22 = 1;
                if(board[x - number - 2][y - number - 2] == 'O') st_12 = 1;
            }break;
        case DOWN_LEFT:
            if((x - 1 >= 0) && (y + 1 < length)) {
                if(board[x - 1][y + 1] == '.') st_11 = 1;
                if(board[x - 1][y + 1] == 'O') st_21 = 1;
            }
            if((x + number + 2 < length) && (y - number - 2 >= 0)) {
                if(board[x + number + 2][y - number - 2] == '.') st_22 = 1;
                if(board[x + number + 2][y - number - 2] == 'O') st_12 = 1;
            }break;
        case DOWN_RIGHT:
            if((x - 1 >= 0) && (y - 1 >= 0)) {
                if(board[x - 1][y - 1] == '.') st_11 = 1;
                if(board[x - 1][y - 1] == 'O') st_21 = 1;
            }
            if(((x + number + 2) < length ) && ((y + number + 2) < length)) {
                if(board[x + number + 2][y + number + 2] == '.') st_22 = 1;
                if(board[x + number + 2][y + number + 2] == 'O') st_12 = 1;
            }break;
    }

    if(((st_11 == 1) && (st_12 == 1)) || ((st_21 == 1) && (st_22 == 1))) r = 0;
    else r = 1;

    return r;
}
/*It sorts probable attacks according to number of pieces for computer.*/
void ordering_array(arg *items, int index) {

    int i;
    int j;
    arg temp;
    
    for(i = 0; i < index; i++) {

        for(j = i; j < index - 1; j++) {
            if(items[i].number_of_piece < items[j + 1].number_of_piece) {
                temp = items[i];
                items[i] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
} 
/*It seeks probable attacks.*/
int find_possible_attack(arg *items, char **board, int length) {

    int i;
    int j;
    int index = 0;
    int r = 0;
    
    for(i = 0; i < length; i++) {
        for(j = 0; j < length; j++) {
            if(board[i][j] == '.') {
               
                    if(j + 1 < length && board[i][j + 1] == 'O') {
                        r =  move_right(board, length, 0, i, j);
                        if(r != 0) {
                            items[index].arrow = RIGHT;
                            items[index].number_of_piece = r;
                            items[index].point.x = i;
                            items[index].point.y = j;
                            items[index].point.item = '.';
                            index++;
                        }
                    }
                    if(j - 1 >= 0 && board[i][j - 1] == 'O') {
                        r =  move_left(board, length, 0, i, j);
                        if(r != 0) {
                            items[index].arrow = LEFT;
                            items[index].number_of_piece = r;
                            items[index].point.x = i;
                            items[index].point.y = j;
                            items[index].point.item = '.';
                            index++;
                        }
                    }
                    if(i - 1 >= 0 && board[i - 1][j] == 'O') {
                        r =  move_up(board, length, 0, i, j);
                        if(r != 0) {
                            items[index].arrow = UP;
                            items[index].number_of_piece = r;
                            items[index].point.x = i;
                            items[index].point.y = j;
                            items[index].point.item = '.';
                            index++;
                        }
                    }
                    if(i + 1 < length && board[i + 1][j] == 'O') {
                        r =  move_down(board, length, 0, i, j);
                        if(r != 0) {
                            items[index].arrow = DOWN;
                            items[index].number_of_piece = r;
                            items[index].point.x = i;
                            items[index].point.y = j;
                            items[index].point.item = '.';
                            index++;
                        }
                    }
                    if(i - 1 >= 0 && j + 1 < length && board[i - 1][j + 1] == 'O') {
                        r =  move_up_right(board, length, 0, i, j);
                        if(r != 0) {
                            items[index].arrow = UP_RIGHT;
                            items[index].number_of_piece = r;
                            items[index].point.x = i;
                            items[index].point.y = j;
                            items[index].point.item = '.';
                            index++;
                        }
                    } 
                    if(i - 1 >= 0 && j - 1 >= 0 && board[i - 1][j - 1] == 'O') {
                        r =  move_up_left(board, length, 0, i, j);
                        if(r != 0) {
                            items[index].arrow = UP_LEFT;
                            items[index].number_of_piece = r;
                            items[index].point.x = i;
                            items[index].point.y = j;
                            items[index].point.item = '.';
                            index++;
                        }
                    }
                    if(i + 1 < length && j + 1 < length && board[i + 1][j + 1] == 'O') {
                        r =  move_down_right(board, length, 0, i, j);
                        if(r != 0) {
                            items[index].arrow = DOWN_RIGHT;
                            items[index].number_of_piece = r;
                            items[index].point.x = i;
                            items[index].point.y = j;
                            items[index].point.item = '.';
                            index++;
                        }
                    } 
                    if(i + 1 < length && j - 1 >= 0 && board[i + 1][j - 1] == 'O') {
                        r =  move_down_left(board, length, 0, i, j);
                        if(r != 0) {
                            items[index].arrow = DOWN_LEFT;
                            items[index].number_of_piece = r;
                            items[index].point.x = i;
                            items[index].point.y = j;
                            items[index].point.item = '.';
                            index++;
                        }
                    } 
        
                
            }
        }
    }

    return index;
}
/*For user, it takes move and applies simillar to computer function.*/
int user(char **board, int length, int *counter, int *cnt, int *other) {

    int control;
    int id = 1; /*1 : user, 0: computer*/
    int x, y;
    char cy;
    int flag;
    coordinate point;

    control =  check_logic_1(board, length, id);

    if(control != 0) {
            flag = 0;
            while(!flag) {
                printf("User's turn (3a, 4b...):\n");
                if(scanf("%d%c", &x, &cy) == 2) flag = 1;
                else printf("Please, enter only in given format.\n");
                while(getchar() != '\n');
            }
           
        x--;
        y = conversion(cy);

        if(check_bound(x, y, length) && check_player(board, x, y, length) && check_logic_2(board, length, x, y)) {

            *counter += 1;
            point.x = x;
            point.y = y;
            point.item = '.';
            attack(&point, board, length, id, cnt, other);
            create_board(board, length);

        }
        else   {
            printf("You selected wrong cell. Please, enter again.\n");
            user(board, length, counter, cnt, other);
        }
    }

    return control;
    
}
/*It applies the attack*/
void converting_to_other(arg *item, char **board, int length, int id) {

    int i;
    int j;
    int k;

    if(id == 0) board[item->point.x][item->point.y] = 'X';
    else if(id == 1) board[item->point.x][item->point.y] = 'O';

    switch(item->arrow) {

        case LEFT:        
            j = item->point.y - 1; 
            for(i = 0; i < item->number_of_piece && j >= 0; i++) {
                if(id == 0)  board[item->point.x][j] = 'X';
                else if(id == 1)  board[item->point.x][j] = 'O';
                j--;
            } break;
        case RIGHT:
            j = item->point.y + 1; 
            for(i = 0; i < item->number_of_piece && j < length; i++) {
                if(id == 0)  board[item->point.x][j] = 'X';
                else if(id == 1)  board[item->point.x][j] = 'O';
                j++;
            } break;
        case DOWN:
            j = item->point.x + 1; 
            for(i = 0; i < item->number_of_piece && j < length; i++) {
                if(id == 0)  board[j][item->point.y] = 'X';
                else if(id == 1)  board[j][item->point.y] = 'O';
                j++;
            } break;
        case UP:
            j = item->point.x - 1; 
            for(i = 0; i < item->number_of_piece && j >= 0; i++) {
                if(id == 0)  board[j][item->point.y] = 'X';
                else if(id == 1)  board[j][item->point.y] = 'O';
                j--;
            } break;
        case UP_RIGHT:
            j = item->point.y + 1;
            k = item->point.x - 1;
            for(i = 0; i < item->number_of_piece && j < length && k >= 0; i++) {
                if(id == 0)  board[k][j] = 'X';
                else if(id == 1)  board[k][j] = 'O';
                j++;
                k--;
            } break;
        case UP_LEFT:
            j = item->point.y - 1;
            k = item->point.x - 1;
            for(i = 0; i < item->number_of_piece && j >= 0 && k >= 0; i++) {
                if(id == 0)  board[k][j] = 'X';
                else if(id == 1)  board[k][j] = 'O';
                j--;
                k--;
            } break;
        case DOWN_RIGHT:
            j = item->point.y + 1;
            k = item->point.x + 1;
            for(i = 0; i < item->number_of_piece && j < length && k < length; i++) {
                if(id == 0)  board[k][j] = 'X';
                else if(id == 1)  board[k][j] = 'O';
                j++;
                k++;
            } break;
        case DOWN_LEFT:
            j = item->point.y - 1;
            k = item->point.x + 1;
            for(i = 0; i < item->number_of_piece && j >= 0 && k < length; i++) {
                if(id == 0)  board[k][j] = 'X';
                else if(id == 1)  board[k][j] = 'O';
                j--;
                k++;
            } break;
    }
}
/*It prepares attacks for converting function.*/
void attack(coordinate *point, char **board, int length, int id, int *cnt_player, int *other) {

    arg item;
    int cnt;
    *cnt_player += 1;
    cnt = move_right(board, length, id, point->x, point->y);          
    if(cnt != 0) {        
        (*cnt_player) = (*cnt_player) + cnt;
        (*other) = (*other) - cnt;                                             
        item.arrow = RIGHT;                                             
        item.number_of_piece = cnt;
        item.point = *point;
        converting_to_other(&item, board, length, id);
    }
    cnt = move_left(board, length, id, point->x, point->y);           
    if(cnt != 0) {
        (*cnt_player) = (*cnt_player) +  cnt; 
        (*other) = (*other) - cnt;                                                       
        item.arrow = LEFT;                                             
        item.number_of_piece = cnt;
        item.point = *point;
        converting_to_other(&item, board, length, id);
    }
    cnt = move_up(board, length, id, point->x, point->y);            
    if(cnt != 0) {
        (*cnt_player) = (*cnt_player) + cnt;
        (*other) = (*other) - cnt;                                                       
        item.arrow = UP;                                            
        item.number_of_piece = cnt;
        item.point = *point;
        converting_to_other(&item, board, length, id);
    }
    cnt = move_down(board, length, id, point->x, point->y);            
    if(cnt != 0) {
        (*cnt_player) = (*cnt_player) + cnt;
        (*other) = (*other) - cnt;                                                        
        item.arrow = DOWN;                                             
        item.number_of_piece = cnt;
        item.point = *point;
        converting_to_other(&item, board, length, id);
    }
    cnt = move_up_right(board, length, id, point->x, point->y);           
    if(cnt != 0) {
        (*cnt_player) = (*cnt_player) + cnt;
        (*other) = (*other) - cnt;                                                       
        item.arrow = UP_RIGHT;                                             
        item.number_of_piece = cnt;
        item.point = *point;
        converting_to_other(&item, board, length, id);
    }
    cnt = move_up_left(board, length, id, point->x, point->y);            
    if(cnt != 0) {
        (*cnt_player) = (*cnt_player) + cnt;
        (*other) = (*other) - cnt;                                                      
        item.arrow = UP_LEFT;                                             
        item.number_of_piece = cnt;
        item.point = *point;
        converting_to_other(&item, board, length, id);
    }
    cnt = move_down_right(board, length, id, point->x, point->y);            
    if(cnt != 0) {
        (*cnt_player) = (*cnt_player) + cnt;
        (*other) = (*other) - cnt;                                                         
        item.arrow = DOWN_RIGHT;                                             
        item.number_of_piece = cnt;
        item.point = *point;
        converting_to_other(&item, board, length, id);
    }
    cnt = move_down_left(board, length, id, point->x, point->y);            
    if(cnt != 0) {
        (*cnt_player) = (*cnt_player) + cnt;
        (*other) = (*other) - cnt;                                                         
        item.arrow = DOWN_LEFT;                                             
        item.number_of_piece = cnt;
        item.point = *point;
        converting_to_other(&item, board, length, id);
    }
}
/*It checks the boundaries.*/
int check_bound(int x, int y, int length) {

    int r;

    if(x < 0 || x >= length || y < 0 || y >= length) r = 0;
    else r = 1;

    return r;
}
/*It controls whether the selected cell is rival cell or not.*/
int check_player(char **board, int x, int y, int length) {

    int r;
   
    if(board[x][y] != '.') r = 0;
    else r = 1;

    return r;

}
/*It checks whether the selected attack is regal or not.*/
int check_logic_2(char **board, int length, int x, int y) {

    int r = 0;

    if(y + 1 < length && board[x][y + 1] == 'X' && r == 0) r =  move_right(board, length, 1, x, y);
    if(y - 1 >= 0 && board[x][y - 1] == 'X' && r == 0) r =  move_left(board, length, 1, x, y);
    if(x - 1 >= 0 && board[x - 1][y] == 'X' && r == 0) r =  move_up(board, length, 1, x, y);
    if(x + 1 < length && board[x + 1][y] == 'X' && r == 0) r =  move_down(board, length, 1, x, y);
    if(x - 1 >= 0 && y + 1 < length && board[x - 1][y + 1] == 'X'&& r == 0) r =  move_up_right(board, length, 1, x, y);
    if(x - 1 >= 0 && y - 1 >= 0 && board[x - 1][y - 1] == 'X'&& r == 0) r =  move_up_left(board, length, 1, x, y);
    if(x + 1 < length && y + 1 < length && board[x + 1][y + 1] == 'X'&& r == 0) r =  move_down_right(board, length, 1, x, y);
    if(x + 1 < length && y - 1 >= 0 && board[x + 1][y - 1] == 'X'&& r == 0) r =  move_down_left(board, length, 1, x, y);
    
    return r;
}
/*It return a number according to typed letter.*/
int conversion(char y) {

    int r;

    switch(y) {
        case 'a': r = 0; break;
        case 'b': r = 1; break;
        case 'c': r = 2; break;
        case 'd': r = 3; break;
        case 'e': r = 4; break;
        case 'f': r = 5; break;
        case 'g': r = 6; break;
        case 'h': r = 7; break;
        case 'i': r = 8; break;
        case 'j': r = 9; break;
        case 'k': r = 10; break;
        case 'l': r = 11; break;
        case 'm': r = 12; break;
        case 'n': r = 13; break;
        case 'p': r = 14; break;
        case 'q': r = 15; break;
        case 'r': r = 16; break;
        case 's': r = 17; break;
        case 't': r = 18; break;
        
    }
    return r;
}
/*It indicates whether probablity of doing attack exists or not.*/
int check_logic_1(char **board, int length, int id) {

    int i;
    int j;
    int r = 0;
    int flag = 0;
    
    for(i = 0; i < length && !flag; i++) {
        for(j = 0; j < length && !flag; j++) {
            if(board[i][j] == '.') {
                if(id == 0) {
                    if(j + 1 < length && board[i][j + 1] == 'O' && r == 0) r =  move_right(board, length, id, i, j);
                    if(j - 1 >= 0 && board[i][j - 1] == 'O' && r == 0) r =  move_left(board, length, id, i, j);
                    if(i - 1 >= 0 && board[i - 1][j] == 'O' && r == 0) r =  move_up(board, length, id, i, j);
                    if(i + 1 < length && board[i + 1][j] == 'O' && r == 0) r =  move_down(board, length, id, i, j);
                    if(i - 1 >= 0 && j + 1 < length && board[i - 1][j + 1] == 'O' && r == 0) r =  move_up_right(board, length, id, i, j);
                    if(i - 1 >= 0 && j - 1 >= 0 && board[i - 1][j - 1] == 'O'&& r == 0) r =  move_up_left(board, length, id, i, j);
                    if(i + 1 < length && j + 1 < length && board[i + 1][j + 1] == 'O'&& r == 0) r =  move_down_right(board, length, id, i, j);
                    if(i + 1 < length && j - 1 >= 0 && board[i + 1][j - 1] == 'O'&& r == 0) r =  move_down_left(board, length, id, i, j);
                }
                else if(id == 1) {
                    if(j + 1 < length && board[i][j + 1] == 'X' && r == 0) r =  move_right(board, length, id, i, j);
                    if(j - 1 >= 0 && board[i][j - 1] == 'X' && r == 0) r =  move_left(board, length, id, i, j);
                    if(i - 1 >= 0 && board[i - 1][j] == 'X' && r == 0) r =  move_up(board, length, id, i, j);
                    if(i + 1 < length && board[i + 1][j] == 'X' && r == 0) r =  move_down(board, length, id, i, j);
                    if(i - 1 >= 0 && j + 1 < length && board[i - 1][j + 1] == 'X'&& r == 0) r =  move_up_right(board, length, id, i, j);
                    if(i - 1 >= 0 && j - 1 >= 0 && board[i - 1][j - 1] == 'X'&& r == 0) r =  move_up_left(board, length, id, i, j);
                    if(i + 1 < length && j + 1 < length && board[i + 1][j + 1] == 'X'&& r == 0) r =  move_down_right(board, length, id, i, j);
                    if(i + 1 < length && j - 1 >= 0 && board[i + 1][j - 1] == 'X'&& r == 0) r =  move_down_left(board, length, id, i, j);
                }

                if(r != 0) flag = 1;
            }
        }
    }
    
    return r;

}
/*It returns how many rival pieces there are in right direction.*/
/*_ O O O O X In this example, it returns four for computer.*/
int move_right(char **board, int length, int id, int x, int y) {

    int i;
    int counter;
    int flag;
    int flg;
    int r = 0;

        i = y + 1;
        counter = 0;
        flg = 0;
        flag = 0;
        while(i < length && !flag && !flg) {
           if(id == 0) {
                if(board[x][i] == 'X') flag = 1;
                else if(board[x][i] == '.') flg = 1;
                else counter++;
            }
                   
            if(id == 1) {
                if(board[x][i] == 'O') flag = 1;
                else if(board[x][i] == '.') flg = 1;
                else counter++;
            }
           
            
            i++;
        }
        if(flag == 1) r = counter;

        return r;
}
int move_left(char **board, int length, int id, int x, int y) {

    int i;
    int counter;
    int flag;
    int flg;
    int r = 0;
        
        i = y - 1;
        counter = 0;
        flg = 0;
        flag = 0;
        while(i >= 0 && !flag && !flg) {
            if(id == 0) {
                if(board[x][i] == 'X') flag = 1;
                else if(board[x][i] == '.')  flg = 1;
                else counter++;
            }
                   
            if(id == 1) {
                if(board[x][i] == 'O') flag = 1;
                else if(board[x][i] == '.')  flg = 1;
                else counter++;
            }
           
            i--;
        }

        if(flag == 1) r = counter;

        return r;
}
int move_down(char **board, int length, int id, int x, int y) {

    int i;
    int counter;
    int flag;
    int flg;
    int r = 0;

        i = x + 1;
        counter = 0;
        flg = 0;
        flag = 0;
        while(i < length && !flag && !flg) {
            if(id == 0) {
                if(board[i][y] == 'X') flag = 1;
                else if(board[i][y] == '.') flg = 1;
                else counter++;
            }
            if(id == 1) {
                if(board[i][y] == 'O') flag = 1;
                else if(board[i][y] == '.') flg = 1;
                else counter++;
            }
            i++;
        }
        
        if(flag == 1) r = counter;

        return r;
}
int move_up(char **board, int length, int id, int x, int y) {

     int i;
    int counter;
    int flag;
    int flg;
    int r = 0;

        i = x - 1;
        counter = 0;
        flag = 0;
        flg = 0;
        while(i >= 0 && !flag && !flg) {
           if(id == 0) {
                if(board[i][y] == 'X') flag = 1;
                else if(board[i][y] == '.') flg = 1;
                else counter++;
            }
                   
            if(id == 1) {
                if(board[i][y] == 'O') flag = 1;
                else if(board[i][y] == '.') flg = 1;
                else counter++;
            }
            i--;
        }

        if(flag == 1) r = counter;

        return r;
}
int move_up_right(char **board, int length, int id, int x, int y) {

    int i;
    int j;
    int counter;
    int flag;
    int flg;
    int r = 0;

        i = x - 1;
        j = y + 1;

        counter = 0;
        flag = 0;
        flg = 0;
        while(i >= 0 && j < length && !flag && !flg) {
          if(id == 0) {
                if(board[i][j] == 'X') flag = 1;
                else if(board[i][j] == '.') flg = 1;
                else counter++;
            }
            if(id == 1) {
                if(board[i][j] == 'O') flag = 1;
                else if(board[i][j] == '.') flg = 1;
                else counter++;
            }
            i--;
            j++;
        }

        if(flag == 1) r = counter;

        return r;
}
int move_up_left(char **board, int length, int id, int x, int y) {

    int i;
    int j;
    int counter;
    int flag;
    int flg;
    int r = 0;

        i = x - 1;
        j = y - 1;

        counter = 0;
        flag = 0;
        flg = 0;
        while(i >= 0 && j >= 0 && !flag && !flg) {
           if(id == 0) {
                if(board[i][j] == 'X') flag = 1;
                else if(board[i][j] == '.') flg = 1;
                else counter++;
            }
            if(id == 1) {
                if(board[i][j] == 'O') flag = 1;
                else if(board[i][j] == '.') flg = 1;
                else counter++;
            }
            i--;
            j--;
        }

        if(flag == 1) r = counter;

        return r;
}
int move_down_right(char **board, int length, int id, int x, int y) {

    int i;
    int j;
    int counter;
    int flag;
    int flg;
    int r = 0;

        i = x + 1;
        j = y + 1;

        counter = 0;
        flag = 0;
        flg = 0;
        while(i < length && j < length && !flag && !flg) {
          if(id == 0) {
                if(board[i][j] == 'X') flag = 1;
                else if(board[i][j] == '.') flg = 1;
                else counter++;
            }
            if(id == 1) {
                if(board[i][j] == 'O') flag = 1;
                else if(board[i][j] == '.') flg = 1;
                else counter++;
            }
            i++;
            j++;
        }

        if(flag == 1) r = counter;

        return r;
}
int move_down_left(char **board, int length, int id, int x, int y) {

    int i;
    int j;
    int counter;
    int flag;
    int flg;
    int r = 0;

        i = x + 1;
        j = y - 1;

        counter = 0;
        flg = 0;
        flag = 0;
        while(i < length && j >= 0 && !flag && !flg) {
           
           if(id == 0) {
                if(board[i][j] == 'X') flag = 1;
                else if(board[i][j] == '.') flg = 1;
                else counter++;
            }
            if(id == 1) {
                if(board[i][j] == 'O') flag = 1;
                else if(board[i][j] == '.') flg = 1;
                else counter++;
            }
            i++;
            j--;
        }

        if(flag == 1) r = counter;

        return r;
}