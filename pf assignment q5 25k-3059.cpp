#include <stdio.h>

void encodeMessage(char message[]);
void decodeMessage(char message[]);

int main() {
    int choice;
    char message[100];

    do {
        printf("\n--- Tranzum Courier Service ---\n");
        printf("1) Encode Message\n2) Decode Message\n3) Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        if(choice == 1) {
            printf("Enter message: ");
            fgets(message, sizeof(message), stdin);
            int i = 0;
            while(message[i] != '\n' && message[i] != '\0') i++;
            message[i] = '\0';
            encodeMessage(message);
            printf("Encoded Message: %s\n", message);
        }
        else if(choice == 2) {
            printf("Enter message: ");
            fgets(message, sizeof(message), stdin);
            int i = 0;
            while(message[i] != '\n' && message[i] != '\0') i++;
            message[i] = '\0';
            decodeMessage(message);
            printf("Decoded Message: %s\n", message);
        }
        else if(choice == 3)
            printf("Exiting...\n");
        else
            printf("Invalid choice\n");

    } while(choice != 3);

    return 0;
}

void encodeMessage(char message[]) {
    int len = 0;
    while(message[len] != '\0') len++;

    for(int i = 0; i < len / 2; i++) {
        char temp = message[i];
        message[i] = message[len - i - 1];
        message[len - i - 1] = temp;
    }

    for(int i = 0; i < len; i++) {
        int ch = message[i];
        ch ^= (1 << 1);
        ch ^= (1 << 4);
        message[i] = (char)ch;
    }
}

void decodeMessage(char message[]) {
    int len = 0;
    while(message[len] != '\0') len++;

    for(int i = 0; i < len; i++) {
        int ch = message[i];
        ch ^= (1 << 1);
        ch ^= (1 << 4);
        message[i] = (char)ch;
    }

    for(int i = 0; i < len / 2; i++) {
        char temp = message[i];
        message[i] = message[len - i - 1];
        message[len - i - 1] = temp;
    }
}

