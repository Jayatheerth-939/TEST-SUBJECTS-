#include <stdio.h>

float balance = 0; // Global balance variable

void deposit()
{
    float amount;
    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid amount!\n");
        return;
    }

    balance += amount;
    printf("Amount Deposited Successfully!\n");
    printf("Current Balance: %.2f\n", balance);
}

void withdraw()
{
    float amount;
    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid amount!\n");
        return;
    }

    if (amount > balance)
    {
        printf("Insufficient Balance!\n");
        return;
    }

    balance -= amount;
    printf("Amount Withdrawn Successfully!\n");
    printf("Current Balance: %.2f\n", balance);
}

void checkBalance()
{
    printf("Your Current Balance: %.2f\n", balance);
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n------ BANKING SYSTEM ------\n");
        printf("1. Deposit Money\n");
        printf("2. Withdraw Money\n");
        printf("3. Check Balance\n");
        printf("4. Exit\n");
        printf("----------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            deposit();
            break;
        case 2:
            withdraw();
            break;
        case 3:
            checkBalance();
            break;
        case 4:
            printf("Thank you for using our banking system!\n");
            return 0;
        default:
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
