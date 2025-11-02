#include <stdio.h>

void add_details(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount) {
    int newISBN;
    char newTitle[50];
    float newPrice;
    int newQuantity;

    printf("Enter ISBN: ");
    scanf("%d", &newISBN);

    for (int i = 0; i < *bookCount; i++) {
        if (isbns[i] == newISBN) {
            printf("Error: Book with this ISBN already exists!\n");
            return; 
        }
    }

    printf("Enter Title: ");
    scanf(" %[^\n]", newTitle); 

    printf("Enter Price: ");
    scanf("%f", &newPrice);

    printf("Enter Quantity: ");
    scanf("%d", &newQuantity);

    isbns[*bookCount] = newISBN;

    int j = 0;
    while (newTitle[j] != '\0') {
        titles[*bookCount][j] = newTitle[j];
        j++;
    }
    titles[*bookCount][j] = '\0';

    prices[*bookCount] = newPrice;
    quantities[*bookCount] = newQuantity;

    (*bookCount)++; 

    printf("Book added successfully!\n\n");
}

void sales(int isbns[], int quantities[], int *bookCount){
    int i, sold_isbn, num_copies;
    int found = 0;  

    printf("Enter the ISBN: ");
    scanf("%d", &sold_isbn);

    printf("Enter number of copies sold: ");
    scanf("%d", &num_copies);

    for (i = 0; i < *bookCount; i++){
        if (isbns[i] == sold_isbn){
            found = 1;
            if (quantities[i] == 0){
                printf("Out of stock!\n");
            }
            else if (num_copies > quantities[i]){
                printf("Not enough copies available. Only %d copies in stock.\n", quantities[i]);
            }
            else {
                quantities[i] -= num_copies;
                printf("Updated! Remaining copies: %d\n", quantities[i]);
            }
            break; 
        }
    }

    if (!found){
        printf("Book with ISBN %d not found!\n", sold_isbn);
    }
}
void report(int isbns[], int quantities[], char titles[][50], int*bookCount){
    int i;
    for (i=0; i<*bookCount; i++){
        if (quantities[i] < 5){
            printf(" %s with isbn %d are only %d remaining\n", titles[i],isbns[i],quantities[i]);
        }
    }
}

int main() {
    int isbns[100];
    char titles[100][50];
    float prices[100];
    int quantities[100];
    int choice;
    int bookCount = 0; 

    while (1) {  
        printf("\nMain Menu\n");
        printf("1- Add new book\n");
        printf("2- Process a sale\n");
        printf("3- Generate a Low stock report\n");
        printf("4- Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_details(isbns, titles, prices, quantities, &bookCount);
                break;

            case 2:
                sales(isbns, quantities, &bookCount);
                break;

            case 3:
                report(isbns,quantities,titles,&bookCount);
                break;

            case 4:
                printf("Exiting program. Goodbye!\n");
                return 0;  

            default:
                printf("Invalid choice! Try again.\n");
                break;
        }
    }
}
