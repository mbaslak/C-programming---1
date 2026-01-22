#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void parsing(char questions_answers[][2][1500], char *filename_1, char *filename_2);
void tokenizing(char questions_answers[][2][1500], char *filename_2);
void encoding(char words[][2][50][30], char *filename_2);
void writing_file(int embeddings[][50][30][100], FILE *fp, int number_of_longest, int dimension_vector);
int find_longest_word(char words[][2][50][30]);
int find_longest_sentence(char words[][2][50][30]);

int main() {

    char filename_1[20];
    char filename_2[20];
    char questions_answers[300][2][1500];

    printf("*****************************\n");
    printf("        The Constraints     \n");
    printf("- You can only have maximum 299 question-answer pairs in the question-answer file.\n");
    printf("- The number of the words in the questions and answers should not exceed 50 in the file.\n");
    printf("- The max number of character of the words must be 30\n");
    printf("- Your question-answer file should be as follows:\n");
    printf("        Q: What is the meaning of the word 'photosynthesis'?\n");
    printf("        A: It is the process by which green plants use sunlight to make food from carbon dioxide and water\n        ---\n");
    printf("        Q: Why do we wear sunscreen?\n");
    printf("        A: We wear sunscreen to protect our skin from harmful ultraviolet rays from the sun\n       ---\n\n");
    printf("Please, enter the name of the database file.\n");
    scanf("%s", filename_1);
    printf("Please, enter the name of the embedding file.\n");
    scanf("%s", filename_2);

    parsing(questions_answers, filename_1, filename_2);

    return 0;

}

void parsing(char questions_answers[][2][1500], char *filename_1, char *filename_2) {

    FILE *fp;
    char line[300];
    int i;
    int length;

    fp = fopen(filename_1, "r");

    if(fp == NULL) {
        printf("The file has not opened.");
        exit(1);
    }

    i = 0;
    while(fgets(line, 300, fp) != NULL) {

        if(strncmp(line, "Q: ", 3) == 0) {
            length = strlen(line);
            line[length - 2] = '\0';  /* Query the reason of the problem about \r*/
            strcpy(questions_answers[i][0], line);
       }
        else if(strncmp(line, "A: ", 3) == 0) {
            length = strlen(line);
            line[length - 2] = '\0';
            strcpy(questions_answers[i][1], line);
            i++;
       }
    }
    questions_answers[i][0][0] = '#';
    fclose(fp);

    tokenizing(questions_answers, filename_2);
}

void tokenizing(char questions_answers[][2][1500], char *filename_2) {

    char words[300][2][50][30];
    int first;
    int i;
    int j;
    int k;
    char line[30];

   
    i = 0;
    while(questions_answers[i][0][0] != '#') {
        first = 3;
        j = 4;
        k = 0;
        while(questions_answers[i][0][j] != '\0') {
            if(questions_answers[i][0][j] == ' ') {
                if(questions_answers[i][0][first] != ' ') {
                    strncpy(line, &questions_answers[i][0][first], j - first);
                    strcpy(words[i][0][k], line);
                    words[i][0][k][j - first] = '\0';
                    k++;
                }
                first = j + 1;
            }
            j++;
        }
        if(questions_answers[i][0][first] != ' ')  {
            strncpy(words[i][0][k], &questions_answers[i][0][first], j - first);
            words[i][0][k][j - first] = '\0';
            words[i][0][k + 1][0] = '#';
        }
        else words[i][0][k][0] = '#';
       
        

        first = 3;
        j = 4;
        k = 0;
        while(questions_answers[i][1][j] != '\0') {
            if(questions_answers[i][1][j] == ' ') {
                if(questions_answers[i][1][first] != ' ') {
                    strncpy(line, &questions_answers[i][1][first], j - first);
                    strcpy(words[i][1][k], line);
                    words[i][1][k][j - first] = '\0';
                    k++;
                }
                first = j + 1;
            }
            j++;
        }
        if(questions_answers[i][1][first] != ' ') {
            strncpy(words[i][1][k], &questions_answers[i][1][first], j - first);
            words[i][1][k][j - first] = '\0';
            words[i][1][k + 1][0] = '#';
        }
        else words[i][1][k][0] = '#';
        
        i++;

    }
    words[i][0][0][0] = '$';
    
    encoding(words, filename_2);
}

