#include <stdio.h>

int main() {
    float balance, emi, interest;
    int months;

    printf("Enter Loan Amount: ");
    scanf("%f",&balance);
    printf("Enter EMI: ");
    scanf("%f",&emi);
    printf("Enter Months: ");
    scanf("%d",&months);

    for(int i=1;i<=months;i++) {
        interest = balance * 0.02;
        balance = balance + interest - emi;
    }

    printf("Remaining Balance = %.2f\n", balance);
    return 0;
}
