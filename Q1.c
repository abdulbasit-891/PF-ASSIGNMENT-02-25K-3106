#include <stdio.h>
#include <string.h>

 #define MAX_BOOKS 100

void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount);
void processSale(int isbns[], int quantities[], int bookCount);
void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount);

int findBookIndex(int isbns[], int bookCount, int isbn);

int main() {
    int isbns[MAX_BOOKS];
    char titles[MAX_BOOKS][50];
    float prices[MAX_BOOKS];
    int quantities[MAX_BOOKS];
    int bookCount = 0;
    int choice;

    do {
        printf("\nLiberty Books Inventory Menu\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addNewBook(isbns, titles, prices, quantities, &bookCount);
                break;
            case 2:
                processSale(isbns, quantities, bookCount);
                break;
            case 3:
                generateLowStockReport(isbns, titles, prices, quantities, bookCount);
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount) {
    if (*bookCount >= MAX_BOOKS) {
        printf("Inventory full! Cannot add more books.\n");
        return;
    }

    int isbn;
    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    if (findBookIndex(isbns, *bookCount, isbn) != -1) {
        printf("Error: A book with this ISBN already exists!\n");
        return;
    }

    isbns[*bookCount] = isbn;

    printf("Enter Book Title: ");
    getchar(); 
    fgets(titles[*bookCount], 50, stdin);
    titles[*bookCount][strcspn(titles[*bookCount], "\n")] = '\0'; 

    printf("Enter Price: ");
    scanf("%f", &prices[*bookCount]);

    printf("Enter Quantity: ");
    scanf("%d", &quantities[*bookCount]);

    (*bookCount)++;

    printf("Book added successfully!\n");
}

void processSale(int isbns[], int quantities[], int bookCount) {
    if (bookCount == 0) {
        printf("No books in inventory.\n");
        return;
    }

    int isbn, qtySold;
    printf("Enter ISBN for sale: ");
    scanf("%d", &isbn);

    int index = findBookIndex(isbns, bookCount, isbn);
    if (index == -1) {
        printf("Book not found!\n");
        return;
    }

    printf("Enter number of copies sold: ");
    scanf("%d", &qtySold);

    if (qtySold <= 0) {
        printf("Invalid quantity!\n");
        return;
    }

    if (quantities[index] < qtySold) {
        printf("Error: Not enough stock! Only %d copies available.\n", quantities[index]);
    } else {
        quantities[index] -= qtySold;
        printf("Sale processed successfully. Remaining stock: %d\n", quantities[index]);
    }
}

void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount) {
    int i,found = 0;
    printf("\n Low Stock Report (Qty < 5)\n");
    for (i = 0; i < bookCount; i++) {
        if (quantities[i] < 5) {
            printf("ISBN: %d | Title: %s | Price: %.2f | Quantity: %d\n",
                   isbns[i], titles[i], prices[i], quantities[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("All books are sufficiently stocked.\n");
    }
}

int findBookIndex(int isbns[], int bookCount, int isbn) {
	int i;
    for (i = 0; i < bookCount; i++) {
        if (isbns[i] == isbn)
            return i;
    }
    return -1;
}
