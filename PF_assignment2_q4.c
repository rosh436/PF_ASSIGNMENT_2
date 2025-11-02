#include <stdio.h>

#define MAX 100   // Maximum size of the stack

void push(int stack[], int *top, int maxSize);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int stack[MAX];
    int top = -1;       // Empty stack (no elements)
    int choice;

    printf("   Stack Implementation Using Arrays    \n");

    while (1) {
        printf("\n   Menu   \n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. PEEK\n");
        printf("4. DISPLAY\n");
        printf("5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                push(stack, &top, MAX);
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
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

// PUSH Operation: Add an element to the top of the stack
void push(int stack[], int *top, int maxSize) {
    if (*top == maxSize - 1) {
        printf("Stack Overflow! Cannot push more elements.\n");
        return;
    }

    int value;
    printf("Enter value to push: ");
    scanf("%d", &value);

    (*top)++;
    stack[*top] = value;

    printf("%d pushed onto the stack.\n", value);
}

// POP Operation: Remove the top element from the stack
void pop(int stack[], int *top) {
    if (*top == -1) {
        printf("Stack Underflow! No elements to pop.\n");
        return;
    }

    int poppedValue = stack[*top];
    (*top)--;

    printf("%d popped from the stack.\n", poppedValue);
}

// PEEK Operation: Display the top element without removing it
void peek(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty. Nothing to peek.\n");
        return;
    }

    printf("Top element is: %d\n", stack[top]);
}

// DISPLAY Operation: Show all elements in the stack
void display(int stack[], int top) {
	int i;
    if (top == -1) {
        printf("Stack is empty.\n");
        return;
    }

    printf("Stack elements (top to bottom):\n");
    for (i = top; i >= 0; i--) {
        printf("%d\n", stack[i]);
    }
}

