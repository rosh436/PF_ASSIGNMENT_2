#include <stdio.h>
#include <string.h>
void displayInventory(int prodCode[], int quantity[], float price[], int prodCount);
void customerInformation(char customerName[][50], int CNIC[]);
void addItem(int cartCode[], int cartQty[], float cartPrice[], int *cartCount, int prodCode[], int quantity[], float price[], int prodCount);
void updateInventory(int prodCode[], int quantity[], int prodCount, int code, int qty);
float displayBill(int cartCode[], int cartQty[], float cartPrice[], int cartCount);
void showInvoice(char customerName[][50], int CNIC[], int cartCode[], int cartQty[], float cartPrice[], int cartCount, float totalBill, int discountApplied);

int main() {
    char customerName[50][50];
    int CNIC[50];
    int prodCode[4] = {1, 2, 3, 4};
    int quantity[4] = {50, 10, 20, 8};
    float price[4] = {100, 200, 300, 150};

    int cartCode[50];
    int cartQty[50];
    float cartPrice[50];
    int cartCount = 0;

    int choice;
    int custIndex = 0;
    float totalBill = 0.0;
    int discountApplied = 0;

    printf("   Welcome to XYZ Supermarket    \n");

    while (1) {
        printf("\n       MENU       \n");
        printf("1. Customer information\n");
        printf("2. Display inventory\n");
        printf("3. Add item to cart\n");
        printf("4. Display total bill\n");
        printf("5. Show invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            customerInformation(customerName, CNIC);
            custIndex++;
            break;

        case 2:
            displayInventory(prodCode, quantity, price, 4);
            break;

        case 3:
            addItem(cartCode, cartQty, cartPrice, &cartCount, prodCode, quantity, price, 4);
            break;

        case 4:
            totalBill = displayBill(cartCode, cartQty, cartPrice, cartCount);
            printf("\nWe are offering a promocode of Eid2025. Do you have the voucher? (Y/N): ");
            char ans;
            scanf(" %c", &ans);
            if (ans == 'Y' || ans == 'y') {
                totalBill *= 0.75;
                discountApplied = 1;
            }
            printf("Final Total Bill: %.2f\n", totalBill);
            break;

        case 5:
            showInvoice(customerName, CNIC, cartCode, cartQty, cartPrice, cartCount, totalBill, discountApplied);
            break;

        case 6:
            printf("Exiting Program. Thank you!\n");
            return 0;

        default:
            printf("Invalid option. Try again.\n");
            break;
        }
    }

    return 0;
}

void customerInformation(char customerName[][50], int CNIC[]) {
    static int index = 0;
    printf("Enter your name: ");
    scanf(" %[^\n]", customerName[index]);
    printf("Enter your CNIC number: ");
    scanf("%d", &CNIC[index]);
    printf("Customer info saved successfully.\n");
    index++;
}

void displayInventory(int prodCode[], int quantity[], float price[], int prodCount) {
	int j;
    printf("\n--- Inventory ---\n");
    printf("Code\tQuantity\tPrice\n");
    for (j = 0; j < prodCount; j++) {
        printf("%03d\t%d\t\t%.2f\n", prodCode[j], quantity[j], price[j]);
    }
}

void addItem(int cartCode[], int cartQty[], float cartPrice[], int *cartCount,
             int prodCode[], int quantity[], float price[], int prodCount) {
    int code, qty, found = 0, i;
    printf("Enter product code to add: ");
    scanf("%d", &code);
    printf("Enter quantity: ");
    scanf("%d", &qty);

    for (i = 0; i < prodCount; i++) {
        if (prodCode[i] == code) {
            found = 1;
            if (qty <= quantity[i]) {
                cartCode[*cartCount] = code;
                cartQty[*cartCount] = qty;
                cartPrice[*cartCount] = price[i];
                (*cartCount)++;

                quantity[i] -= qty;
                printf("Item added to cart successfully. Inventory updated.\n");
            } else {
                printf("Not enough stock available! Only %d left.\n", quantity[i]);
            }
            break;
        }
    }

    if (!found)
        printf("Invalid product code.\n");
}

float displayBill(int cartCode[], int cartQty[], float cartPrice[], int cartCount) {
    float totalBill = 0.0;
    int j;
    if (cartCount == 0) {
        printf("No items in cart.\n");
        return 0.0;
    }

    printf("\n   Cart Summary   \n");
    printf("Code\tQty\tPrice\tSubtotal\n");
    for (j = 0; j < cartCount; j++) {
        float subtotal = cartPrice[j] * cartQty[j];
        printf("%03d\t%d\t%.2f\t%.2f\n", cartCode[j], cartQty[j], cartPrice[j], subtotal);
        totalBill += subtotal;
    }

    printf("\nTotal before discount: %.2f\n", totalBill);
    return totalBill;
}

void showInvoice(char customerName[][50], int CNIC[], int cartCode[], int cartQty[], float cartPrice[],int cartCount, float totalBill, int discountApplied) {
                 	int i;
    if (cartCount == 0) {
        printf("No products purchased. No invoice to display.\n");
        return;
    }

    printf("\n======= INVOICE =======\n");
    printf("Customer: %s\n", customerName[0]);
    printf("CNIC: %d\n", CNIC[0]);
    printf("Code\tQty\tPrice\tSubtotal\n");

    for (i = 0; i < cartCount; i++) {
        float subtotal = cartPrice[i] * cartQty[i];
        printf("%03d\t%d\t%.2f\t%.2f\n", cartCode[i], cartQty[i], cartPrice[i], subtotal);
    }

    if (discountApplied)
    printf("\nDiscount Applied (Eid2025 - 25%% OFF)\n");
    printf("Final Total: %.2f\n", totalBill);
    printf("\n");
}

