#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum{
    CSE101, CSE102, CSE103, CSE104, CSE105
}lecture;

typedef struct {
    lecture subject;
    double grade;
}lct;

typedef struct node {
    char name[20];
    int id;
    lct lectures[20];
    double gpa;
    int num_lect;
    struct node *next;
}student;

student *append(student *root, char *name, int id, lct *lectures, int n);
void free_allocation(student *root);
int tokenizing_lectures(lct *lectures, char *lct);
lecture comparison(char *str);
int tokenizing_grades(lct *lectures, char *grades, int n);
void menu(student *root);
student *add_student(student *root);
student *remove_student(student *root);
student *search(student *root);
void add_lecture(student *root);
void print_table(student *std);
void print_enum(lecture lct, char *string);
void remove_lecture(student *root);
void print_id(student *root);
void print_list(student *root);
double GPA(lct *lectures, int n);
double taking_value(lecture lct);


int main() {
    student *root;

    root = NULL;

    menu(root);

    return 0;
}
/*The item entered its information is plugged in the linked list.*/
student *append(student *root, char *name, int id, lct *lectures, int n) {

    student *p = root;
    student *q;
    int i;

    if(root == NULL) {
        root = (student*)malloc(sizeof(student));
        strcpy(root->name, name);
        root->id = id;
        root->num_lect = n;

        for(i = 0; i < n; i++) root->lectures[i] = lectures[i];

        root->gpa = GPA(root->lectures, n);
        root->next = NULL;
    }
    else {
        while(p->next != NULL) p = p->next;

        p->next = (student*)malloc(sizeof(student));

        q = p->next;

        strcpy(q->name, name);
        q->id = id;

        for(i = 0; i < n; i++) q->lectures[i] = lectures[i];
        q->num_lect = n;
        q->gpa = GPA(q->lectures, n);
        q->next = NULL;
    }

    return root;
}
/*The linked list is freed.*/
void free_allocation(student *root) {
    student *p = root;
    student *q;

    while(p != NULL) {
        q = p->next;
        free(p);
        p = q;
    }
}
/*The lct string is tokenized by comma delimeter and then lectures lct array (lct is struct type) is filled for subjects.*/
int tokenizing_lectures(lct *lectures, char *lct) {
    char *str;
    int i;
    str = strtok(lct, ",");

    i = 0;
    while(str != NULL) {
        lectures[i].subject = comparison(str);
        str = strtok(NULL, ",");
        i++;
    }
    return i;
}
/*According to lecture string, it returns a value in lecture enum type.*/
lecture comparison(char *str) {

    lecture subject;

    if(strcmp(str, "CSE101") == 0) subject = CSE101;
    else if(strcmp(str, "CSE102") == 0) subject = CSE102;
    else if(strcmp(str, "CSE103") == 0) subject = CSE103;
    else if(strcmp(str, "CSE104") == 0) subject = CSE104;
    else if(strcmp(str, "CSE105") == 0) subject = CSE105;
    else {
        printf("The subject could not be matched.\n");
        exit(1);
    }

    return subject;
}
/*The lct string is tokenized by comma delimeter and then lectures lct array (lct is enum type) is filled for grades.
 Also, it returns value related to whether the number of subjects and the number of grades are equal to each other or not.*/
