#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void admin();
void player();
int *generate_code();
int *get_guess();
void rank(int score, FILE *file);
char comparison(int *secret, int value, int k, int length); 

int main() {

    char option;
    char garbage;
    int flag = 1;
    
    

    srand(time(NULL));

    printf("Welcome to Codebreaker Game !!!\n");

    while(flag) {

        printf("🎉🎉🎉\n- Admin Mode (Enter 'A')\n");
        printf("- Player Mode (Enter 'P')\n");
        printf("- Exit (Enter 'E')\n\n");

    
        scanf("%c", &option);
        
        
        
        if(option == 'A') admin();
        else if(option == 'P') player();
        else if(option == 'E') flag = 0;
        else printf("Please, enter proper input.\n");

        while(getchar() != '\n');
    }

    return 0;
}

void admin() {

    int length;
    int range_min, range_max;
    int per_dup;
    int max_attemp;
    int point_c;
    int point_m;
    int point_w;
    int flag;
    int flg;
    FILE *fp;

    fp = fopen("vault_config.txt", "w");

    if(fp == NULL) {
        printf("The file did not open.");
        exit(1);
    }
    flag = 1;
    while(flag) {
        while(getchar() != '\n');

        printf("\nEnter code length: ");
        if(scanf("%d", &length) != 1 || length <= 0 ||  length > 40){printf("\nPlease, enter any number between 0 and 40.\n"); continue;} 
        
       
        printf("Enter digit range: \n");
        printf("\nMin: ");
        if(scanf("%d", &range_min) != 1 || range_min < 0 ||  range_min > 9) {printf("\nPlease, enter any number between 0 and 9.\n"); continue;} 
        

        printf("Max: ");
        if(scanf("%d", &range_max) != 1 || length <= 0 ||  length > 9 || range_min >= range_max) {printf("\nPlease, enter any number between 0 and 9.\nAlso min range could not be greater than, or equal to range max.\n"); continue;} 
        
        
        printf("\nDo you allow duplicates (0 = No, 1 = Yes): ");
        if((scanf("%d", &per_dup) != 1) || (per_dup != 0 && per_dup != 1) || (range_max - range_min < length && per_dup == 0)) {printf("\nPlease, enter 1 or 0.\nIf you do not allow duplicate, digit range could not be less than code length.\n"); continue;} 

        printf("\nEnter maximum number of attemps: ");
        if(scanf("%d", &max_attemp) != 1 || max_attemp <= 0) {printf("\nPlease, enter proper number.\n"); continue;}
        printf("\nEnter points for \n\n");

        printf("Correct digit in correct place (C): ");
        if(scanf("%d", &point_c) != 1) {printf("\nPlease, enter proper number.\n"); continue;} 

        printf("\nCorrect digit in wrong place (M): ");
        if(scanf("%d", &point_m) != 1) {printf("\nPlease, enter proper number.\n"); continue;} 

        printf("\nPenalty for wrong digit (W): ");
        if(scanf("%d", &point_w) != 1) {printf("\nPlease, enter proper number.\n"); continue;}

        flag = 0;
    }

    fprintf(fp, "CODE_LENGTH=%d\n", length);
    fprintf(fp, "DIGIT_MIN=%d\n", range_min);
    fprintf(fp, "DIGIT_MAX=%d\n", range_max);
    fprintf(fp, "MAX_ATTEMPTS=%d\n", max_attemp);
    fprintf(fp, "ALLOW_DUPLICATE=%d\n", per_dup);
    fprintf(fp, "POINTS_CORRECT=%d\n", point_c);
    fprintf(fp, "POINTS_MISPLACED=%d\n", point_m);
    fprintf(fp, "PENALTY_WRONG=%d\n", point_w);

    fclose(fp);
}

