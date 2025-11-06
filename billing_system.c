#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store product details
struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
};

// Function prototypes
void addProduct();
void generateBill();
void viewProducts();

int main() {
    int choice;

    while (1) {
        printf("\n========= MINI SHOP BILLING SYSTEM =========\n");
        printf("1. Add New Product\n");
        printf("2. View All Products\n");
        printf("3. Generate Bill\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addProduct();
                break;
            case 2:
                viewProducts();
                break;
            case 3:
                generateBill();
                break;
            case 4:
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

// Function to add a new product to the file
void addProduct() {
    FILE *fp;
    struct Product p;
    fp = fopen("products.txt", "a");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter product ID: ");
    scanf("%d", &p.id);
    printf("Enter product name: ");
    getchar(); // clear input buffer
    gets(p.name);
    printf("Enter product price: ");
    scanf("%f", &p.price);
    printf("Enter product quantity: ");
    scanf("%d", &p.quantity);

    fwrite(&p, sizeof(struct Product), 1, fp);
    fclose(fp);

    printf("Product added successfully!\n");
}

// Function to display all products
void viewProducts() {
    FILE *fp;
    struct Product p;
    fp = fopen("products.txt", "r");

    if (fp == NULL) {
        printf("No products found!\n");
        return;
    }

    printf("\n%-10s %-20s %-10s %-10s\n", "ID", "Name", "Price", "Quantity");
    printf("-------------------------------------------------\n");

    while (fread(&p, sizeof(struct Product), 1, fp)) {
        printf("%-10d %-20s %-10.2f %-10d\n", p.id, p.name, p.price, p.quantity);
    }

    fclose(fp);
}

// Function to generate a bill
void generateBill() {
    FILE *fp;
    struct Product p;
    int id, qty;
    float total = 0;

    fp = fopen("products.txt", "r");

    if (fp == NULL) {
        printf("No products available!\n");
        return;
    }

    printf("\nEnter product ID to buy (0 to stop):\n");

    while (1) {
        printf("Product ID: ");
        scanf("%d", &id);
        if (id == 0)
            break;

        printf("Quantity: ");
        scanf("%d", &qty);

        rewind(fp); // go back to start of file
        int found = 0;

        while (fread(&p, sizeof(struct Product), 1, fp)) {
            if (p.id == id) {
                if (qty <= p.quantity) {
                    float cost = p.price * qty;
                    total += cost;
                    printf("Added %s - Rs.%.2f\n", p.name, cost);
                } else {
                    printf("Insufficient stock for %s!\n", p.name);
                }
                found = 1;
                break;
            }
        }

        if (!found)
            printf("Product not found!\n");
    }

    printf("\n---------------------------------------------\n");
    printf("Total Bill Amount: Rs. %.2f\n", total);
    printf("---------------------------------------------\n");

    fclose(fp);
}
