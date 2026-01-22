#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct{
    char *question_decoded;
    char *question_encoded;
    char *answer_decoded;
    char *answer_encoded;
    int q_length;
    int a_length;
    char *kb_entries;
}pair;

void upload(pair *pr, FILE *fp, int max_sentence, int num_pair, int dimension_vector, char *map);
void knowledge_base(pair *pr, int max_sentence, int num_pair, int dimension_vector);
void equality(pair *pr, int max_sentence, int num_pair, int dimension_vector);
void converting_to_binary(char *question, char *embedding, int max_sentence, int dimension_vector, char *map);
void XOR_entries(char *input_1, char  *input_2, char *output, int max_sentence);
int comparison(pair *pr, char *embedding, int max_sentence, int num_pair, int dimension_vector, char *map);
void converting_to_literal(char *answer, char *retrieved_answer, char *map, int dimension_vector);


int main() {
    
    int i;
    pair *pr;
    int max_sentence;
    int num_pair;
    int dimension_vector;
    char embedding[25000];
    char garbage[20];
    char input_question[200];
    char grbg;
    int value;
    FILE *fp;
    char map[100] = {
        '\"', '\'', '-', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '?',
         'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 
         'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'Y', 'Z', 'a', 'b', 'c', 
         'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 
         'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'     
    };

   fp = fopen("embeddings.txt", "r");

    if(fp == NULL) {
        printf("The file has not opened.");
        exit(1);
    }

    fgets(garbage, 10, fp);
   
    while(fscanf(fp, "%d", &max_sentence) != 1) fscanf(fp, "%c", &grbg);
    fscanf(fp, "%c", &grbg);
    while(fscanf(fp, "%d", &dimension_vector) != 1) fscanf(fp, "%c", &grbg);
    fscanf(fp, "%c", &grbg);
    while(fscanf(fp, "%d", &num_pair) != 1) fscanf(fp, "%c", &grbg);
    fscanf(fp, "%c", &grbg);
    fgets(garbage, 10, fp);
    fgets(garbage, 10, fp);
    
    
    pr = (pair*)calloc(300, sizeof(pair));

    i = 0;
    while(i < 300) {
        (pr + i)->question_decoded = (char*)calloc(200, sizeof(char));
        (pr + i)->question_encoded = (char*)calloc(25000, sizeof(char));
    
        (pr + i)->answer_decoded = (char*)calloc(200, sizeof(char));
        (pr + i)->answer_encoded = (char*)calloc(25000, sizeof(char));

        (pr + i)->kb_entries = (char*)calloc(25000, sizeof(char));
        
        i++;
    }
    upload(pr, fp, max_sentence, num_pair, dimension_vector, map);
    equality(pr, max_sentence, num_pair, dimension_vector);
    knowledge_base(pr, max_sentence, num_pair, dimension_vector);

    while(!value) {
        printf("Please, ask any question:\n");
        fgets(input_question, 200, stdin);
        input_question[strlen(input_question) - 1] = '\0';
        embedding[0] = '\0';
        converting_to_binary(input_question, embedding, max_sentence, dimension_vector, map);
        value = comparison(pr, embedding, max_sentence, num_pair, dimension_vector, map);
    }
    

    for(i = 0; i < 300; i++) {
        free((pr + i)->question_decoded);
        (pr + i)->question_decoded = NULL;
        free((pr + i)->question_encoded);
        (pr + i)->question_encoded = NULL;
        free((pr + i)->answer_decoded);
        (pr + i)->answer_decoded = NULL;
        free((pr + i)->answer_encoded);
        (pr + i)->answer_encoded = NULL;
        free((pr + i)->kb_entries);
        (pr + i)->kb_entries = NULL;
    }

    free(pr);
    
    fclose(fp);

    

    return 0;
}

void upload(pair *pr, FILE *fp, int max_sentence, int num_pair, int dimension_vector, char *map) {
    
    int i;
    int j;
    int k;
    int p;
    int flag;
    int counter;
    char letter[100];
    char garbage[10];
    
    
    for(i = 0; i < num_pair; i++) {

        fscanf(fp, "%s%s", garbage, pr[i].question_encoded);
        fscanf(fp, "%s%s", garbage, pr[i].answer_encoded);
        fscanf(fp, "%s", garbage);

        pr[i].q_length = strlen(pr[i].question_encoded);
        pr[i].a_length = strlen(pr[i].answer_encoded);

        flag = 0;
        counter = 0;
        for(j = pr[i].q_length - 1; j >= 0  && !flag; j--) {
            if(pr[i].question_encoded[j] == '0') {
                counter++;
                if(counter == 65) {
                    pr[i].question_encoded[j] = '\0';
                    counter = 0;
                }
            }

            else {
                flag = 1;
                pr[i].q_length = strlen(pr[i].question_encoded);
            }

        }
        flag = 0;
        counter = 0;
        for(j = pr[i].a_length - 1; j >= 0  && !flag; j--) {
            if(pr[i].answer_encoded[j] == '0') {
                counter++;
                if(counter == 65) {
                    pr[i].answer_encoded[j] = '\0';
                    counter = 0;
                }
            }

             else {
                flag = 1;
                pr[i].a_length = strlen(pr[i].answer_encoded);
            }

        }
    }

    for(i = 0; i < num_pair; i++) {
        p = 0;
        for(j = 0; j < pr[i].q_length; j += 65) {
            strncpy(letter, &(pr[i].question_encoded[j]), 65);
            flag = 0;
            for(k = 0; k < 65 && !flag; k++) {
                if(letter[k] == '1') {
                    pr[i].question_decoded[p] = map[k];
                    p++;
                    flag = 1;
                }
                
            }
            if((j % dimension_vector) == 0){
                     pr[i].question_decoded[p] = ' ';
                     p++;
                }

        }
        p = 0;
        for(j = 0; j < pr[i].a_length; j += 65) {
            strncpy(letter, &(pr[i].answer_encoded[j]), 65);
            flag = 0;
            for(k = 0; k < 65 && !flag; k++) {
                if(letter[k] == '1') {
                    pr[i].answer_decoded[p] = map[k];
                    p++;
                    flag = 1;
                }
               
            }
             if((j % dimension_vector) == 0){
                     pr[i].answer_decoded[p] = ' ';
                     p++;
                }

        }
    }

}


