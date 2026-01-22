#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define INCREMENT 5
#define CMD_NUMC 50

typedef enum{
    INSERT_INTO_CUSTOMER,
    DELETE_FROM_CUSTOMER,
    UPDATE_CUSTOMER_SET,
    TRUNCATE_TABLE_CUSTOMER,
}command;

typedef enum{
    BACKEND_DEVELOPER,
    FRONTEND_DEVELOPER,
    FULLSTACK_DEVELOPER,
    MOBILE_DEVELOPER,
    EMBEDDED_SOFTWARE_ENGINEER,
    GAME_DEVELOPER,
    DEVOPS_ENGINEER,
    TEST_ENGINEER
}JobType;

typedef struct{
    int day;
    int month;
    int year;
}date;

typedef struct{
    int id;
    char name[20];
    char mail[40];
    JobType job_t;
    int email_verified;
    date dt;
}person;

person  *insert(char *operation, person *customer, int *size, int *n);
person* truncate(char *operation, person *customer);
void delete_customer(char *operation, person *customer, int *n);
void update(char *operation, person *customer, int n);
void type_file(person *customer, int n);
int comparison(char *cmd, char commands[][CMD_NUMC]);
person *initialize();
void fill_customer(person *customer);
void print_job(JobType value, FILE *fp);
person *resize(person *operation, int *size);
int check_emptiness(char *operation, int i);
person *shrink(person *customer, int new, int *size);