int tokenizing_grades(lct *lectures, char *grades, int n) {

    char *str;
    int i;

    str = strtok(grades, ",");
    i = 0;
    while(str != NULL) {
        sscanf(str, "%lf", &lectures[i].grade);
        str = strtok(NULL, ",");
        i++;
    }

    if(i == n) return 1;
    else return 0;
}
/*It takes option from user. When option is Exit, memory is freed and menu function is closed.*/
void menu(student *root) {

    int option;
    int flag = 0;
    int status;
    student *p;

    while(!flag) {
        printf("\nMenu\n");
        printf("1. Add Student\n");
        printf("2. Remove Student\n");
        printf("3. Search Student\n");
        printf("4. Add Lecture\n");
        printf("5. Remove Lecture\n");
        printf("6. Print ID\n");
        printf("7. Print List \n");
        printf("8. Exit\n");

        status = scanf("%d", &option);
        while(getchar() != '\n');

        if(!status) {
            printf("Please, enter proper option.\n");
        }

        else {
            switch(option) {
                case 1: printf("Choice: 1\n");
                        root = add_student(root); break;
                case 2: printf("Choice: 2\n");
                        root = remove_student(root); break;
                case 3: printf("Choice: 3\n");
                        p = search(root);
                        if(p != NULL) print_table(root); break;
                case 4: printf("Choice: 4\n");
                        add_lecture(root); break;
                case 5: printf("Choice: 5\n");
                        remove_lecture(root); break;
                case 6: printf("Choice: 6\n");
                        print_id(root); break;
                case 7: printf("Choice: 7\n");
                        print_list(root); break;
                case 8: printf("Choice: 8\n");
                        free_allocation(root);
                        printf("Freeing memory... Have a nice day!\n");
                        flag = 1;
                        break;
                default: printf("Please, enter proper option.\n");
            }
        }
        
    }    
}
/*In order to append a new student to the linked list, some information is taken from user, and append function is called.*/
student *add_student(student *root) {
    lct lectures[20];
    char name[20];
    char lect[50];
    char grades[50];
    int id;
    int flag;
    int i, j, n, check;
    student *p = root;

    if(root != NULL) {
        i = 0;
        while(p != NULL) {
            p = p->next;
            i++;
        }
        id = i + 1;
    }

    else id = 1;

    printf("Enter student name: ");
    fgets(name, 20, stdin);
    name[strlen(name) - 1] = '\0';
    

    printf("Enter lectures: ");
    scanf("%s", lect);
    while(getchar() != '\n');

    printf("Enter grades: ");
    scanf("%s", grades);
    while(getchar() != '\n');

    n = tokenizing_lectures(lectures, lect);
    flag = 0;
    for(i = 0; i < n && !flag; i++) {
        
        for(j = i + 1; j < n && !flag; j++) {
            if(lectures[i].subject == lectures[j].subject) flag = 1;
        }
    }

    if(flag == 1) {
        printf("Entered lectures must be different from each  other.\n");
        root = add_student(root);
    }
    else {
        check = tokenizing_grades(lectures, grades, n);

        if(check == 0) {
            printf("Number of lectures should be equal to number of grades.\n");
            root = add_student(root);
        }
        else {
            root = append(root, name, id, lectures, n);
            printf("Student added.\n");
            print_id(root);
        }
    }
    
    return root;
}
/*According to entered id number, student is removed from the list.*/
student *remove_student(student *root) {

    int id;
    student *p = root;
    student *q;

    if(root == NULL) {
        printf("There is no any student.\n");
    }
    else {
        printf("Enter student id: ");
        scanf("%d", &id);
        while(getchar() != '\n');
        if(root->id == id) {
            root = root->next;
            free(p);
            printf("Student was removed.\n");
            print_id(root);
        }

        else {
            while(p->next != NULL && p->next->id != id) p = p->next;

            if(p->next == NULL) printf("Student not found \n");
            else if(p->next->id == id) {
                q = p->next;
                p->next = p->next->next;
                free(q);
                printf("Student was removed.\n");
                print_id(root);
            }
        }

    }
    
    return root;
}

/*According to id number, the student is searched and the information is printed in menu function.*/
student *search(student *root) {

    int id;
    student *p = root;
    int i;
    int flag = 0;

    if(root == NULL) {
        printf("There is no any student.\n");
    }

    else {
        while(!flag) {
            printf("Enter student id: \n");
            if(!scanf("%d", &id)) {
                printf("Please, enter a number.\n");
                while(getchar() != '\n');
            }

            else {
                flag = 1;
                while(p != NULL && p->id != id) p = p->next;

                if(p == NULL) 
                    printf("Student not found.\n");
            
            }
          
        }
        
    }

    return p;
    
}
/*New lectures are appended, or lectures is updated.*/
void add_lecture(student *root) {

    char lectures[50];
    char grades[50];
    student *p = root;
    int id;
    int n;
    int check;
    int i;
    int j;
    int counter;
    int flag = 0;
    lct lect[20];

    if(root == NULL) {
        printf("There is no any student.\n");
    }

    else {
        printf("Enter student id: \n");
        scanf("%d", &id);
        while(getchar() != '\n');

        printf("Enter lectures \n");
        scanf("%s", lectures);
        while(getchar() != '\n');

        printf("Enter grades: \n");
        scanf("%s", grades);
        while(getchar() != '\n');

        n = tokenizing_lectures(lect, lectures);
        flag = 0;
        for(i = 0; i < n && !flag; i++) {
            
            for(j = i + 1; j < n && !flag; j++) {
                if(lect[i].subject == lect[j].subject) flag = 1;
            }
        }
        if(flag == 1) {
            printf("Entered lectures must be different from each  other.\n");
            add_lecture(root);
        }
        else {
            check = tokenizing_grades(lect, grades, n);

            if(check == 0) {
                printf("Number of lectures should be equal to number of grades.\n");
                add_lecture(root);
            }
            else {
                while(p != NULL && p->id != id) p = p->next;

                if(p == NULL)
                    printf("Student not found\n");

                else if(p->id == id) {
                    
                    counter = 0;
                    for(i = 0; i < n; i++) {
                        flag = 0;
                        for(j = 0; j < p->num_lect && !flag; j++) {
                            if(lect[i].subject == p->lectures[j].subject) {
                                flag = 1;
                                p->lectures[j] = lect[i];
                            }
                        }
                        if(flag == 0) {
                            counter++;
                            p->lectures[p->num_lect + counter - 1] = lect[i];
                        }
                    }
                    p->num_lect += counter;
                    p->gpa = GPA(p->lectures, p->num_lect);
                    print_table(p);

                }
            }
        }
       
    }
}