void knowledge_base(pair *pr, int max_sentence, int num_pair, int dimension_vector) {

    int i;
    int j;
   
    for(i = 0; i < num_pair; i++) {
        for(j = 0; j < max_sentence; j++) {
            if(pr[i].question_encoded[j] == pr[i].answer_encoded[j]) pr[i].kb_entries[j] = '0';
            else pr[i].kb_entries[j] = '1';
        }
        pr[i].kb_entries[j] = '\0';
    }
}


void equality(pair *pr, int max_sentence, int num_pair, int dimension_vector) {


    int i;
    int j;
    int differance;

    for(i = 0; i < num_pair; i++) {
        differance = max_sentence - pr[i].q_length;
        for(j = pr[i].q_length - 1; j >= 0; j--) {
            pr[i].question_encoded[j + differance] = pr[i].question_encoded[j];
        }
        for(j = 0; j < differance; j++) {
            pr[i].question_encoded[j] = '0';
        }
        differance = max_sentence - pr[i].a_length;
        for(j = pr[i].a_length - 1; j >= 0; j--) {
            pr[i].answer_encoded[j + differance] = pr[i].answer_encoded[j];
        }
        for(j = 0; j < differance; j++) {
            pr[i].answer_encoded[j] = '0';
        }

    }
}

void converting_to_binary(char *question, char *embedding, int max_sentence, int dimension_vector, char *map) {

    char vector[100];
    int i;
    int j;
    int k;
    int p;
    char *words[25];
    char *ptr;
    int numb_word;
    int differance;

    words[0] = strtok(question, " ");
    i = 1;
    while((ptr = strtok(NULL, " ")) != NULL) {
        words[i] = ptr;
        i++;
    }
    
   
    numb_word = i;
    for(i = 0; i < numb_word; i++) {
        differance = dimension_vector / 65 - strlen(words[i]);
        for(j = 0; j < differance; j++) {
            for(k = 0; k < 65; k++) {
                vector[k] = '0';
            } 
            vector[65] = '\0';
            strcat(embedding, vector);
        }
        p = 0;
        while(words[i][p] != '\0') {
            for(j = 0; j < 65; j++) {
                if(words[i][p] == map[j]) {
                    vector[j] = '1';
                }
                else {
                   vector[j] = '0';
                }
            }
            vector[65] = '\0';
            strcat(embedding, vector);

            p++;
        }
    }

    differance = max_sentence - strlen(embedding);
        for(j = strlen(embedding) - 1; j >= 0; j--) {
            embedding[j + differance] = embedding[j];
        }
        for(j = 0; j < differance; j++) {
            embedding[j] = '0';
        }
        embedding[max_sentence] = '\0';
    
}


int comparison(pair *pr, char *embedding, int max_sentence, int num_pair, int dimension_vector, char *map) {

    int i;
    int j;
    int k;
    char answer[25000];
    char retrieved_answer[200];
    char result[25000];
    int counter;
    int flag;

    flag = 0;
    for(i = 0; i < num_pair; i++) {
        XOR_entries(embedding, pr[i].kb_entries, answer, max_sentence);
        XOR_entries(answer, pr[i].answer_encoded, result, max_sentence);

        
        counter = 0;
        for(j = 0; j < max_sentence; j++) {
            if(result[j] == '0') counter++;
        }

        if(((double)counter / max_sentence) > 0.999) {
            converting_to_literal(answer, retrieved_answer, map, dimension_vector);
            printf("Retrieved answer: %s\n", retrieved_answer);
            printf("Answer: %s\n\n", pr[i].answer_decoded);
            flag = 1;
        }
        

    }
    if(flag == 0) {
            printf("I have not understood you ask, please, could you enter again?\n");
    }
    
    return flag;
}


void XOR_entries(char *input_1, char  *input_2, char *output, int max_sentence) {

    int i;

    
    for(i = 0; i < max_sentence; i++) {
        if(input_1[i] == input_2[i]) output[i] = '0';
        else output[i] = '1';
    }
    output[i] = '\0';
}


void converting_to_literal(char *answer, char *retrieved_answer, char *map, int dimension_vector) {

    int p;
    int j;
    char letter[100];
    int flag;
    int k;
    int counter;

    counter = 0;
    p = 0;
    for(j = 0; j < strlen(answer); j += 65) {
        strncpy(letter, &(answer[j]), 65);
        flag = 0;
        for(k = 0; k < 65 && !flag; k++) {
            if(letter[k] == '1') {
                retrieved_answer[p] = map[k];
                p++;
                flag = 1;
            }
            
        }

        if(flag == 0) counter++;

        
        
        if(j % (dimension_vector) == 0){
            if(counter != 17) {
                retrieved_answer[p] = ' ';
                p++;
            }
            counter = 0;
        }
        
        
        

    }
    retrieved_answer[p] = '\0';
}