int main() {

    int flg;
    int i;
    char operation[100];
    char cmd[30];
    person *customer;
    int size;
    int n;
    int r;
    int flag;
    char commands[4][50] = {

        "INSERT INTO CUSTOMER ",
        "DELETE FROM CUSTOMER WHERE ",
        "UPDATE CUSTOMER SET ",
        "TRUNCATE TABLE CUSTOMER",
    };

    customer = initialize();
    size = 15;
    n = 10;

    flag = 0;
    while(!flag) {
        printf("Please, enter any operation. (To exit, type quit)\n");
        fgets(operation, 100, stdin);
        operation[strlen(operation) - 1] = '\0';
        if(strcmp(operation, "quit") == 0) flag = 1;

        else {
           
            i = 0;
            flg = 0;
            while(!flg) {
                if(!isupper(operation[i]) && operation[i] != ' ') flg = 1;
                i++;
            }

            strncpy(cmd, operation, i - 1);
            cmd[i - 1] = '\0';
            r = comparison(cmd, commands);

            switch(r) {
                case INSERT_INTO_CUSTOMER: customer = insert(&operation[i - 1], customer, &size, &n); break;
                case DELETE_FROM_CUSTOMER: delete_customer(&operation[i - 1], customer, &n); 
                                            if(n < size / 2) customer = shrink(customer, size / 2, &size);
                                            break;
                case UPDATE_CUSTOMER_SET: update(&operation[i - 1], customer, n); break;
                case TRUNCATE_TABLE_CUSTOMER: customer = truncate(&operation[i - 1], customer);
                                                n = 0; 
                                                size = 15; break;
                default : printf("ERROR\n");
            }
        }

    }

    

    free(customer);

    return 0;
}
/*This function reduces the memory of customer array when number of items is below half size.*/
person *shrink(person *customer, int new, int *size) {

    customer = (person*)realloc(customer, sizeof(person) * new);

    *size = new;

    printf("The memory has been updated.\n");

    return customer;
}
/*It adds new person to customer array.*/
person  *insert(char *operation, person *customer, int *size, int *n) {

    int i;
    char *string, *str;
    char date[20];
    int counter;
    int index;
    int num;
    int length;
    char *oprt;

    oprt = (char*)calloc(100, sizeof(char));

    strcpy(oprt, operation);

    if(*n == *size) {
        customer = resize(customer, size);
        printf("The memory has been updated.\n");
    }

    counter = 0;
    i = 0;
    while(operation[i] != ';' && operation[i] != '\0') {
        if(operation[i] == ',') counter++;
        i++;
        if(operation[i] == '\0') {
            printf("The command is incorrect. The process failed. There is no semicolon.\n");
            free(oprt);
            return customer;
        }

    }
    if(counter != 4) {
        printf("The command is incorrect. The process is failed. There are missing commas.\n");
        free(oprt);
        return customer;
    }
    
    if(operation[0] != '(' || operation[strlen(operation) - 2] != ')') {
        printf("There is no parenthesis.");
        free(oprt);
        return customer;
    }


    else {
       
        string = strtok(operation, ",");
       
      
            if((length = strlen(string)) <= 6) strcpy(customer[*n].name, "null");

            else {
                i = 0;
                index = -1;
                /*In order to obtain string between commas, each quotes should exist otherwise string(name, mail, date) becomes null string.*/
                while(string[i + 2] != '\0' && strncmp("”", &string[i], 3) != 0) {
                    if(strncmp("“", &string[i], 3) == 0) index = i;
                    i++;
                }
                if(index == -1 || string[i + 2] == '\0') {
                    strcpy(customer[*n].name, "null");
                }
                else  strncpy(customer[*n].name, &string[index + 3], i - index - 3);
            }
    

        num = check_emptiness(oprt, 2);
        
        if(num == 0) strcpy(customer[*n].mail, "null");

        else {
            string = strtok(NULL, ",");

            if((length = strlen(string)) <= 6) strcpy(customer[*n].mail, "null");

            else {
                i = 0;
                index = -1;
                while(string[i + 2] != '\0' && strncmp("”", &string[i], 3) != 0) {
                    if(strncmp("“", &string[i], 3) == 0) index = i;
                    i++;
                }
                if(index == -1 || string[i + 2] == '\0') {
                    strcpy(customer[*n].mail, "null");
                }
                else strncpy(customer[*n].mail, &string[index + 3], i - index - 3);
            }
        }

        num = check_emptiness(oprt, 3);

        if(num == 0) customer[*n].job_t = BACKEND_DEVELOPER;

        else {
            string = strtok(NULL, ",");
            if(strlen(string) == 0) customer[*n].job_t = BACKEND_DEVELOPER;
            else {
                sscanf(string, "%d", &num);
                customer[*n].job_t = (JobType)num;
            }
        }
            
        num = check_emptiness(oprt, 4);
        
        if(num == 0) customer[*n].email_verified = 0;

        else {
            string = strtok(NULL, ",");
            if(strlen(string) == 0) customer[*n].email_verified = 0;
            else sscanf(string, "%d", &customer[*n].email_verified);
        }

        num = check_emptiness(oprt, 5);
        if(num == 0) {
            customer[*n].dt.day = 0;
            customer[*n].dt.month = 0;
            customer[*n].dt.year = 0;
        }

        else {
            string = strtok(NULL, ",");
       

            if((length = strlen(string)) <= 6) {
                customer[*n].dt.day = 0;
                customer[*n].dt.month = 0;
                customer[*n].dt.year = 0;
            }

            else {
                i = 0;
                index = -1;
                while(string[i + 2] != '\0' && strncmp("”", &string[i], 3) != 0) {
                    if(strncmp("“", &string[i], 3) == 0) index = i;
                    i++;
                }
                if(index == -1 || string[i + 2] == '\0') {
                    customer[*n].dt.day = 0;
                    customer[*n].dt.month = 0;
                    customer[*n].dt.year = 0;
                }
                else {
                    strncpy(date, &string[index + 3], i - index - 3);
                    date[i - index - 3] = '\0';

                    if(strlen(date) == 0) {
                        customer[*n].dt.day = 0;
                        customer[*n].dt.month = 0;
                        customer[*n].dt.year = 0;
                    }
                    
                    else {
                        str = strtok(date, ".");
                        sscanf(str, "%d", &customer[*n].dt.day);

                        str = strtok(NULL, ".");
                        sscanf(str, "%d", &customer[*n].dt.month);

                        str = strtok(NULL, ".");
                        sscanf(str, "%d", &customer[*n].dt.year);
                    }
                    
                }
        
            }
        }
        
        

        customer[*n].id = *n + 1;

        *n += 1;

        printf("The insert operation is successful\n\n");

        type_file(customer, *n);

    }

    free(oprt);

    return customer;

}
/*It is used for insert function. It indicates whether the string obtained by tokenizing with comma is empty or not.*/
int check_emptiness(char *operation, int i) {

    int j;
    int counter;
    int flag;
    int d;
    int number = 0;
    int r;

   
    
    flag = 0;
    d = 1;
    j = 1;
    counter = 0;
    while(!flag) {
        if(i == 5) {
            if(operation[j] == ')') {
                flag = 1;
                number = d - 1;
            }
        }
        if(operation[j] == ',') {
            counter++;
            number = d - 1;
            d = 0;
        }
        if(counter == i) flag = 1;
        j++;
        d++;
        
    }
    
    if(number == 0) r = 0;
    else r = 1;

    return r;
}
/*When number of items reachs size number, the memory is updated.*/
person *resize(person *customer, int *size) {
    
    *size = *size + INCREMENT;

    customer = (person*)realloc(customer, *size * sizeof(person));
    printf("\n%d\n", *size);

    return customer;
}
/*customer array is freed and then an array with 15 unit is created again.*/
person* truncate(char *operation, person *customer) {

    FILE *fp;

    if(operation[strlen(operation) - 1] != ';') {
        printf("The command is wrong, there is no semicolon.\n");
        return customer;
    }

    fp = fopen("out.txt", "a");

    if(fp == NULL) {
        printf("The file could not been opened.\n");
        return customer;
    }

    free(customer);

    customer = (person*)calloc(15, sizeof(person));

    fprintf(fp, "----------\n");

    printf("The truncate operation is successful\n\n");

    fclose(fp);
    return customer;

}

