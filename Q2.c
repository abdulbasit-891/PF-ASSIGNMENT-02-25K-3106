#include <stdio.h>
#include <string.h>

struct Product {
    int code;
    int quantity;
    float price;
};

struct Customer {
    char name[50];
    char cnic[20];
};
void getCustomerInfo(struct Customer *c);
void displayInventory(struct Product products[], int size);
void addToCart(struct Product products[], int size, float *total);
void displayTotalBill(float total);
void showInvoice(struct Customer c, float total);
void updateInventory(struct Product products[], int size, int code, int qty);

int main() {
    struct Product products[4] = {
        {1, 50, 100},
        {2, 10, 200},
        {3, 20, 300},
        {4, 8, 150}
    };
    
    struct Customer customer;
    int choice;
    float totalBill = 0.0;
    int isCustomerInfoEntered = 0;

    do {
        printf("\n SUPERMARKET MENU \n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                getCustomerInfo(&customer);
                isCustomerInfoEntered = 1;
                break;

            case 2:
                displayInventory(products, 4);
                break;

            case 3:
                if (!isCustomerInfoEntered) {
                    printf("\nPlease enter customer information first!\n");
                } else {
                    addToCart(products, 4, &totalBill);
                }
                break;

            case 4:
                displayTotalBill(totalBill);
                break;

            case 5:
                if (!isCustomerInfoEntered) {
                    printf("\nPlease enter customer information first!\n");
                } else {
                    showInvoice(customer, totalBill);
                }
                break;

            case 6:
                printf("\nExiting system... Thank you for visiting!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void getCustomerInfo(struct Customer *c) {
    printf("\nEnter Customer Name: ");
    scanf(" %[^\n]", c->name);
    printf("Enter CNIC Number: ");
    scanf(" %[^\n]", c->cnic);
}

void displayInventory(struct Product products[], int size) {
	int i;
    printf("\n%-10s %-15s %-10s\n", "Code", "Quantity", "Price");
    printf("------------------------------------\n");
    for (i = 0; i < size; i++) {
        printf("%-10d %-15d %-10.2f\n", products[i].code, products[i].quantity, products[i].price);
    }
}

void addToCart(struct Product products[], int size, float *total) {
    int i,code, qty, found = 0;
    printf("\nEnter product code to purchase: ");
    scanf("%d", &code);
    printf("Enter quantity: ");
    scanf("%d", &qty);

    for (i = 0; i < size; i++) {
        if (products[i].code == code) {
            found = 1;
            if (qty <= products[i].quantity) {
                *total += qty * products[i].price;
                products[i].quantity -= qty;
                printf("\n%d item(s) added to cart successfully.\n", qty);
            } else {
                printf("\nInsufficient stock! Only %d items available.\n", products[i].quantity);
            }
            break;
        }
    }

    if (!found)
        printf("\nProduct not found!\n");
}

void displayTotalBill(float total) {
    char code[20];
    float discountedTotal = total;

    if (total == 0) {
        printf("\nYour cart is empty!\n");
        return;
    }
    printf("\nYour current total bill is: %.2f\n", total);
    printf("Do you have a promocode? (Enter 'Eid2025' if yes): ");
    scanf(" %s", code);

    if (strcmp(code, "Eid2025") == 0) {
        discountedTotal = total * 0.75;  
        printf("\nPromocode applied! You got a 25%% discount.\n");
    } else {
        printf("\nInvalid or no promocode applied.\n");
    }
    printf("Total after discount: %.2f\n", discountedTotal);
}
void showInvoice(struct Customer c, float total) {
    printf("\n CUSTOMER INVOICE \n");
    printf("Customer Name: %s\n", c.name);
    printf("CNIC: %s\n", c.cnic);
    printf("Total Bill (without discount): %.2f\n", total);
    printf("Total Bill (with discount 25%%): %.2f\n", total * 0.75);
}