void player() {

    int length;
    int range_min, range_max;
    int per_dup;
    int max_attemp;
    int point_c;
    int point_m;
    int point_w;
    char garbage;
    int *secret;
    int *prediction;
    int i, j, k;
    char feedback;
    int score = 0;
    int counter;
    int flag = 0;
    time_t current = time(NULL);
    struct tm *local_tm = localtime(&current);
    FILE *fp;
    FILE *file;
    FILE *fl;

    fp = fopen("vault_config.txt", "r");

    if(fp == NULL) {
        printf("The file did not open.");
        exit(1);
    }

    while(fscanf(fp, "%d", &length) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &range_min) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &range_max) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &max_attemp) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &per_dup) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &point_c) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &point_m) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &point_w) != 1) fscanf(fp, "%c", &garbage);
    
    fclose(fp);

    file = fopen("game_log.txt", "w");

    if(file == NULL) {
        printf("The file did not open.");
        exit(1);
    }

    fl = fopen("vault_code.txt", "w");
    if(fl == NULL) {
        printf("The file did not open.");
        fclose(file);
        exit(1);
    }
    secret = generate_code();

    for(i = 0; i < length; i++) {
        fprintf(fl, "%d", secret[i]);
    }

    fclose(fl);


    fprintf(file, "--- Vault Codebreaker Game Log ---\n");
    fprintf(file, "Game Date: ");
    fprintf(file, "%d-%02d-%02d %02d:%02d:%02d\n", local_tm->tm_year + 1900, local_tm->tm_mon + 1, local_tm->tm_mday, local_tm->tm_hour, local_tm->tm_min, local_tm->tm_sec);
    fprintf(file, "Secret Code: ");
    for(i = 0; i < length; i++) {
        fprintf(file, "%d", secret[i]);
    }
    fprintf(file, "\nCode Length: %d\n", length);
    fprintf(file, "Digit Range: %d-%d\n", range_min, range_max);
    fprintf(file, "Duplicates Allowed: %d\n", per_dup);
    fprintf(file, "Max Attemps: %d\n\n", max_attemp);

    


    for(i = 0; i < max_attemp && !flag; i++) {
        
        printf("Attempt %d: ", i + 1);
        fprintf(fp, "Attempt %d: ", i + 1);

        prediction = get_guess();

        
        for(j = 0; j < length; j++) {
            printf("%d", prediction[j]);
            fprintf(file, "%d", prediction[j]);
        }

        printf(" => Feedback: ");
        fprintf(file, " => Feedback: ");

        counter = 0;
        for(k = 0; k < length; k++) {
            feedback = comparison(secret, prediction[k], k, length);
            switch(feedback) {
                case 'C': score += point_c; counter++; break;
                case 'M': score += point_m; break;
                case 'W': score -= point_w; break;

            }
            printf("%c ", feedback);
            fprintf(file, "%c ", feedback);
        }

        printf("| Score: %d\n\n", score);
        fprintf(file, "| Score: %d\n", score);
        

        if(counter == length) flag = 1;
        free(prediction);
    }

    printf("\n\nFinal Score: %d\n", score);
    printf("Rank: ");

    fprintf(file, "\n\nFinal Score: %d\n", score);
    fprintf(file, "Rank: ");

    

    rank(score, file);
    printf("To continue, enter any button.\n");
    free(secret);
    fclose(file);

}

int *generate_code() {

    int length;
    int range_min;
    int range_max;
    int *secret;
    char garbage;
    int per_dup;
    int i, j;
    int value;
    int flag;
    int max_attemp;
    int counter;
    FILE *fp;

    fp = fopen("vault_config.txt", "r");

    if(fp == NULL) {
        printf("The file did not open");
        exit(1);
    }

    while(fscanf(fp, "%d", &length) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &range_min) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &range_max) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &max_attemp) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &per_dup) != 1) fscanf(fp, "%c", &garbage);

    secret = (int*)malloc(length * sizeof(int));

    for(i = 0; i < length; i++) {
        if(per_dup == 0) {
            flag = 1;
            while(flag) {
                value = rand() % (range_max - range_min + 1) + range_min;
                counter = 0;
                for(j = 0; j < i; j++) {
                    if(value == secret[j]) counter++;
                }
                if(counter == 0) flag = 0;
            }
            secret[i] = value;
        }
        else if(per_dup == 1) secret[i] = rand() %  (range_max - range_min + 1)  + range_min;
    }

    fclose(fp);
    return secret;
}

