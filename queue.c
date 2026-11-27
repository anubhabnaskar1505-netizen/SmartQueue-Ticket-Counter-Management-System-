#include "queue.h"
#include <stdio.h>
#include <string.h>

/**
 * Initializes the circular queue to an empty state.
 * Setting rear = -1 ensures the first enqueue wraps rear to (0) to match front = 0.
 */
void initQueue(CircularQueue *q) {
    if (q == NULL) {
        return;
    }
    q->front = 0;
    q->rear = -1;
    q->count = 0;
    q->nextToken = STARTING_TOKEN;
}

/**
 * Returns true if there are no waiting customers in the queue.
 */
bool isQueueEmpty(const CircularQueue *q) {
    return (q == NULL || q->count == 0);
}

/**
 * Returns true if the queue has reached MAX_CAPACITY (50 customers).
 */
bool isQueueFull(const CircularQueue *q) {
    return (q != NULL && q->count == MAX_CAPACITY);
}

/**
 * Returns the current number of customers waiting in the queue.
 */
int getQueueCount(const CircularQueue *q) {
    if (q == NULL) {
        return 0;
    }
    return q->count;
}

/**
 * Adds a new customer to the rear of the circular queue (Enqueue).
 * Generates a unique token number starting from 101.
 * Returns false on queue overflow or invalid input.
 */
bool enqueueCustomer(CircularQueue *q, const char *name, int ticketCount, Customer *addedCustomer) {
    if (q == NULL || name == NULL || name[0] == '\0' || ticketCount <= 0) {
        return false;
    }

    /* Prevent queue overflow when capacity is full */
    if (isQueueFull(q)) {
        return false;
    }

    /* Advance rear circularly using modulo arithmetic */
    q->rear = (q->rear + 1) % MAX_CAPACITY;

    Customer newCustomer;
    newCustomer.tokenNumber = q->nextToken;
    q->nextToken++;

    /* Safely copy name and guarantee null-termination */
    strncpy(newCustomer.name, name, MAX_NAME_LENGTH - 1);
    newCustomer.name[MAX_NAME_LENGTH - 1] = '\0';
    newCustomer.ticketCount = ticketCount;

    q->items[q->rear] = newCustomer;
    q->count++;

    if (addedCustomer != NULL) {
        *addedCustomer = newCustomer;
    }

    return true;
}

/**
 * Serves and removes the customer at the front of the queue (Dequeue - FIFO).
 * Returns false on queue underflow (empty queue).
 */
bool dequeueCustomer(CircularQueue *q, Customer *servedCustomer) {
    if (isQueueEmpty(q)) {
        return false;
    }

    if (servedCustomer != NULL) {
        *servedCustomer = q->items[q->front];
    }

    /* Advance front circularly so freed slots can be reused */
    q->front = (q->front + 1) % MAX_CAPACITY;
    q->count--;

    return true;
}

/**
 * Retrieves the next customer to be served without removing them (Peek).
 * Returns false if the queue is empty.
 */
bool peekNextCustomer(const CircularQueue *q, Customer *nextCustomer) {
    if (isQueueEmpty(q)) {
        return false;
    }

    if (nextCustomer != NULL) {
        *nextCustomer = q->items[q->front];
    }

    return true;
}

/**
 * Searches for a customer by token number in FIFO order.
 * Returns the 1-based position in the queue if found, or -1 if not found.
 */
int searchCustomerByToken(const CircularQueue *q, int tokenNumber, Customer *foundCustomer) {
    if (isQueueEmpty(q) || tokenNumber < STARTING_TOKEN) {
        return -1;
    }

    for (int i = 0; i < q->count; i++) {
        int index = (q->front + i) % MAX_CAPACITY;
        if (q->items[index].tokenNumber == tokenNumber) {
            if (foundCustomer != NULL) {
                *foundCustomer = q->items[index];
            }
            return i + 1; /* 1-based waiting position */
        }
    }

    return -1;
}

/**
 * Cancels a waiting customer's token while preserving FIFO order for all others.
 * Shifts subsequent elements one position forward along the circular buffer.
 * Returns false if the queue is empty or the token is not found.
 */
bool cancelCustomerByToken(CircularQueue *q, int tokenNumber, Customer *cancelledCustomer) {
    if (isQueueEmpty(q) || tokenNumber < STARTING_TOKEN) {
        return false;
    }

    int targetOffset = -1;
    for (int i = 0; i < q->count; i++) {
        int index = (q->front + i) % MAX_CAPACITY;
        if (q->items[index].tokenNumber == tokenNumber) {
            targetOffset = i;
            break;
        }
    }

    if (targetOffset == -1) {
        return false;
    }

    int targetIndex = (q->front + targetOffset) % MAX_CAPACITY;
    if (cancelledCustomer != NULL) {
        *cancelledCustomer = q->items[targetIndex];
    }

    /*
     * If the cancelled customer is at the front, advancing front directly
     * removes them in O(1) time without shifting any elements.
     */
    if (targetOffset == 0) {
        q->front = (q->front + 1) % MAX_CAPACITY;
        q->count--;
        return true;
    }

    /*
     * Shift all customers behind the cancelled customer one step toward front
     * using circular indexing to preserve exact FIFO order.
     */
    for (int i = targetOffset; i < q->count - 1; i++) {
        int currentIndex = (q->front + i) % MAX_CAPACITY;
        int nextIndex = (q->front + i + 1) % MAX_CAPACITY;
        q->items[currentIndex] = q->items[nextIndex];
    }

    /* Move rear backward circularly (adding MAX_CAPACITY avoids negative modulo) */
    q->rear = (q->rear - 1 + MAX_CAPACITY) % MAX_CAPACITY;
    q->count--;

    return true;
}

/**
 * Prints all waiting customers in FIFO order from front to rear.
 */
void displayWaitingCustomers(const CircularQueue *q) {
    if (isQueueEmpty(q)) {
        printf("\n[Info] The waiting queue is currently empty.\n");
        return;
    }

    printf("\n+------+--------+---------------------------------------------------+---------+\n");
    printf("| Pos  | Token  | Customer Name                                     | Tickets |\n");
    printf("+------+--------+---------------------------------------------------+---------+\n");

    for (int i = 0; i < q->count; i++) {
        int index = (q->front + i) % MAX_CAPACITY;
        const Customer *c = &q->items[index];
        printf("| %-4d | %-6d | %-49s | %-7d |\n",
               i + 1, c->tokenNumber, c->name, c->ticketCount);
    }

    printf("+------+--------+---------------------------------------------------+---------+\n");
    printf("Total waiting customers: %d / %d\n", q->count, MAX_CAPACITY);
}

/**
 * Displays the current queue capacity, usage, and internal circular indices.
 */
void displayQueueStatus(const CircularQueue *q) {
    if (q == NULL) {
        return;
    }

    printf("\n--- Queue Status ---\n");
    printf("Maximum Capacity : %d customers\n", MAX_CAPACITY);
    printf("Waiting Customers: %d\n", q->count);
    printf("Available Slots  : %d\n", MAX_CAPACITY - q->count);

    if (isQueueEmpty(q)) {
        printf("Queue State      : EMPTY (Underflow if dequeue attempted)\n");
    } else if (isQueueFull(q)) {
        printf("Queue State      : FULL (Overflow if enqueue attempted)\n");
    } else {
        printf("Queue State      : ACTIVE (Slots available)\n");
    }

    printf("Front Index      : %d\n", q->front);
    printf("Rear Index       : %d\n", q->rear);
    printf("Next Token ID    : %d\n", q->nextToken);
}
