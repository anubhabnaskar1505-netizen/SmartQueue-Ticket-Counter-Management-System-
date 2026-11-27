#include "queue.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_BUFFER_SIZE 128

/* Helper prototypes for validated user input */
static void printMenu(void);
static bool readLineTrimmed(char *buffer, size_t size);
static bool readIntInRange(const char *prompt, int minVal, int maxVal, int *outValue);
static bool readValidName(const char *prompt, char *outName, size_t maxLen);

int main(void) {
    CircularQueue queue;
    initQueue(&queue);

    int choice = 0;

    printf("============================================================\n");
    printf("    SmartQueue - Ticket Counter Queue Management Simulator  \n");
    printf("         Array-Based Circular Queue (Capacity: %d)          \n", MAX_CAPACITY);
    printf("============================================================\n");

    while (1) {
        printMenu();

        if (!readIntInRange("Enter your choice (1-9): ", 1, 9, &choice)) {
            printf("\n[Info] End of input detected. Exiting SmartQueue.\n");
            break;
        }

        switch (choice) {
            case 1: {
                /* 1. Add Customer (Enqueue) */
                if (isQueueFull(&queue)) {
                    printf("\n[Queue Overflow] Counter queue is full (%d/%d customers).\n",
                           getQueueCount(&queue), MAX_CAPACITY);
                    printf("Please serve a customer before adding a new one.\n");
                    break;
                }

                char name[MAX_NAME_LENGTH];
                int tickets = 0;

                if (!readValidName("Enter customer name: ", name, sizeof(name))) {
                    printf("\n[Info] Input cancelled. Returning to menu.\n");
                    break;
                }

                if (!readIntInRange("Enter number of tickets: ", 1, 1000, &tickets)) {
                    printf("\n[Info] Input cancelled. Returning to menu.\n");
                    break;
                }

                Customer added;
                if (enqueueCustomer(&queue, name, tickets, &added)) {
                    printf("\n[Success] Customer added to the queue!\n");
                    printf("  Token Number : %d\n", added.tokenNumber);
                    printf("  Customer Name: %s\n", added.name);
                    printf("  Tickets      : %d\n", added.ticketCount);
                    printf("  Queue Count  : %d / %d\n", getQueueCount(&queue), MAX_CAPACITY);
                } else {
                    printf("\n[Error] Failed to add customer to the queue.\n");
                }
                break;
            }

            case 2: {
                /* 2. Serve Next Customer (Dequeue) */
                Customer served;
                if (dequeueCustomer(&queue, &served)) {
                    printf("\n[Served] Now serving customer (FIFO):\n");
                    printf("  Token Number : %d\n", served.tokenNumber);
                    printf("  Customer Name: %s\n", served.name);
                    printf("  Tickets      : %d\n", served.ticketCount);
                    printf("  Remaining    : %d waiting\n", getQueueCount(&queue));
                } else {
                    printf("\n[Queue Underflow] No customers waiting to be served.\n");
                }
                break;
            }

            case 3: {
                /* 3. Display Waiting Customers */
                displayWaitingCustomers(&queue);
                break;
            }

            case 4: {
                /* 4. Show Next Customer (Peek) */
                Customer next;
                if (peekNextCustomer(&queue, &next)) {
                    printf("\n[Next in Line] Customer at front of queue:\n");
                    printf("  Token Number : %d\n", next.tokenNumber);
                    printf("  Customer Name: %s\n", next.name);
                    printf("  Tickets      : %d\n", next.ticketCount);
                } else {
                    printf("\n[Info] Queue is empty. No next customer.\n");
                }
                break;
            }

            case 5: {
                /* 5. Search Customer by Token */
                if (isQueueEmpty(&queue)) {
                    printf("\n[Info] Queue is empty. Nothing to search.\n");
                    break;
                }

                int token = 0;
                if (!readIntInRange("Enter token number to search: ", STARTING_TOKEN, INT_MAX, &token)) {
                    printf("\n[Info] Input cancelled. Returning to menu.\n");
                    break;
                }

                Customer found;
                int position = searchCustomerByToken(&queue, token, &found);
                if (position != -1) {
                    printf("\n[Found] Customer located at waiting position #%d:\n", position);
                    printf("  Token Number : %d\n", found.tokenNumber);
                    printf("  Customer Name: %s\n", found.name);
                    printf("  Tickets      : %d\n", found.ticketCount);
                } else {
                    printf("\n[Not Found] No waiting customer has token number %d.\n", token);
                }
                break;
            }

            case 6: {
                /* 6. Cancel Customer Token */
                if (isQueueEmpty(&queue)) {
                    printf("\n[Queue Underflow] Queue is empty. No tokens to cancel.\n");
                    break;
                }

                int token = 0;
                if (!readIntInRange("Enter token number to cancel: ", STARTING_TOKEN, INT_MAX, &token)) {
                    printf("\n[Info] Input cancelled. Returning to menu.\n");
                    break;
                }

                Customer cancelled;
                if (cancelCustomerByToken(&queue, token, &cancelled)) {
                    printf("\n[Cancelled] Token %d has been removed (FIFO order preserved):\n",
                           cancelled.tokenNumber);
                    printf("  Customer Name: %s\n", cancelled.name);
                    printf("  Tickets      : %d\n", cancelled.ticketCount);
                    printf("  Remaining    : %d waiting\n", getQueueCount(&queue));
                } else {
                    printf("\n[Not Found] Token %d is not in the waiting queue.\n", token);
                }
                break;
            }

            case 7: {
                /* 7. Count Waiting Customers */
                printf("\n[Count] Currently waiting customers: %d (out of %d max capacity)\n",
                       getQueueCount(&queue), MAX_CAPACITY);
                break;
            }

            case 8: {
                /* 8. Check Queue Status */
                displayQueueStatus(&queue);
                break;
            }

            case 9: {
                /* 9. Exit */
                printf("\nThank you for using SmartQueue. Goodbye!\n");
                return 0;
            }

            default:
                printf("\n[Error] Invalid menu selection.\n");
                break;
        }
    }

    return 0;
}

