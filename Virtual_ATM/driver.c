#include <stdio.h>
#include <stdlib.h>

double get_balance();  /* Reads balance fromn file */
void update_balance(double new_balance);   /* Update balance in the file */
void check_balance();  /* Displays current balance */
void deposit_money();  /* Allows user to deposit money */
void withdraw_money();  /*Allows user to withdraw money */ 
void menu();  /* Displays the ATM Menu*/

int main() {

    menu();

    return 0;
}

void menu() {

    int option;  /* Input from user*/
    char error; /*Incorrectly entered input (character)*/
    
    printf("\n\n----- Virtual ATM -----\n\n");
    printf("1. Check Balance\n\n");
    printf("2. Deposit Money\n\n");
    printf("3. Withdraw Money\n\n");
    printf("4. Exit\n\n");
    printf("Choose an option: ");

    scanf("%d", &option);
    scanf("%c", &error); /* It takes improper input so that infinite loop cannot occure.*/
    

    switch(option) {

        case 1: check_balance(); break;
        case 2: deposit_money(); break;
        case 3: withdraw_money(); break;
        case 4: printf("\n\nThe ATM is being closed...");
                exit(0); /*The program is finished completely.*/
        default : printf("Please, enter valid option.\n\n");
    }

    menu();  /*Until user enters 4 (exit), menu function is called.*/
}


double get_balance() {

    double balance;
    int status; /*To check EOF*/
    FILE *fp;

    fp = fopen("account.txt","a+");

    if(fp == NULL) {
        printf("The file did not open.");
        exit(1);
    }

    status = fscanf(fp, "%lf", &balance);
    if(status == EOF) { /*It means that there is nothing entered in the file.*/
        printf("\nThe account could not be found. A new account was created with a balance of 100.00 TRY\n");
        balance = 100.00;
        fprintf(fp, "%.2lf", balance);
        fclose(fp);
        return balance;
    }
    
    fclose(fp);
    
    return balance;

}

void check_balance() {

    double balance = get_balance();

    printf("\nCurrent balance: %.2lf TRY", balance);


}




void deposit_money() {

    double deposit; /*The money to deposit*/
    double balance;
    int status; /*To check whether input correctly is entered or not */
    char error; /*Incorrectly entered input (character)*/

    printf("\nEnter amount to deposit: ");

    status = scanf("%lf", &deposit);
    if((status != 1) || (deposit < 0)) { 
        scanf("%c", &error); /* It takes improper input so that infinite loop cannot occure.*/
        printf("\nPlease, enter valid option\n");
        deposit_money(); /*Until user enters correct option, the function is called.*/
        return;
    }

    balance = get_balance();  /*The balance is being taken from the file.*/
    balance += deposit;

    update_balance(balance); /*The balance is being updated.*/

    printf("\nDeposit successfull! New balance: %.2lf TRY (Saved account.txt)", balance);

}

void withdraw_money() {

    double withdraw;
    double balance;
    int status; /*To check whether input correctly is entered or not */
    char error; /*Incorrectly entered input (character)*/

    printf("\nEnter amount to withdraw: ");

    status = scanf("%lf", &withdraw);
    if((status != 1) || (withdraw < 0)) {
        scanf("%c", &error);  /* It takes improper input so that infinite loop cannot occure.*/
        printf("\nPlease, enter valid option\n");
        withdraw_money(); /*Until user enters correct option, the function is called.*/
        return;
    }

    balance = get_balance(); /*The balance is being taken from the file.*/
    
    if(withdraw > balance) {
        printf("\nInsufficient funds! Your balance is only %.2lf TRY\n", balance);
        withdraw_money();
        return;
    }

    balance -= withdraw;
    update_balance(balance); /*The balance is being updated.*/

    printf("\nWithdraw successfull! New balance: %.2lf TRY (Saved account.txt)", balance);

}

void update_balance(double new_balance) {

    FILE *fp;

    fp = fopen("account.txt", "w");

    if(fp == NULL) {
        printf("The file did not open.");
        exit(1);
    }
    
    fprintf(fp, "%.2lf", new_balance);

    fclose(fp);
}