#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct bank {
    int accNo;
    char name[50];
    float balance;
};

void login() {
    char user[20], pass[20];
    while (1) {
        printf("\n--- LOGIN ---\n");
        printf("Username: ");
        scanf("%s", user);
        printf("Password: ");
        scanf("%s", pass);

        if (strcmp(user, "admin") == 0 && strcmp(pass, "1234") == 0) {
            printf("Login Successful ✅\n");
            break;
        } else {
            printf("Invalid Login ❌ Try Again\n");
        }
    }
}

void add() {
    FILE *fp = fopen("bank.dat", "ab");
    struct bank b;
    printf("Account No: ");
    scanf("%d", &b.accNo);
    printf("Name: ");
    scanf("%s", b.name);
    printf("Balance: ");
    scanf("%f", &b.balance);
    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);
}

void view() {
    FILE *fp = fopen("bank.dat", "rb");
    struct bank b;
    while (fread(&b, sizeof(b), 1, fp))
        printf("\nAcc:%d Name:%s Bal:%.2f\n", b.accNo, b.name, b.balance);
    fclose(fp);
}

void search() {
    FILE *fp = fopen("bank.dat", "rb");
    struct bank b; int acc, f = 0;
    printf("Enter Acc No: ");
    scanf("%d", &acc);
    while (fread(&b, sizeof(b), 1, fp))
        if (b.accNo == acc) {
            printf("\nName:%s Balance:%.2f\n", b.name, b.balance);
            f = 1;
        }
    if (!f) printf("Not Found ❌\n");
    fclose(fp);
}

void update() {
    FILE *fp = fopen("bank.dat", "rb+");
    struct bank b; int acc;
    printf("Enter Acc No: ");
    scanf("%d", &acc);
    while (fread(&b, sizeof(b), 1, fp))
        if (b.accNo == acc) {
            printf("New Name: ");
            scanf("%s", b.name);
            printf("New Balance: ");
            scanf("%f", &b.balance);
            fseek(fp, -sizeof(b), SEEK_CUR);
            fwrite(&b, sizeof(b), 1, fp);
        }
    fclose(fp);
}

void deleteAcc() {
    FILE *fp = fopen("bank.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    struct bank b; int acc;
    printf("Enter Acc No: ");
    scanf("%d", &acc);
    while (fread(&b, sizeof(b), 1, fp))
        if (b.accNo != acc)
            fwrite(&b, sizeof(b), 1, temp);

    fclose(fp); fclose(temp);
    remove("bank.dat");
    rename("temp.dat", "bank.dat");
}

int main() {
    login();
    int ch;
    while (1) {
        printf("\n1.Add 2.View 3.Search 4.Update 5.Delete 6.Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) add();
        else if (ch == 2) view();
        else if (ch == 3) search();
        else if (ch == 4) update();
        else if (ch == 5) deleteAcc();
        else exit(0);
    }
}
