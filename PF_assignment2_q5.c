#include <stdio.h>
#include <string.h>

void encodeMessage(char message[]);
void decodeMessage(char message[]);
void reverseString(char str[]);
char toggleBits(char ch);

int main() {
    int choice;
    char message[200];

    printf("   TCS Secure message Encoderr/Decoder   \n");

    while (1) {
        printf("\n   MENU   \n");
        printf("1.Encode Message\n");
        printf("2.Decode Message\n");
        printf("3.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // clear newline

        switch (choice) {
            case 1:
                printf("Enter message to ENCODE: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';  // remove newline
                encodeMessage(message);
                break;

            case 2:
                printf("Enter message to DECode: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';  // remove newline
                decodeMessage(message);
                break;

            case 3:
                printf("Exiting program.Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

// Reverse a string
void reverseString(char str[]) {
    int len = strlen(str), i;
    for (i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Toggle 2nd and 5th bits of a character
char toggleBits(char ch) {
    ch ^= (1 << 1);  // toggle 2nd bit
    ch ^= (1 << 4);  // toggle 5th bit
    return ch;
}

// Encode
void encodeMessage(char message[]) {
    int len = strlen(message), i;
    reverseString(message);

    for (i = 0; i < len; i++) {
        message[i] = toggleBits(message[i]);
    }

    printf("\nEncoded Message:\n");
    // print each character manually 
    for ( i = 0; i < len; i++) {
        putchar(message[i]);
    }
    printf("\n");
}

// Decode msg
void decodeMessage(char message[]) {
    int len = strlen(message), i;

    for ( i = 0; i < len; i++) {
        message[i] = toggleBits(message[i]);
    }

    reverseString(message);

    printf("\nDecoded Message:\n%s\n", message);
}