void update(char *operation, person *customer, int n) {

    char new_mail[40];
    JobType new_job;
    int id;
    int i, j;
    int index;
    int num;
    char garbage;
    int flag;
    FILE *fp;

    if(strlen(operation) < 36) {
        printf("The command is wrong.\n");
        return;
    }
    if(operation[strlen(operation) - 1] != ';') {
        printf("The command is wrong, there is no semicolon.\n");
        return;
    }

    i = 0;
    index = -1;
    while(operation[i + 2] != '\0' && strncmp("”", &operation[i], 3) != 0) {
        if(strncmp("“", &operation[i], 3) == 0) index = i;
        i++;
    }
    if(operation[i + 2] == '\0' || index == -1) {
        strcpy(new_mail, "null");
    }
    else {
        strncpy(new_mail, &operation[index + 3], i - index - 3);
        new_mail[ i - index - 3] = '\0';
        if(strlen(new_mail) == 0) strcpy(new_mail, "null");
    }

    i = 0;
    while(operation[i] != ',' && operation[i] != '\0') i++;

    if(operation[i] == ',') index = i;

    i = 0;
    while(sscanf(&operation[i], "%d", &num) != 1 && operation[i] != '\0') {
        sscanf(&operation[i], "%c", &garbage);
        i++;
    }

    if(operation[i] == '\0') {
        printf("The job type could not be detected.");
        return;
    }

    new_job = (JobType)num;    

    j = i + 1;
    while(sscanf(&operation[j], "%d", &num) != 1 && operation[j] != '\0') {
            sscanf(&operation[j], "%c", &garbage);
            j++;
    }

    if(operation[j] == '\0') {
        printf("The id number could not be detected.");
        return;
    }

    id = num;
    flag = 0;
    for(i = 0; i < n && !flag; i++) {
        if(customer[i].id == id) {
            strcpy(customer[i].mail, new_mail);
            customer[i].job_t = new_job;
            flag = 1;
        }
    }

    if(flag == 0) {
        fp = fopen("out.txt", "a");

        if(fp == NULL) {
            printf("The file could not be opened.\n");
            return;
        }
        
        fprintf(fp, "Error\n----------\n");
        printf("Error\n");

        fclose(fp);
        
    }

    else {
         type_file(customer, n);
         printf("Updating is successful.\n");
    }
   

    
}
/*The table is typed in to the file.*/
void type_file(person *customer, int n) {

    FILE *fp;
    int i;

    fp = fopen("out.txt", "a");

    if(fp == NULL) {
        printf("The file could not be opened.\n");
        exit(1);
    }

    for(i = 0; i < n; i++) {
        fprintf(fp, "%s,%s,", customer[i].name, customer[i].mail);
        print_job(customer[i].job_t, fp);
        
        if(customer[i].email_verified == 0) fprintf(fp, ",false,");
        else if(customer[i].email_verified == 1) fprintf(fp, ",true,");
        
        fprintf(fp, "%02d.%02d.%04d\n", customer[i].dt.day,  customer[i].dt.month,  customer[i].dt.year);

    }

    fprintf(fp, "----------\n");

    fclose(fp);

}
/*According to job type, text is printed.*/
void print_job(JobType value, FILE *fp) {

    switch(value) {
        case BACKEND_DEVELOPER : fprintf(fp, "BACKEND_DEVELOPER"); break;
        case FRONTEND_DEVELOPER : fprintf(fp, "FRONTEND_DEVELOPER"); break;
        case FULLSTACK_DEVELOPER : fprintf(fp, "FULLSTACK_DEVELOPER"); break;
        case MOBILE_DEVELOPER : fprintf(fp, "MOBILE_DEVELOPER"); break;
        case EMBEDDED_SOFTWARE_ENGINEER : fprintf(fp, "EMBEDDED_SOFTWARE_ENGINEER"); break;
        case GAME_DEVELOPER : fprintf(fp, "GAME_DEVELOPER"); break;
        case DEVOPS_ENGINEER : fprintf(fp, "DEVOPS_ENGINEER"); break;
        case TEST_ENGINEER : fprintf(fp, "TEST_ENGINEER"); break;
        default : printf("Job type does not match.");
                exit(1);
    }
}

