
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account 
{
     int accNo;
    char name[50];
    float balance;

};
void createAccount();
void depositMoney();
void withdrawMoney();
void checkBalance();
void viewAllAccounts();

int main()
{
    int choice;

    while(1) {
        printf("\n==============================================\n");
        printf("            BANK MANAGEMENT SYSTEM             \n");
        printf("================================================\n");
        printf("1. Create New Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Account Balance\n");
        printf("5. View All Accounts \n");
        printf("6. Exit\n");
        printf("--------------------------------------------------\n");
        printf("Enter your choice:");
        scanf("%d", &choice );

        switch (choice) {
            case 1:
            createAccount();
            break;
            case 2:
            depositMoney();
            break;
            case 3:
            withdrawMoney();
            break;
            case 4:
            checkBalance();
            break;
            case 5:
            viewAllAccounts();
            break;
            case 6:
            printf("\n Thank you for using Bank Management System. Goodbye!\n");
            exit(0);
            default:

            printf("\nInvalid choice ! Please select between 1 and 6.\n");



        }







    }
    return 0;

}

void createAccount() {
    struct Account acc, temp;
    FILE *fp = fopen("accounts.dat","ab+");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;

    }
    printf("\n---Create New Account ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &acc.accNo);

    rewind(fp);
    while (fread(&temp, sizeof(struct Account), 1 , fp)) {
        if (temp.accNo == acc.accNo) {
            printf("Error : Account number %d already exists!\n", acc.accNo);
            fclose(fp);
            return;

        }
    }
    printf("Enter Account Holder Name:");
    getchar();
    fgets(acc.name, sizeof(acc.name), stdin);
    acc.name [strcspn(acc.name, "\n")] = '\0';

    printf("Enter Initial Deposit Amount:");
    scanf("%f", &acc.balance);
    if(acc.balance <0){
        printf("Initial deposit cannot be negative. setting balance to 0.\n");
         acc.balance = 0;
    }
    

fwrite(&acc, sizeof(struct Account), 1, fp);
fclose(fp);
printf("Account created successfully !\n");

}
void depositMoney() {
    int accNo, found = 0;
    float amount;
    struct Account acc;

    FILE *fp =fopen("accounts.dat" , "rb+");
    if (fp ==NULL) {
        printf("\nNo accounts found! Please create an account first . \n ");
        return;
    }
    printf("\n--- Deposit Money ----\n");
    printf("Enter Account Number : ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(struct Account),1,fp)) {
        if (acc.accNo == accNo) {
            found = 1;
            printf("Account Holder: %s | Current Balance: %.2f\n", acc.name, acc.balance);
            printf("Enter Amount To Deposit:");
            scanf("%f", &amount);

            if (amount <= 0) {
                printf("Invalid  amount! Deposit must be greater than 0.\n");

            } else {
                acc.balance += amount;
                fseek(fp, -(long)sizeof(struct Account),SEEK_CUR);
                fwrite(&acc, sizeof(struct Account), 1, fp);
                printf("Deposit successful! New Balance: %.2f\n", acc.balance);


            }
            break;
        }
    }
    if (!found) {
        printf("Account number %d not found!\n", accNo);

    }
    fclose(fp);

}
void withdrawMoney() {
    int accNo, found = 0;
    float amount;
    struct Account acc;

    FILE *fp = fopen("accounts.dat", "rb+");
    if(fp == NULL) {
        printf("\nNo accounts found! Please create an account first.\n");
        return;

    }
    printf("\n---Withdraw Money ---\n");
    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(struct Account),1,fp)) {
        if (acc.accNo == accNo) {
            found = 1;
            printf("Account Holder: %s | Current Balance: %.2f\n",acc.name, acc.balance);
            printf("EnterAmmount to Withdraw:");
            scanf("%f", &amount);

            if (amount <=0) {
                printf("Invalid amount! Withdrawal must be greater than 0.\n");

            } else if (amount > acc.balance) {
                printf("Insufficient balance! Transaction cancelled.\n");

            } else {
                acc.balance -= amount;
                fseek(fp, -(long)sizeof(struct Account), SEEK_CUR);
                fwrite(&acc, sizeof(struct Account),1,fp);
                printf("Withdrawal successful! Remaining Balance :%.2f\n", acc.balance);

            }
             break;

        }
    }
    if (!found) {
        printf("Account number %d not found!\n", accNo);

    }
    fclose(fp);

}
void checkBalance() {
    int accNo, found = 0;
    struct Account acc;

    FILE *fp = fopen("accounts.dat", "rb");
    if (fp == NULL) {
        printf("\nNo accounts found! Please create an account first.\n");
        return;


    }
    printf("\n--- Check Account Balance ---\n");
    printf("Enter Account Number:");
    scanf("%d", &accNo);

     while (fread(&acc, sizeof(struct Account),1, fp)) {
        if ( acc.accNo == accNo) {
            found = 1;
            printf("\nAccount Number : %d\n",acc.accNo);
            printf("Account Holder : %s\n",acc.name);
            printf("Current Balance : %.2f\n",acc.balance);
            break;
        }


     }
     if (!found) {
        printf("Account number %d not found!\n", accNo);

     }
     fclose(fp);

}
void viewAllAccounts() {
    struct Account acc;
    int count = 0;

    FILE *fp = fopen("accounts.dat" , "rb");
    if (fp == NULL) {
        printf("\nNo accounts found! Please create an account first.\n");
        return;

    }
    printf("\n--- All Bank Accounts ---\n");
    printf("%-12s %-25s %-12s\n" "Acc No.", "Holder Name", "Balance");
    printf("------------------------------------------------------\n");

    while (fread(&acc, sizeof(struct Account),1,fp)); {
    printf("%-12d %-25s %-12.2f\n", acc.accNo, acc.name, acc.balance);
    count++;
     
    }
    if (count == 0) {
        printf("No records available.\n");

    }
     fclose(fp);
}

 



        
        

    
    






        
    



