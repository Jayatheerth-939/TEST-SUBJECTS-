#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "bookings.dat"

typedef struct {
    int ticketNumber;
    char passengerName[50];
    char destination[50]; 
} Booking;

void login();
void mainMenu();
void bookTicket();
void viewAllBookings();
void searchTicket();
void updateBooking();
void cancelBooking();

int main() {
    login();
    return 0;
}

void login() {
    char username[20];
    char password[20];
    int attempts = 0;
    const char correctUsername[] = "admin";
    const char correctPassword[] = "1234";

    while (attempts < 3) {
        printf("--- Booking System Login ---\n");
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        if (strcmp(username, correctUsername) == 0 && strcmp(password, correctPassword) == 0) {
            printf("\nLogin Successful! Welcome to the Booking System.\n");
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

void mainMenu() {
    int choice;
    do {
        printf("\n\n--- Ticket Booking/Reservation System ---\n");
        printf("1. Book Ticket\n");
        printf("2. View All Bookings\n");
        printf("3. Search Ticket by Number\n");
        printf("4. Update Booking\n");
        printf("5. Cancel Booking\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            
            while (getchar() != '\n');
            choice = 0; 
        }

        switch (choice) {
            case 1:
                bookTicket();
                break;
            case 2:
                viewAllBookings();
                break;
            case 3:
                searchTicket();
                break;
            case 4:
                updateBooking();
                break;
            case 5:
                cancelBooking();
                break;
            case 6:
                printf("\nExiting the system. Thank you!\n");
                break;
            default:
                printf("\nInvalid choice. Please enter a number between 1 and 6.\n");
        }
    } while (choice != 6);
}

void bookTicket() {
    FILE *fp;
    Booking newBooking;

    fp = fopen(FILENAME, "ab");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return;
    }

    printf("\n--- Book New Ticket ---\n");
    printf("Enter Ticket Number (Integer): ");
    if (scanf("%d", &newBooking.ticketNumber) != 1) {
        printf("Invalid Ticket Number input.\n");
        while (getchar() != '\n'); 
        fclose(fp);
        return;
    }
    printf("Enter Passenger Name (e.g., John_Doe): ");
    scanf("%s", newBooking.passengerName); 
    printf("Enter Destination/Route (e.g., Delhi_to_Mumbai): ");
    scanf("%s", newBooking.destination); 

    if (fwrite(&newBooking, sizeof(Booking), 1, fp) != 1) {
        perror("Error writing booking to file");
    } else {
        printf("\nTicket booked successfully! Ticket Number: %d\n", newBooking.ticketNumber);
    }

    fclose(fp);
}

void viewAllBookings() {
    FILE *fp;
    Booking booking;

    fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("\nNo bookings found or error opening file.\n");
        return;
    }

    printf("\n--- All Bookings ---\n");
    printf("| %-15s | %-25s | %-20s |\n", "Ticket Number", "Passenger Name", "Destination/Route");
    printf("------------------------------------------------------------------\n");

    while (fread(&booking, sizeof(Booking), 1, fp) == 1) {
        printf("| %-15d | %-25s | %-20s |\n", booking.ticketNumber, booking.passengerName, booking.destination);
    }
    printf("------------------------------------------------------------------\n");

    if (feof(fp)) {
        
    } else if (ferror(fp)) {
        perror("Error reading file");
    }

    fclose(fp);
}

void searchTicket() {
    FILE *fp;
    Booking booking;
    int searchNumber, found = 0;

    fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("\nNo bookings found or error opening file.\n");
        return;
    }

    printf("\n--- Search Ticket ---\n");
    printf("Enter Ticket Number to search: ");
    if (scanf("%d", &searchNumber) != 1) {
        printf("Invalid Ticket Number input.\n");
        while (getchar() != '\n'); 
        fclose(fp);
        return;
    }

    while (fread(&booking, sizeof(Booking), 1, fp) == 1) {
        if (booking.ticketNumber == searchNumber) {
            printf("\nTicket Found:\n");
            printf("Ticket Number: %d\n", booking.ticketNumber);
            printf("Passenger Name: %s\n", booking.passengerName);
            printf("Destination/Route: %s\n", booking.destination);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("\nTicket with Number %d not found.\n", searchNumber);
    }

    if (ferror(fp)) {
        perror("Error reading file");
    }

    fclose(fp);
}

void updateBooking() {
    FILE *fp;
    Booking booking;
    int updateNumber, found = 0;
    long recordPosition;

    fp = fopen(FILENAME, "r+b"); 
    if (fp == NULL) {
        printf("\nNo bookings found or error opening file.\n");
        return;
    }

    printf("\n--- Update Booking ---\n");
    printf("Enter Ticket Number of the booking to update: ");
    if (scanf("%d", &updateNumber) != 1) {
        printf("Invalid Ticket Number input.\n");
        while (getchar() != '\n'); 
        fclose(fp);
        return;
    }

    while (fread(&booking, sizeof(Booking), 1, fp) == 1) {
        if (booking.ticketNumber == updateNumber) {
            found = 1;
            recordPosition = ftell(fp) - sizeof(Booking); 
            
            printf("\nBooking Found. Enter New Details:\n");
            printf("Current Passenger Name: %s\n", booking.passengerName);
            printf("Enter New Passenger Name (e.g., Jane_Smith): ");
            scanf("%s", booking.passengerName);
            printf("Current Destination/Route: %s\n", booking.destination);
            printf("Enter New Destination/Route (e.g., Chennai_to_Kolkata): ");
            scanf("%s", booking.destination);

            fseek(fp, recordPosition, SEEK_SET); 
            if (fwrite(&booking, sizeof(Booking), 1, fp) != 1) {
                perror("Error writing updated booking to file");
            } else {
                printf("\nBooking updated successfully!\n");
            }
            break; 
        }
    }

    if (!found) {
        printf("\nTicket with Number %d not found.\n", updateNumber);
    }

    if (ferror(fp)) {
        perror("Error reading file");
    }

    fclose(fp);
}

void cancelBooking() {
    FILE *fp, *tempFp;
    Booking booking;
    int cancelNumber, found = 0;

    fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        printf("\nNo bookings found or error opening file.\n");
        return;
    }

    tempFp = fopen("temp_bookings.dat", "wb");
    if (tempFp == NULL) {
        perror("Error creating temporary file");
        fclose(fp);
        return;
    }

    printf("\n--- Cancel Booking ---\n");
    printf("Enter Ticket Number of the booking to cancel: ");
    if (scanf("%d", &cancelNumber) != 1) {
        printf("Invalid Ticket Number input.\n");
        while (getchar() != '\n'); 
        fclose(fp);
        fclose(tempFp);
        remove("temp_bookings.dat"); 
        return;
    }

    while (fread(&booking, sizeof(Booking), 1, fp) == 1) {
        if (booking.ticketNumber == cancelNumber) {
            found = 1; 
            printf("Booking with Ticket Number %d found and scheduled for cancellation.\n", cancelNumber);
        } else {
            if (fwrite(&booking, sizeof(Booking), 1, tempFp) != 1) {
                perror("Error writing booking to temporary file");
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
        } else if (rename("temp_bookings.dat", FILENAME) != 0) {
            perror("Error renaming temporary file");
        } else {
            printf("\nBooking cancelled successfully!\n");
        }
    } else {
        printf("\nTicket with Number %d not found. No cancellation performed.\n", cancelNumber);
        remove("temp_bookings.dat"); 
    }
}