void delete_customer(char *operation, person *customer, int *n) {

    int i;
    char garbage;
    int num;
    int id;
    int flag;
    int index;
    FILE *fp;

    if(strlen(operation) < 5) {
        printf("The command is wrong.\n");
        return;
    }
    if(operation[strlen(operation) - 1] != ';') {
        printf("The command is wrong, there is no semicolon.\n");
        return;
    }

    i = 0;
    while(sscanf(&operation[i], "%d", &num) != 1 && operation[i] != '\0') {
            sscanf(&operation[i], "%c", &garbage);
            i++;
    }

    if(operation[i] == '\0') {
        printf("The id number could not be detected.");
        return;
    }

    id = num;
    flag = 0;
    for(i = 0; i < *n && !flag; i++) {
        if(customer[i].id == id) {
            flag = 1;
            index = i;
        }
    }

    if(flag == 0) {
        fp = fopen("out.txt", "a");
        if(fp == NULL) {
            printf("The file could not be opened.\n");
            return;
        }

        fprintf(fp, "Error\n----------\n");
        printf("Error\n");

        fclose(fp);
    }

    else {
        for(i = index; i < *n - 1; i++) {
            customer[i] = customer[i + 1];
        }
        *n -= 1;

        type_file(customer, *n);
        printf("Deleting is successful.\n");
    }
    
    
        
}

/*It returns a index value according to what element in command string the command entered by user matches*/
int comparison(char *cmd, char commands[][CMD_NUMC]) {
    
    int i;
    int flag;
    flag = 0;
    for(i = 0; i < CMD_NUMC && !flag; i++) {
        if(strcmp(cmd, commands[i]) == 0) flag = 1;
    }
    return i - 1;
}
/*At the  begining, 15 units are allocated for customer and it is filled with the elements in input.txt file.*/
person *initialize() {

    person *customer;

    customer = (person*)calloc(15, sizeof(person));

    fill_customer(customer);

    return customer;

}
/*The customer is filled with inputs in input.txt.*/
void fill_customer(person *customer) {

    FILE *fp;
    int i;
    char string[100];
    char *str, *str1;
    int job;

    fp = fopen("input.txt", "r");

    if(fp == NULL) {
        printf("The file could not be opened.");
        exit(1);
    }

    i = 0;
    while(i < 10) {
        fgets(string, 100, fp);

        str = strtok(string, ",");
        strcpy(customer[i].name, str);

        str = strtok(NULL, ",");
        strcpy(customer[i].mail, str);

        str = strtok(NULL, ",");
        sscanf(str, "%d", &job);

        customer[i].job_t = (JobType)job;

        str = strtok(NULL, ",");
        sscanf(str, "%d", &customer[i].email_verified);

        str = strtok(NULL, ",");

        str1 = strtok(str, ".");
        sscanf(str1, "%d", &customer[i].dt.day);

        str1 = strtok(NULL, ".");
        sscanf(str1, "%d", &customer[i].dt.month);

        str1 = strtok(NULL, ".");
        sscanf(str1, "%d", &customer[i].dt.year);

        customer[i].id = i + 1;

        i++;
    }

    fclose(fp);
}