int *get_guess() {

    int length;
    int range_min;
    int range_max;
    int *prediction;
    char garbage;
    int i, j;
    int flag, flag_1, flag_2;
    int per_dup;
    int max_attemp;
    int counter, cnt;
    int number;
    FILE *fp;

    fp = fopen("vault_config.txt", "r");

    if(fp == NULL) {
        printf("The file did not open");
        exit(1);
    }



    while(fscanf(fp, "%d", &length) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &range_min) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &range_max) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &max_attemp) != 1) fscanf(fp, "%c", &garbage);
    while(fscanf(fp, "%d", &per_dup) != 1) fscanf(fp, "%c", &garbage);

    prediction = (int*)malloc(length * sizeof(int));
   
    flag_1 = 1;
    while(flag_1) {
        cnt = 0;
        for(i = 0; i < length; i++) {
            if(scanf("%d", &prediction[i]) != 1 || prediction[i] < range_min || prediction[i] > range_max) {
                cnt++;
            }
        }
        if(cnt == 0) flag_1 = 0;
        else {
            printf("Please, enter proper code.\n");
            printf("Attempt: ");
            while(getchar() != '\n');
            continue;
        } 
      

        if(per_dup == 0) {
            flag = 0;
            flag_1 = 0;
            for(i = 0; i < length; i++) {
                counter = 0;
                for(j = 0; j < length; j++) {
                    if(prediction[i] == prediction[j]) {
                        counter++;
                        if(counter > 1) {
                            flag = 1;
                            break;
                        }
                    }
                }
                if(flag == 1) {
                    printf("You did not allow duplicates.\nPlease, enter proper number according to your option.");
                    printf("\n\nAttempt: ");
                    flag_1 = 1;
                    break;
                }
            }
            
        }
        else if(per_dup == 1) flag_1 = 0;
        while(getchar() != '\n');
    }

    fclose(fp);
    return prediction;

}

void rank(int score, FILE *file) {

    if(score >= 90) {
        printf("Code Master 🧠\n");
        printf("--------------------------------\n");
        fprintf(file, "Code Master 🧠\n");
        fprintf(file, "--------------------------------*n");
    }
    else if(score >= 70 && score < 90) {
        printf("Cipher Hunter 🔎\n");
        printf("--------------------------------\n");
        fprintf(file, "Cipher Hunter 🔎\n");
        fprintf(file, "--------------------------------\n");
    }
    else if(score >= 50 && score < 70) {
        printf("Number Sleuth 🕵️\n");
        printf("--------------------------------\n");
        fprintf(file, "Number Sleuth 🕵️\n");
        fprintf(file, "--------------------------------\n");
    }
    else if(score >= 30 && score < 50) {
        printf("Safe Kicker 💨\n");
        printf("--------------------------------\n");
        fprintf(file, "Safe Kicker 💨\n");
        fprintf(file, "--------------------------------\n");
    }
    else if(score >= 10 && score < 30) {
        printf("Lucky Breaker 🍀\n");
        printf("--------------------------------\n");
        fprintf(file, "Lucky Breaker 🍀\n");
        fprintf(file, "--------------------------------\n");
    }
    else if(score < 10) {
        printf("Code Potato 🥔\n");
        printf("--------------------------------\n");
        fprintf(file, "Code Potato 🥔\n");
        fprintf(file, "--------------------------------\n");
    }

    

} 

char comparison(int *secret, int value, int k, int length) {

    int r;
    int counter = 0;
    int i;

    if(value == secret[k]) r = 'C';

    else {
        for(i = 0; i < length; i++) {
            if(value == secret[i]) counter++;
        }
        if(counter > 0) r = 'M';
        else if(counter == 0) r = 'W';
    }

    return r;
}


