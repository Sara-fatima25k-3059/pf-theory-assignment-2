#include <stdio.h>

int push(int stack[], int top, int maxsize);
int pop(int stack[], int top);
void peek(int stack[], int top);
void display(int stack[], int top);

int main() {
    int stack[5], top = 0, maxsize = 5;
    int choice;

    do {
        printf("\n--- Stack Menu ---\n");
        printf("1. PUSH\n2. POP\n3. PEEK\n4. DISPLAY\n5. EXIT\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                top = push(stack, top, maxsize);
                break;
            case 2:
                top = pop(stack, top);
                break;
            case 3:
                peek(stack, top);
                break;
            case 4:
                display(stack, top);
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 5);

    return 0;
}


int push(int stack[], int top, int maxsize) {
    if (top == maxsize) {
        printf("Stack Overflow! Cannot push more elements.\n");
        return top;
    }

    int value;
    printf("Enter element to push: ");
    scanf("%d", &value);

    stack[top] = value;  
    top++;               
    printf("%d is pushed into the stack.\n", value);

    return top;
}


int pop(int stack[], int top) {
    if (top == 0) {
        printf("Stack Underflow! Cannot pop.\n");
        return top;
    }

    top--;  
    printf("Popped element: %d\n", stack[top]);
    return top;
}


void peek(int stack[], int top) {
    if (top == 0) {
        printf("Stack is empty.\n");
        return;
    }

    printf("Peeked element is: %d\n", stack[top-1]);
}


void display(int stack[], int top) {
    if (top == 0) {
        printf("Stack is empty.\n");
        return;
    }

    printf("Stack elements (top to bottom):\n");
    for (int i = top-1; i >= 0; i--) {
        printf("%d\n", stack[i]);
    }
}


