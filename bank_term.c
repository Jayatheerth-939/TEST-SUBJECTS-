#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "inventory.dat"

// Define the structure for an inventory item
typedef struct
{
    int itemID;
    char itemName[50];
    float price;
    int quantity; // Quantity in stock
} Item;

// Function Prototypes
void login();
void mainMenu();
void addItem();
void viewAllItems();
void searchItem();
void updateItem();
void deleteItem();
void generateBill();

int main()
{
    login();
    return 0;
}

// --- Login System ---
void login()
{
    char username[20];
    char password[20];
    int attempts = 0;
    const char correctUsername[] = "admin";
    const char correctPassword[] = "1234";

    while (attempts < 3)
    {
        printf("--- System Login ---\n");
        printf("Username: ");
        scanf("%s", username);
        printf("Password: ");
        scanf("%s", password);

        if (strcmp(username, correctUsername) == 0 && strcmp(password, correctPassword) == 0)
        {
            printf("\nLogin Successful! Access Granted.\n");
            mainMenu();
            return;
        }
        else
        {
            attempts++;
            printf("\nInvalid credentials. Attempt %d of 3.\n\n", attempts);
        }
    }
    printf("\nToo many failed login attempts. Exiting program.\n");
    exit(0);
}

// --- Main Menu ---
void mainMenu()
{
    int choice;
    do
    {
        printf("\n\n--- Billing & Inventory Management ---\n");
        printf("1. Add Item\n");
        printf("2. View All Items\n");
        printf("3. Search Item\n");
        printf("4. Update Item\n");
        printf("5. Delete Item\n");
        printf("6. Generate Bill\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {

            while (getchar() != '\n')
                ;
            choice = 0;
        }

        switch (choice)
        {
        case 1:
            addItem();
            break;
        case 2:
            viewAllItems();
            break;
        case 3:
            searchItem();
            break;
        case 4:
            updateItem();
            break;
        case 5:
            deleteItem();
            break;
        case 6:
            generateBill();
            break;
        case 7:
            printf("\nExiting the system. Goodbye!\n");
            break;
        default:
            printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice != 7);
}

// --- Inventory Functions ---

void addItem()
{
    FILE *fp;
    Item newItem;

    fp = fopen(FILENAME, "ab");
    if (fp == NULL)
    {
        perror("Error opening file for writing");
        return;
    }

    printf("\n--- Add New Item ---\n");
    printf("Enter Item ID: ");
    if (scanf("%d", &newItem.itemID) != 1)
    {
        printf("Invalid ID input.\n");
        while (getchar() != '\n')
            ;
        fclose(fp);
        return;
    }
    printf("Enter Item Name (e.g., Pen_Drive): ");
    scanf("%s", newItem.itemName);
    printf("Enter Price (e.g., 150.50): ");
    if (scanf("%f", &newItem.price) != 1 || newItem.price < 0)
    {
        printf("Invalid Price input.\n");
        while (getchar() != '\n')
            ;
        fclose(fp);
        return;
    }
    printf("Enter Quantity in Stock: ");
    if (scanf("%d", &newItem.quantity) != 1 || newItem.quantity < 0)
    {
        printf("Invalid Quantity input.\n");
        while (getchar() != '\n')
            ;
        fclose(fp);
        return;
    }

    if (fwrite(&newItem, sizeof(Item), 1, fp) != 1)
    {
        perror("Error writing item to file");
    }
    else
    {
        printf("\nItem '%s' added successfully!\n", newItem.itemName);
    }

    fclose(fp);
}

void viewAllItems()
{
    FILE *fp;
    Item item;

    fp = fopen(FILENAME, "rb");
    if (fp == NULL)
    {
        printf("\nNo items in inventory or error opening file.\n");
        return;
    }

    printf("\n--- Current Inventory ---\n");
    printf("| %-8s | %-25s | %-10s | %-10s |\n", "ID", "Name", "Price (Rs.)", "Quantity");
    printf("------------------------------------------------------------\n");

    while (fread(&item, sizeof(Item), 1, fp) == 1)
    {
        printf("| %-8d | %-25s | %-10.2f | %-10d |\n", item.itemID, item.itemName, item.price, item.quantity);
    }
    printf("------------------------------------------------------------\n");

    if (ferror(fp))
    {
        perror("Error reading file");
    }

    fclose(fp);
}

void searchItem()
{
    FILE *fp;
    Item item;
    int searchId, found = 0;

    fp = fopen(FILENAME, "rb");
    if (fp == NULL)
    {
        printf("\nNo inventory found or error opening file.\n");
        return;
    }

    printf("\n--- Search Item ---\n");
    printf("Enter Item ID to search: ");
    if (scanf("%d", &searchId) != 1)
    {
        printf("Invalid ID input.\n");
        while (getchar() != '\n')
            ;
        fclose(fp);
        return;
    }

    while (fread(&item, sizeof(Item), 1, fp) == 1)
    {
        if (item.itemID == searchId)
        {
            printf("\nItem Found:\n");
            printf("ID: %d\n", item.itemID);
            printf("Name: %s\n", item.itemName);
            printf("Price: %.2f Rs.\n", item.price);
            printf("Quantity in Stock: %d\n", item.quantity);
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nItem with ID %d not found.\n", searchId);
    }

    if (ferror(fp))
    {
        perror("Error reading file");
    }

    fclose(fp);
}

void updateItem()
{
    FILE *fp;
    Item item;
    int updateId, found = 0;
    long recordPosition;
    float newPrice;
    int newQuantity;

    fp = fopen(FILENAME, "r+b");
    if (fp == NULL)
    {
        printf("\nNo inventory found or error opening file.\n");
        return;
    }

    printf("\n--- Update Item ---\n");
    printf("Enter Item ID of the item to update: ");
    if (scanf("%d", &updateId) != 1)
    {
        printf("Invalid ID input.\n");
        while (getchar() != '\n')
            ;
        fclose(fp);
        return;
    }

    while (fread(&item, sizeof(Item), 1, fp) == 1)
    {
        if (item.itemID == updateId)
        {
            found = 1;
            recordPosition = ftell(fp) - sizeof(Item);

            printf("\nItem Found: %s. Enter New Details:\n", item.itemName);

            printf("Current Price: %.2f Rs. | Enter New Price: ", item.price);
            if (scanf("%f", &newPrice) != 1 || newPrice < 0)
            {
                printf("Invalid Price input. Update failed.\n");
                while (getchar() != '\n')
                    ;
                fclose(fp);
                return;
            }
            item.price = newPrice;

            printf("Current Quantity: %d | Enter New Quantity: ", item.quantity);
            if (scanf("%d", &newQuantity) != 1 || newQuantity < 0)
            {
                printf("Invalid Quantity input. Update failed.\n");
                while (getchar() != '\n')
                    ;
                fclose(fp);
                return;
            }
            item.quantity = newQuantity;

            fseek(fp, recordPosition, SEEK_SET);
            if (fwrite(&item, sizeof(Item), 1, fp) != 1)
            {
                perror("Error writing updated item to file");
            }
            else
            {
                printf("\nItem updated successfully!\n");
            }
            break;
        }
    }

    if (!found)
    {
        printf("\nItem with ID %d not found.\n", updateId);
    }

    if (ferror(fp))
    {
        perror("Error reading file");
    }

    fclose(fp);
}

void deleteItem()
{
    FILE *fp, *tempFp;
    Item item;
    int deleteId, found = 0;

    fp = fopen(FILENAME, "rb");
    if (fp == NULL)
    {
        printf("\nNo inventory found or error opening file.\n");
        return;
    }

    tempFp = fopen("temp_inventory.dat", "wb");
    if (tempFp == NULL)
    {
        perror("Error creating temporary file");
        fclose(fp);
        return;
    }

    printf("\n--- Delete Item ---\n");
    printf("Enter Item ID of the item to delete: ");
    if (scanf("%d", &deleteId) != 1)
    {
        printf("Invalid ID input.\n");
        while (getchar() != '\n')
            ;
        fclose(fp);
        fclose(tempFp);
        remove("temp_inventory.dat");
        return;
    }

    while (fread(&item, sizeof(Item), 1, fp) == 1)
    {
        if (item.itemID == deleteId)
        {
            found = 1;
            printf("Item '%s' (ID: %d) found and scheduled for deletion.\n", item.itemName, deleteId);
        }
        else
        {
            if (fwrite(&item, sizeof(Item), 1, tempFp) != 1)
            {
                perror("Error writing item to temporary file");
                found = 0;
                break;
            }
        }
    }

    if (ferror(fp))
    {
        perror("Error reading source file");
    }

    fclose(fp);
    fclose(tempFp);

    if (found == 1)
    {
        if (remove(FILENAME) != 0)
        {
            perror("Error deleting original file");
        }
        else if (rename("temp_inventory.dat", FILENAME) != 0)
        {
            perror("Error renaming temporary file");
        }
        else
        {
            printf("\nItem deleted successfully!\n");
        }
    }
    else
    {
        printf("\nItem with ID %d not found. No deletion performed.\n", deleteId);
        remove("temp_inventory.dat");
    }
}

// --- Billing Function ---

void generateBill()
{
    FILE *fp;
    Item item;
    int billItemID, billQuantity;
    float totalAmount = 0.0;
    int itemFound = 0;
    long recordPosition;

    fp = fopen(FILENAME, "r+b");
    if (fp == NULL)
    {
        printf("\nNo inventory found or error opening file.\n");
        return;
    }

    printf("\n--- Generate Bill ---\n");
    printf("Enter Item ID to purchase: ");
    if (scanf("%d", &billItemID) != 1)
    {
        printf("Invalid Item ID input.\n");
        while (getchar() != '\n')
            ;
        fclose(fp);
        return;
    }

    // 1. Search for the item
    while (fread(&item, sizeof(Item), 1, fp) == 1)
    {
        if (item.itemID == billItemID)
        {
            itemFound = 1;
            recordPosition = ftell(fp) - sizeof(Item);
            break;
        }
    }

    if (!itemFound)
    {
        printf("Item with ID %d not found in inventory.\n", billItemID);
        fclose(fp);
        return;
    }

    printf("Item: %s | Price: %.2f Rs. | Stock: %d\n", item.itemName, item.price, item.quantity);

    // 2. Get quantity for bill
    printf("Enter Quantity to purchase: ");
    if (scanf("%d", &billQuantity) != 1 || billQuantity <= 0)
    {
        printf("Invalid purchase quantity.\n");
        while (getchar() != '\n')
            ;
        fclose(fp);
        return;
    }

    // 3. Check stock
    if (billQuantity > item.quantity)
    {
        printf("\nError: Insufficient stock. Only %d units available.\n", item.quantity);
        fclose(fp);
        return;
    }

    // 4. Calculate total
    totalAmount = item.price * billQuantity;

    // 5. Update inventory (deduct stock)
    item.quantity -= billQuantity;
    fseek(fp, recordPosition, SEEK_SET);
    if (fwrite(&item, sizeof(Item), 1, fp) != 1)
    {
        perror("Error updating inventory after billing");
        totalAmount = 0;
    }
    else
    {
        printf("\n--- Final Bill ---\n");
        printf("Item: %s\n", item.itemName);
        printf("Quantity: %d\n", billQuantity);
        printf("Unit Price: %.2f Rs.\n", item.price);
        printf("----------------------\n");
        printf("Total Amount: %.2f Rs.\n", totalAmount);
        printf("----------------------\n");
        printf("Inventory stock for %s updated. Remaining stock: %d\n", item.itemName, item.quantity);
    }

    fclose(fp);
}