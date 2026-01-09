#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "users.dat"
#define XOR_KEY 0xA3 // Simple XOR key for basic password "encoding"

// Define the structure for a user account
typedef struct {
    char username[50];
    char password[50]; // Stores the encoded password
} User;

// --- Security Helper Functions ---

// Simple XOR encoding/decoding function
void xor_encode_decode(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = str[i] ^ XOR_KEY;
    }
}

// --- Function Prototypes ---
void adminLogin();
void mainMenu();
void addNewUser();
void viewUsers();
void searchUser();
void updatePassword();
void deleteUser();
int isUsernameExists(const char *username); 

int main() {
    adminLogin();
    return 0;
}

// --- Admin Login ---

void adminLogin() {
    char username[20];
    char password[20];
    int attempts = 0;
    const char correctUsername[] = "admin";
    const char correctPassword[] = "1234";

    while (attempts < 3) {
        printf("--- Admin Login Required ---\n");
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        if (strcmp(username, correctUsername) == 0 && strcmp(password, correctPassword) == 0) {
            printf("\nAdmin Login Successful! Access Granted.\n");
            mainMenu();
            return;
        } else {
            attempts++;
            printf("\nInvalid credentials. Attempt %d of 3.\n\n", attempts);
        }
    }
    printf("\nToo many failed login attempts. Exiting program.\n");
    exit(0);
}

// --- Main Menu ---

void mainMenu() {
    int choice;
    do {
        printf("\n\n--- User Management System ---\n");
        printf("1. Add New User\n");
        printf("2. View Users\n");
        printf("3. Search User\n");
        printf("4. Update Password\n");
        printf("5. Delete User\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            
            while (getchar() != '\n');
            choice = 0; 
        }

        switch (choice) {
            case 1:
                addNewUser();
                break;
            case 2:
                viewUsers();
                break;
            case 3:
                searchUser();
                break;
            case 4:
                updatePassword();
                break;
            case 5:
                deleteUser();
                break;
            case 6:
                printf("\nExiting the system. Goodbye!\n");
                break;
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice != 6);
}

// --- User Management Functions ---

// Helper function to check if a username already exists
int isUsernameExists(const char *username) {
    FILE *fp;
    User user;
    int found = 0;

    fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        return 0; // File doesn't exist, so user definitely doesn't
    }

    while (fread(&user, sizeof(User), 1, fp) == 1) {
        
        char decodedUsername[50];
        strcpy(decodedUsername, user.username);
        xor_encode_decode(decodedUsername); 

        if (strcmp(decodedUsername, username) == 0) {
            found = 1;
            break;
        }
    }
    
    if (ferror(fp)) {
        perror("Error reading file during existence check");
    }

    fclose(fp);
    return found;
}


void addNewUser() {
    FILE *fp;
    User newUser;
    char tempPass[50]; 

    printf("\n--- Add New User ---\n");
    printf("Enter Username: ");
    scanf("%s", newUser.username); 

    if (isUsernameExists(newUser.username)) {
        printf("\nError: Username '%s' already exists. Please choose another.\n", newUser.username);
        return;
    }
    
    // Encode username for storage
    xor_encode_decode(newUser.username);

    printf("Enter Password: ");
    scanf("%s", tempPass); 

    // Copy and encode password for storage
    strcpy(newUser.password, tempPass);
    xor_encode_decode(newUser.password); 

    fp = fopen(FILENAME, "ab");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return;
    }

    if (fwrite(&newUser, sizeof(User), 1, fp) != 1) {
        perror("Error writing user record to file");
    } else {
        // Decode username back for success message display (optional, but good practice)
        xor_encode_decode(newUser.username);
        printf("\nUser '%s' added successfully!\n", newUser.username);
    }

    fclose(fp);
}

void viewUsers() {
    FILE *fp;
    User user;
    char tempUsername[50];
    char tempPassword[50];

    fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("\nNo user accounts found or error opening file.\n");
        return;
    }

    printf("\n--- All User Accounts (Passwords hidden/encoded) ---\n");
    printf("| %-25s | %-20s |\n", "Username", "Password Status");
    printf("--------------------------------------------------\n");

    while (fread(&user, sizeof(User), 1, fp) == 1) {
        // Decode username for display
        strcpy(tempUsername, user.username);
        xor_encode_decode(tempUsername); 
        
        // Passwords are NOT decoded for display
        printf("| %-25s | %-20s |\n", tempUsername, "[ENCODED]");
    }
    printf("--------------------------------------------------\n");

    if (ferror(fp)) {
        perror("Error reading file");
    }

    fclose(fp);
}