/*For one student, the information is printed in table form.*/
void print_table(student *std) {

    int i;
    char string[100];
    char str[100];

    str[0] = '\0';
    string[0] = '\0';

    printf("------------------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("Name                                Lectures                                                                Grades                          GPA\n");
    printf("------------------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("%-35s", std->name);
    print_enum(std->lectures[0].subject, string);
    
    for(i = 1; i < std->num_lect; i++) {
        strcat(string, ",");
        print_enum(std->lectures[i].subject,string);
    }

    printf("%-70s", string);
   
    printf("%.0lf", std->lectures[0].grade);

    for(i = 1; i < std->num_lect; i++) 
        printf(",%.0lf", std->lectures[i].grade);

    printf("%30.2f\n", std->gpa);
}
/*For the table, the lectures are printed according to lecture enum values.*/
void print_enum(lecture lct, char *string) {
    
    switch(lct) {
        case CSE101: strcat(string, "CSE101"); break;
        case CSE102: strcat(string, "CSE102"); break;
        case CSE103: strcat(string, "CSE103"); break;
        case CSE104: strcat(string, "CSE104"); break;
        case CSE105: strcat(string, "CSE105"); break;
        default :   printf("Wrong lecture!\n");
                    exit(1);
    }

}
/*For one student, the lecture is removed from lct array.*/
void remove_lecture(student *root) {

    int id;
    int n;
    int check;
    int i;
    int j;
    int k;
    int counter;
    int flag;
    student *p = root;
    char lectures[50];
    lct lect[50];
    
    if(root == NULL) printf("There is no any student \n");
    else {
        printf("Enter student id: ");
        scanf("%d", &id);
        while(getchar() != '\n');
        while(p != NULL && p->id != id) p = p->next;

        if(p == NULL) {
            printf("Student not found.\n");
            remove_lecture(root);
        }
        else {
            if(p->num_lect == 1) printf("There is only one lecture. Remove operation is aborted.\n");
            else {
                printf("Enter lectures: ");
                scanf("%s", lectures);
                while(getchar() != '\n');
                n = tokenizing_lectures(lect, lectures);
                counter = 0;
                for(i = 0; i < n; i++) {
                    flag = 0;
                    for(j = 0; j < p->num_lect && !flag; j++) {
                        if(p->lectures[j].subject == lect[i].subject) {
                            flag = 1;
                            counter++;
                            for(k = j; k < p->num_lect - 1; k++) {
                                p->lectures[k] = p->lectures[k + 1];
                            }
                            p->num_lect -= 1;
                        }
                    }
                }
                if(counter == 0) printf("The lecture could not be found.\n");
                p->gpa = GPA(p->lectures, p->num_lect);
                print_table(root);
            }
            
        }
    }
    
}
/*The id numbers of the students are printed.*/
void print_id(student *root) {

    student *p = root;

    if(root == NULL) printf("There is no any student.\n");

    else {
        printf("id: ");
        printf("%d", p->id);
        p = p->next;
        while(p != NULL) {
            printf(",%d", p->id);
            p = p->next;
        }
    }
}
/*For all students, their information is printed.*/
void print_list(student *root) {

    student *p = root;
    int i;
    char string[100];

    string[0] = '\0';

    if(root == NULL) printf("There is no any student.\n");

    else {

        printf("----------------------------------------------------------------------------------------------------------------------------------------------------------\n");
        printf("Name                                Lectures                                                            Grades                          GPA             id\n");
        printf("---------------------------------------------------------------------------------------------------------------------------------------------------------\n");

        while(p != NULL) {

            printf("%-35s", p->name);
            print_enum(p->lectures[0].subject, string);
    
            for(i = 1; i < p->num_lect; i++) {
                strcat(string, ",");
                print_enum(p->lectures[i].subject, string);
            }

            printf("%-70s", string);
           
            printf("%.0lf", p->lectures[0].grade);

            for(i = 1; i < p->num_lect; i++) 
                printf(",%.0lf", p->lectures[i].grade);

            
            printf("%30.2f", p->gpa);
            printf("%10d\n", p->id);

            p = p->next;
            string[0] = '\0';
        }
    }
}
/*GPA is calculated and it is returned.*/
double GPA(lct *lectures, int n) {

    double sum = 0;
    double sum_1 = 0;
    int i;
    double result;

    for(i = 0; i < n; i++) {
        sum += taking_value(lectures[i].subject) * lectures[i].grade;
        sum_1 += taking_value(lectures[i].subject);
    }

    result = sum / sum_1;

    return result;

}
/*For GPA calculation, the credits of the lecture are returned.*/
double taking_value(lecture lct) {

    double r;

    switch(lct) {

        case CSE101: r = 2; break;
        case CSE102: r = 3; break;
        case CSE103: r = 3; break;
        case CSE104: r = 4; break;
        case CSE105: r = 5; break;
        default : printf("The lecture does not match.\n");
                    exit(1);
    }

    return r;
}