void encoding(char words[][2][50][30], char *filename_2) {
    
    int number_of_longest;
    char map[100]; /*You can order in alphabetical hierarchy*/
    int embeddings[2][50][30][100]; /*For one question or answer*/
    char c;
    int i;
    int j;
    int k;
    int m;
    int p;
    int flag;
    int longest_sentence;
    int dimension_vector;
    int length;
    char temp;
    int number_pairs;
    FILE *fp;

    fp = fopen(filename_2, "wt");

    if(fp == NULL) {
        printf("The file has not opened.");
        exit(1);
    }
    
    p = 0;
    i = 0;
    while(words[i][0][0][0] != '$') {
        j = 0;
        while(words[i][0][j][0] != '#') {
            k = 0;
            while(words[i][0][j][k] != '\0') {
                flag = 0;
                for(m = 0; m < p && !flag; m++) {
                    if(words[i][0][j][k] == map[m] || words[i][0][j][k] == ' ' || words[i][0][j][k] == '\r' || words[i][0][j][k] == '\t' ) flag = 1;
                }
                if(flag != 1) {
                    map[p] = words[i][0][j][k];
                    p++;
                }
                k++;
            }
            j++;
        }
        j = 0;
        while(words[i][1][j][0] != '#') {
            k = 0;
            while(words[i][1][j][k] != '\0') {
                flag = 0;
                for(m = 0; m < p && !flag; m++) {
                    if(words[i][1][j][k] == map[m] || words[i][1][j][k] == ' ' || words[i][1][j][k] == '\r' || words[i][1][j][k] == '\t') flag = 1;
                }
                if(flag != 1) {
                    map[p] = words[i][1][j][k];
                    p++;
                }
                k++;
            }
            j++;
        }
        i++;
    }

    number_pairs = i;
    dimension_vector = p;
    number_of_longest = find_longest_word(words);
    longest_sentence = find_longest_sentence(words);

    fprintf(fp, "...\n");
    fprintf(fp, "The maximum length of a sentence embedding: %d\n", longest_sentence * number_of_longest * dimension_vector);
    fprintf(fp, "The dimension of the word embeddings: %d\n", number_of_longest * dimension_vector);
    fprintf(fp, "The number of question-answer pairs: %d\n", number_pairs);
    fprintf(fp, "...\n");
    fprintf(fp, "#####\n");

    k = dimension_vector;
    for(i = 0; i < dimension_vector; i++) {
        for(j = 0; j < k - 1; j++) {
            if(map[j] > map[j + 1]) {
                temp = map[j];
                map[j] = map[j + 1];
                map[j + 1] = temp;

            }
        }
        k--;
    }

    i = 0;
    while(words[i][0][0][0] != '$') {
        j = 0;
        while(words[i][0][j][0] != '#') {
            length = strlen(words[i][0][j]);
            if(number_of_longest > length) {
                for(k = 0; k < (number_of_longest - length); k++) {
                    for(p = 0; p < dimension_vector; p++) {
                        embeddings[0][j][k][p] = 0;
                    }
                }
            }
            else k = 0;
            m = 0;
            while(words[i][0][j][m] != '\0') {
                for(p = 0; p < dimension_vector; p++) {
                    if(words[i][0][j][m] == map[p]) {
                        embeddings[0][j][k][p] = 1;
                    }
                    else embeddings[0][j][k][p] = 0;
                }
                k++;
                m++;
            }
            j++;
        }
        embeddings[0][j][0][0] = - 1;
        j = 0;
        while(words[i][1][j][0] != '#') {
            length = strlen(words[i][1][j]);
            if(number_of_longest > length) {
                for(k = 0; k < (number_of_longest - length); k++) {
                    for(p = 0; p < dimension_vector; p++) {
                        embeddings[1][j][k][p] = 0;
                    }
                }
            }
            else k = 0;
            m = 0;
            while(words[i][1][j][m] != '\0') {
                for(p = 0; p < dimension_vector; p++) {
                    if(words[i][1][j][m] == map[p]) {
                        embeddings[1][j][k][p] = 1;
                    }
                    else embeddings[1][j][k][p] = 0;
                }
                k++;
                m++;
            }
            j++;
        }
        embeddings[1][j][0][0] = - 1;
        
        writing_file(embeddings, fp, number_of_longest, dimension_vector);
        i++;
    }



    
    fclose(fp);
   
}

int find_longest_sentence(char words[][2][50][30]) {

    int i;
    int j;
    int counter_q;
    int counter_a;
    int great = 0;

    i = 0;
    while(words[i][0][0][0] != '$') {
        j = 0;
        counter_q = 0;
        while(words[i][0][j][0] != '#') {
            if(strcmp(words[i][0][j], "") != 0 && strcmp(words[i][0][j], "\r") != 0) counter_q++;
            j++;
        }
        j = 0;
        counter_a = 0;
        while(words[i][1][j][0] != '#') {
            if(strcmp(words[i][1][j], "") != 0 && strcmp(words[i][1][j], "\r") != 0) counter_a++;
            j++;
        }
        if(counter_q >= counter_a) {
            if(great < counter_q) great = counter_q;
        }
        else {
            if(great < counter_a) great = counter_a;
        }
        
        i++;
    }

    return great;
}

int find_longest_word(char words[][2][50][30]) {

    int i;
    int j;
    int great = 0;

    i = 0;
    while(words[i][0][0][0] != '$') {
        j = 0;
        while(words[i][0][j][0] != '#') {
           if(strlen(words[i][0][j]) > great) great = strlen(words[i][0][j]);
           j++;
        }
        j = 0;
        while(words[i][1][j][0] != '#') {
           if(strlen(words[i][1][j]) > great) great = strlen(words[i][1][j]);
           j++;
        }
        i++;
    }

    return great;

}

void writing_file(int embeddings[][50][30][100], FILE *fp, int number_of_longest, int dimension_vector) {

    int i;
    int j;
    int k;



    i = 0;
    fprintf(fp, "Question: ");
    while(embeddings[0][i][0][0] != -1) {
        for(j = 0; j < number_of_longest; j++) {
            for(k = 0; k < dimension_vector; k++) {
                fprintf(fp, "%d", embeddings[0][i][j][k]);
            }
        }
        i++;
    }
    fprintf(fp, "\n");
    i = 0;
    fprintf(fp, "Answer: ");
    while(embeddings[1][i][0][0] != -1) {
        for(j = 0; j < number_of_longest; j++) {
            for(k = 0; k < dimension_vector; k++) {
                fprintf(fp, "%d", embeddings[1][i][j][k]);
            }
        }
        i++;
    }
    fprintf(fp, "\n---\n");

}
