#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MESSAGE_SIZE 1000

void reverseString(char message[]);
void encodeMessage(char message[]);
void decodeMessage(char message[]);
void bitToggle(char message[]);

int main() {
    int choice;
    char message[MAX_MESSAGE_SIZE];

    do {
        printf("\n--- Message Encoding Utility ---\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); 
            choice = 0;
        } else {
            while (getchar() != '\n');
        }

        switch (choice) {
            case 1:
                printf("Enter the plain message to ENCODE (max %d chars): \n", MAX_MESSAGE_SIZE - 1);
                fgets(message, MAX_MESSAGE_SIZE, stdin);
                message[strcspn(message, "\n")] = 0; 
                
                encodeMessage(message);
                printf("\n--- Encoded Message ---\n");
                printf("Result: %s\n", message);
                printf("-----------------------\n");
                break;
                
            case 2:
                printf("Enter the coded message to DECODE (max %d chars): \n", MAX_MESSAGE_SIZE - 1);
                fgets(message, MAX_MESSAGE_SIZE, stdin);
                message[strcspn(message, "\n")] = 0; 

                decodeMessage(message);
                printf("\n--- Decoded Message ---\n");
                printf("Result: %s\n", message);
                printf("-----------------------\n");
                break;
                
            case 3:
                printf("Exiting program. Goodbye!\n");
                exit(0);
                
            default:
                printf("Invalid choice. Please enter 1, 2, or 3.\n");
        }
    } while (1);

    return 0;
}

void reverseString(char message[]) {
    int length = strlen(message);
    int i, j;
    char temp;

    for (i = 0, j = length - 1; i < j; i++, j--) {
        temp = message[i];
        message[i] = message[j];
        message[j] = temp;
    }
}

void bitToggle(char message[]) {
    const int MASK = (1 << 1) | (1 << 4);

    for (int i = 0; message[i] != '\0'; i++) {
        message[i] = message[i] ^ MASK;
    }
}

void encodeMessage(char message[]) {
    reverseString(message);
    bitToggle(message);
}

void decodeMessage(char message[]) {
    bitToggle(message);
    reverseString(message);
}