#include <stdio.h>

#define MAXSIZE 100  

void push(int stack[], int *top, int maxSize);
void pop(int stack[], int *top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int stack[MAXSIZE];
    int top = -1;
    int choice;

    do {
        printf("\n Stack Menu \n");
        printf("1. PUSH (Insert)\n");
        printf("2. POP (Remove)\n");
        printf("3. PEEK (View Top Element)\n");
        printf("4. DISPLAY (Show All Elements)\n");
        printf("5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                push(stack, &top, MAXSIZE);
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
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 5);

    return 0;
}


void push(int stack[], int *top, int maxSize) {
    int value;
    if (*top == maxSize - 1) {
        printf("Stack Overflow! Cannot insert more elements.\n");
        return;
    }

    printf("Enter value to push: ");
    scanf("%d", &value);

    (*top)++;              
    stack[*top] = value;   
    printf("%d pushed into the stack.\n", value);
}

void pop(int stack[], int *top) {
    if (*top == -1) {
        printf("Stack Underflow! No elements to pop.\n");
        return;
    }

    printf("%d popped from the stack.\n", stack[*top]);
    (*top)--; 
}


void peek(int stack[], int top) {
    if (top == -1) {
        printf("Stack is empty.\n");
    } else {
        printf("Top element: %d\n", stack[top]);
    }
}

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