void searchUser() {
    FILE *fp;
    User user;
    char searchUsername[50];
    int found = 0;
    char tempUsername[50];

    fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("\nNo user accounts found or error opening file.\n");
        return;
    }

    printf("\n--- Search User ---\n");
    printf("Enter Username to search: ");
    scanf("%s", searchUsername);

    while (fread(&user, sizeof(User), 1, fp) == 1) {
        // Decode username for comparison
        strcpy(tempUsername, user.username);
        xor_encode_decode(tempUsername); 

        if (strcmp(tempUsername, searchUsername) == 0) {
            printf("\nUser Found:\n");
            printf("Username: %s\n", tempUsername);
            printf("Password Status: [ENCODED]\n");
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nUser '%s' not found.\n", searchUsername);
    }

    if (ferror(fp)) {
        perror("Error reading file");
    }

    fclose(fp);
}

void updatePassword() {
    FILE *fp;
    User user;
    char updateUsername[50];
    char newPassword[50];
    int found = 0;
    long recordPosition;
    char tempUsername[50];

    fp = fopen(FILENAME, "r+b"); 
    if (fp == NULL) {
        printf("\nNo user accounts found or error opening file.\n");
        return;
    }

    printf("\n--- Update Password ---\n");
    printf("Enter Username whose password to update: ");
    scanf("%s", updateUsername);

    while (fread(&user, sizeof(User), 1, fp) == 1) {
        // Decode username for comparison
        strcpy(tempUsername, user.username);
        xor_encode_decode(tempUsername); 

        if (strcmp(tempUsername, updateUsername) == 0) {
            found = 1;
            recordPosition = ftell(fp) - sizeof(User); 
            
            printf("User Found: %s. Enter New Password: ", tempUsername);
            scanf("%s", newPassword);
            
            // Encode the new password
            xor_encode_decode(newPassword); 
            strcpy(user.password, newPassword); 

            fseek(fp, recordPosition, SEEK_SET); 
            if (fwrite(&user, sizeof(User), 1, fp) != 1) {
                perror("Error writing updated password to file");
            } else {
                printf("\nPassword for user '%s' updated successfully!\n", tempUsername);
            }
            break; 
        }
    }

    if (!found) {
        printf("\nUser '%s' not found.\n", updateUsername);
    }

    if (ferror(fp)) {
        perror("Error reading file");
    }

    fclose(fp);
}

void deleteUser() {
    FILE *fp, *tempFp;
    User user;
    char deleteUsername[50];
    int found = 0;
    char tempUsername[50];

    fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("\nNo user accounts found or error opening file.\n");
        return;
    }

    tempFp = fopen("temp_users.dat", "wb");
    if (tempFp == NULL) {
        perror("Error creating temporary file");
        fclose(fp);
        return;
    }

    printf("\n--- Delete User ---\n");
    printf("Enter Username to delete: ");
    scanf("%s", deleteUsername);

    while (fread(&user, sizeof(User), 1, fp) == 1) {
        // Decode username for comparison
        strcpy(tempUsername, user.username);
        xor_encode_decode(tempUsername); 

        if (strcmp(tempUsername, deleteUsername) == 0) {
            found = 1; 
            printf("User '%s' found and scheduled for deletion.\n", deleteUsername);
        } else {
            // Write the original (encoded) record to the temp file
            if (fwrite(&user, sizeof(User), 1, tempFp) != 1) {
                perror("Error writing user to temporary file");
                found = 0; 
                break;
            }
        }
    }

    if (ferror(fp)) {
        perror("Error reading source file");
    }

    fclose(fp);
    fclose(tempFp);

    if (found == 1) {
        if (remove(FILENAME) != 0) {
            perror("Error deleting original file");
        } else if (rename("temp_users.dat", FILENAME) != 0) {
            perror("Error renaming temporary file");
        } else {
            printf("\nUser '%s' deleted successfully!\n", deleteUsername);
        }
    } else {
        printf("\nUser '%s' not found. No deletion performed.\n", deleteUsername);
        remove("temp_users.dat"); 
    }
}