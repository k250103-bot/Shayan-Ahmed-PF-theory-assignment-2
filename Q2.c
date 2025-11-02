#include <stdio.h>

#define MAX_PRODUCTS 4
#define MAX_CART 10

void getCustomerInfo(char name[], char cnic[]);
void displayInventory(int codes[], int qty[], int price[], int n);
void addToCart(int codes[], int qty[], int price[], int n, int cartCodes[], int cartQty[], int *cartCount);
void updateInventory(int codes[], int qty[], int n, int code, int q);
void displayTotalBill(int codes[], int price[], int cartCodes[], int cartQty[], int cartCount);
void showInvoice(char name[], char cnic[], int codes[], int price[], int cartCodes[], int cartQty[], int cartCount);

int main() {
    int codes[MAX_PRODUCTS] = {1, 2, 3, 4};
    int qty[MAX_PRODUCTS] = {50, 10, 20, 8};
    int price[MAX_PRODUCTS] = {100, 200, 300, 150};
    
    int cartCodes[MAX_CART], cartQty[MAX_CART];
    int cartCount = 0;
    
    char name[50], cnic[25];
    int choice;
    
    do {
        printf("\n===== Supermarket Menu =====\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        if(choice == 1)
            getCustomerInfo(name, cnic);
        else if(choice == 2)
            displayInventory(codes, qty, price, MAX_PRODUCTS);
        else if(choice == 3)
            addToCart(codes, qty, price, MAX_PRODUCTS, cartCodes, cartQty, &cartCount);
        else if(choice == 4)
            displayTotalBill(codes, price, cartCodes, cartQty, cartCount);
        else if(choice == 5)
            showInvoice(name, cnic, codes, price, cartCodes, cartQty, cartCount);
        else if(choice == 6)
            printf("Exiting system...\n");
        else
            printf("Invalid choice!\n");
            
    } while(choice != 6);
    
    return 0;
}


void getCustomerInfo(char name[], char cnic[]) {
    int i;
    char temp;
    
    printf("Enter customer name: ");
    scanf("%c", &temp); 
    for(i=0; i<49; i++) {
        name[i] = getchar();
        if(name[i] == '\n') break;
    }
    name[i] = '\0';
    
    printf("Enter CNIC: ");
    for(i=0; i<24; i++) {
        cnic[i] = getchar();
        if(cnic[i] == '\n') break;
    }
    cnic[i] = '\0';
}

void displayInventory(int codes[], int qty[], int price[], int n) {
    int i;
    printf("\nCode\tQty\tPrice\n");
    for(i=0; i<n; i++) {
        printf("%03d\t%d\t%d\n", codes[i], qty[i], price[i]);
    }
}

void addToCart(int codes[], int qty[], int price[], int n, int cartCodes[], int cartQty[], int *cartCount) {
    int code, q, i, found = 0;
    printf("Enter product code: ");
    scanf("%d", &code);
    printf("Enter quantity: ");
    scanf("%d", &q);
    
    for(i=0; i<n; i++) {
        if(codes[i] == code) {
            found = 1;
            if(qty[i] >= q) {
                cartCodes[*cartCount] = code;
                cartQty[*cartCount] = q;
                (*cartCount)++;
                updateInventory(codes, qty, n, code, q);
                printf("Item added to cart!\n");
            } else {
                printf("Not enough stock!\n");
            }
            break;
        }
    }
    if(!found)
        printf("Invalid product code!\n");
}

void updateInventory(int codes[], int qty[], int n, int code, int q) {
    int i;
    for(i=0; i<n; i++) {
        if(codes[i] == code) {
            qty[i] -= q;
            break;
        }
    }
}

void displayTotalBill(int codes[], int price[], int cartCodes[], int cartQty[], int cartCount) {
    int i, j;
    float total = 0;
    
    for(i=0; i<cartCount; i++) {
        for(j=0; j<MAX_PRODUCTS; j++) {
            if(codes[j] == cartCodes[i]) {
                total += cartQty[i] * price[j];
            }
        }
    }
    printf("Total bill (without discount): %.2f\n", total);
    
    char promo[10], correctPromo[10] = {'E','i','d','2','0','2','5','\0'};
    int k, same = 1;
    
    printf("Enter promo code (if any): ");
    scanf("%s", promo);
    
    for(k=0; promo[k]!='\0' || correctPromo[k]!='\0'; k++) {
        if(promo[k] != correctPromo[k]) {
            same = 0;
            break;
        }
    }
    if(same == 1) {
        printf("Promo applied! 25%% off\n");
        total = total * 0.75;
    }
    
    printf("Final total: %.2f\n", total);
}

void showInvoice(char name[], char cnic[], int codes[], int price[], int cartCodes[], int cartQty[], int cartCount) {
    int i, j;
    float total = 0;
    printf("\n----- INVOICE -----\n");
    printf("Customer Name: %s\n", name);
    printf("CNIC: %s\n", cnic);
    
    printf("\nItems purchased:\n");
    for(i=0; i<cartCount; i++) {
        for(j=0; j<MAX_PRODUCTS; j++) {
            if(cartCodes[i] == codes[j]) {
                printf("Code %03d x %d = %d\n", codes[j], cartQty[i], cartQty[i] * price[j]);
                total += cartQty[i] * price[j];
            }
        }
    }
    printf("Total (without discount): %.2f\n", total);
}