/**
 * Displays the interactive main menu.
 */
static void printMenu(void) {
    printf("\n-------------------- MAIN MENU --------------------\n");
    printf("1. Add Customer (Enqueue)\n");
    printf("2. Serve Next Customer (Dequeue)\n");
    printf("3. Display Waiting Customers\n");
    printf("4. Show Next Customer (Peek)\n");
    printf("5. Search Customer by Token\n");
    printf("6. Cancel Customer Token\n");
    printf("7. Count Waiting Customers\n");
    printf("8. Check Queue Status\n");
    printf("9. Exit\n");
    printf("---------------------------------------------------\n");
}

/**
 * Reads a line safely from stdin, clears leftover characters if input exceeded
 * the buffer, and trims leading and trailing whitespace.
 * Returns false on EOF.
 */
static bool readLineTrimmed(char *buffer, size_t size) {
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return false;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        len--;
    } else {
        /* Discard remaining characters on the line to keep stdin clean */
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
    }

    /* Trim trailing whitespace */
    while (len > 0 && isspace((unsigned char)buffer[len - 1])) {
        buffer[len - 1] = '\0';
        len--;
    }

    /* Trim leading whitespace */
    size_t start = 0;
    while (buffer[start] != '\0' && isspace((unsigned char)buffer[start])) {
        start++;
    }

    if (start > 0) {
        memmove(buffer, buffer + start, len - start + 1);
    }

    return true;
}

/**
 * Prompts until the user enters a valid integer within [minVal, maxVal].
 * Rejects non-numeric text, overflow, and out-of-range numbers.
 */
static bool readIntInRange(const char *prompt, int minVal, int maxVal, int *outValue) {
    char line[INPUT_BUFFER_SIZE];

    while (1) {
        printf("%s", prompt);
        if (!readLineTrimmed(line, sizeof(line))) {
            return false;
        }

        if (line[0] == '\0') {
            printf("[Invalid Input] Please enter a number.\n");
            continue;
        }

        errno = 0;
        char *endPtr = NULL;
        long value = strtol(line, &endPtr, 10);

        if (errno == ERANGE || endPtr == line || *endPtr != '\0') {
            printf("[Invalid Input] Please enter a valid integer.\n");
            continue;
        }

        if (value < minVal || value > maxVal) {
            printf("[Out of Range] Please enter a number between %d and %d.\n",
                   minVal, maxVal);
            continue;
        }

        *outValue = (int)value;
        return true;
    }
}

/**
 * Prompts until the user enters a non-empty customer name containing at least
 * one alphabetic character.
 */
static bool readValidName(const char *prompt, char *outName, size_t maxLen) {
    char line[INPUT_BUFFER_SIZE];

    while (1) {
        printf("%s", prompt);
        if (!readLineTrimmed(line, sizeof(line))) {
            return false;
        }

        if (line[0] == '\0') {
            printf("[Invalid Input] Customer name cannot be empty.\n");
            continue;
        }

        bool hasAlpha = false;
        bool validChars = true;
        for (size_t i = 0; line[i] != '\0'; i++) {
            unsigned char ch = (unsigned char)line[i];
            if (isalpha(ch)) {
                hasAlpha = true;
            } else if (ch != ' ' && ch != '.' && ch != '-' && ch != '\'') {
                validChars = false;
                break;
            }
        }

        if (!validChars || !hasAlpha) {
            printf("[Invalid Input] Name must contain letters (only letters, spaces, '.', '-', and apostrophe (') allowed).\n");
            continue;
        }

        if (strlen(line) >= maxLen) {
            printf("[Invalid Input] Name is too long (maximum %lu characters).\n",
                   (unsigned long)(maxLen - 1));
            continue;
        }

        strncpy(outName, line, maxLen - 1);
        outName[maxLen - 1] = '\0';
        return true;
    }
}
