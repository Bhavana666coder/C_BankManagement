#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 10

struct Transaction {
    char type[15];  
    double amount;
};

struct Account {
    int accNo;
    char name[50];
    double balance;
    struct Transaction transactions[MAX_TRANSACTIONS];
    int tCount; 
};

struct Account accounts[MAX_ACCOUNTS];
int count = 0;


int generateAccNo() {
    int num;
    int unique;
    do {
        unique = 1;
        num = 100000 + rand() % 900000; 
        for(int i=0;i<count;i++){
            if(accounts[i].accNo == num) { unique = 0; break; }
        }
    } while(!unique);
    return num;
}


void addTransaction(int idx, char* type, double amount){
    if(accounts[idx].tCount < MAX_TRANSACTIONS){
        strcpy(accounts[idx].transactions[accounts[idx].tCount].type, type);
        accounts[idx].transactions[accounts[idx].tCount].amount = amount;
        accounts[idx].tCount++;
    }
}

void create_account() {
    if(count >= MAX_ACCOUNTS){
        printf("Bank full!\n");
        return;
    }
    accounts[count].accNo = generateAccNo();
    printf("Enter your name: ");
    scanf(" %[^\n]%*c", accounts[count].name);
    accounts[count].balance = 0;
    accounts[count].tCount = 0;
    printf("Account created! Your Account Number: %d\n", accounts[count].accNo);
    count++;
}


int findAccount(int accNo){
    for(int i=0;i<count;i++){
        if(accounts[i].accNo == accNo) return i;
    }
    return -1;
}


void deposit() {
    int accNo; double amount;
    printf("Enter account number: "); scanf("%d", &accNo);
    int idx = findAccount(accNo);
    if(idx == -1){ printf("Account not found!\n"); return; }
    printf("Enter amount to deposit: "); scanf("%lf", &amount);
    accounts[idx].balance += amount;
    addTransaction(idx, "Deposit", amount);
    printf("Deposited %.2lf. Available Balance: %.2lf\n", amount, accounts[idx].balance);
}


void withdraw() {
    int accNo; double amount;
    printf("Enter account number: "); scanf("%d", &accNo);
    int idx = findAccount(accNo);
    if(idx == -1){ printf("Account not found!\n"); return; }
    printf("Enter amount to withdraw: "); scanf("%lf", &amount);
    if(amount > accounts[idx].balance){
        printf("Insufficient balance! Available Balance: %.2lf\n", accounts[idx].balance);
        return;
    }
    accounts[idx].balance -= amount;
    addTransaction(idx, "Withdraw", amount);
    printf("Withdrawn %.2lf. Available Balance: %.2lf\n", amount, accounts[idx].balance);
}


void transfer() {
    int fromAcc, toAcc; double amount;
    printf("Enter your account number: "); scanf("%d", &fromAcc);
    int fromIdx = findAccount(fromAcc);
    if(fromIdx == -1){ printf("Account not found!\n"); return; }

    printf("Enter recipient account number: "); scanf("%d", &toAcc);
    int toIdx = findAccount(toAcc);
    if(toIdx == -1){ printf("Recipient account not found!\n"); return; }

    printf("Enter amount to transfer: "); scanf("%lf", &amount);
    if(amount > accounts[fromIdx].balance){
        printf("Insufficient balance! Available Balance: %.2lf\n", accounts[fromIdx].balance);
        return;
    }

    accounts[fromIdx].balance -= amount;
    accounts[toIdx].balance += amount;
    addTransaction(fromIdx, "TransferOut", amount);
    addTransaction(toIdx, "TransferIn", amount);
    printf("Transferred %.2lf to account %d. Your Available Balance: %.2lf\n", amount, toAcc, accounts[fromIdx].balance);
}

void display_account() {
    int accNo; 
    printf("Enter account number: "); scanf("%d", &accNo);
    int idx = findAccount(accNo);
    if(idx == -1){ printf("Account not found!\n"); return; }

    printf("\nAccount Number: %d\nName: %s\nBalance: %.2lf\n", accounts[idx].accNo, accounts[idx].name, accounts[idx].balance);
    printf("Last Transactions:\n");
    if(accounts[idx].tCount == 0) printf("No transactions yet.\n");
    for(int i=0;i<accounts[idx].tCount;i++){
        printf("%d. %s %.2lf\n", i+1, accounts[idx].transactions[i].type, accounts[idx].transactions[i].amount);
    }
}


void display_all_accounts() {
    if(count == 0){ printf("No accounts yet.\n"); return; }
    printf("\nAll Accounts:\n");
    for(int i=0;i<count;i++){
        printf("Account No: %d | Name: %s | Balance: %.2lf\n", accounts[i].accNo, accounts[i].name, accounts[i].balance);
    }
}

int main() {
    srand(time(0)); 
    int choice;

    do {
        printf("\n===== Bank Management System =====\n");
        printf("1: Create Account\n2: Deposit\n3: Withdraw\n4: Transfer\n5: Display Account\n6: Display All Accounts\n7: Exit\n");
        printf("Enter choice: "); scanf("%d", &choice);

        switch(choice){
            case 1: create_account(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: transfer(); break;
            case 5: display_account(); break;
            case 6: display_all_accounts(); break;
            case 7: printf("Exiting... Bye!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 7);

    return 0;
}


