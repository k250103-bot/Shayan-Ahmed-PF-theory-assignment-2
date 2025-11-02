#include <stdio.h>

#define MAX_SIZE 5

int stack[MAX_SIZE];
int top = -1;

void push(int stack[], int *top, int maxSize);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int choice;

    do {
        printf("\n--- Stack Operations Menu ---\n");
        printf("1. PUSH (Insert element)\n");
        printf("2. POP (Remove top element)\n");
        printf("3. PEEK (Display top element)\n");
        printf("4. DISPLAY (Show all elements)\n");
        printf("5. EXIT (Terminate program)\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                push(stack, &top, MAX_SIZE);
                break;
            case 2:
                pop(stack, &top);
                break;
            case 3:
                peek(stack, top);
                break;
            case 4:
                display(stack, top);
                break;
            case 5:
                printf("Exiting program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    } while (choice != 5);

    return 0;
}

void push(int stack[], int *top_ptr, int maxSize) {
    int element;

    if (*top_ptr == maxSize - 1) {
        printf("\nStack Overflow! Cannot push element. The stack is full.\n");
        return;
    }

    printf("Enter the element to push: ");
    scanf("%d", &element);

    (*top_ptr)++;
    stack[*top_ptr] = element;
    printf("Element %d pushed to the stack.\n", element);
}

void pop(int stack[], int *top_ptr) {
    if (*top_ptr == -1) {
        printf("\nStack Underflow! Cannot pop element. The stack is empty.\n");
        return;
    }

    int popped_element = stack[*top_ptr];

    (*top_ptr)--;
    printf("Element %d popped from the stack.\n", popped_element);
}

void peek(int stack[], int top) {
    if (top == -1) {
        printf("\nStack is empty. Cannot peek.\n");
        return;
    }

    printf("The top element is: %d\n", stack[top]);
}

void display(int stack[], int top) {
    if (top == -1) {
        printf("\nStack is empty. Nothing to display.\n");
        return;
    }

    printf("\n--- Current Stack Elements (Top to Bottom) ---\n");
    for (int i = top; i >= 0; i--) {
        if (i == top) {
             printf("| %4d | <-- TOP\n", stack[i]);
        } else {
             printf("| %4d |\n", stack[i]);
        }
    }
    printf("------------\n");
}