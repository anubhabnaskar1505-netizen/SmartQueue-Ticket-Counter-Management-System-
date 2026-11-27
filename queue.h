#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

/* Maximum number of customers the circular queue can hold */
#define MAX_CAPACITY 50

/* Maximum character length for a customer's name (including null terminator) */
#define MAX_NAME_LENGTH 50

/* First token number assigned to an incoming customer */
#define STARTING_TOKEN 101

/**
 * Represents a single customer waiting at the ticket counter.
 */
typedef struct {
    int tokenNumber;
    char name[MAX_NAME_LENGTH];
    int ticketCount;
} Customer;

/**
 * Array-based Circular Queue implementing FIFO ticket counter management.
 * - front: index of the next customer to be served
 * - rear:  index of the most recently added customer
 * - count: current number of waiting customers (0 to MAX_CAPACITY)
 * - nextToken: auto-incrementing unique token generator starting at 101
 */
typedef struct {
    Customer items[MAX_CAPACITY];
    int front;
    int rear;
    int count;
    int nextToken;
} CircularQueue;

/* Queue lifecycle and status helpers */
void initQueue(CircularQueue *q);
bool isQueueEmpty(const CircularQueue *q);
bool isQueueFull(const CircularQueue *q);
int getQueueCount(const CircularQueue *q);

/* Core circular queue operations */
bool enqueueCustomer(CircularQueue *q, const char *name, int ticketCount, Customer *addedCustomer);
bool dequeueCustomer(CircularQueue *q, Customer *servedCustomer);
bool peekNextCustomer(const CircularQueue *q, Customer *nextCustomer);

/* Search, cancellation, and display operations */
int searchCustomerByToken(const CircularQueue *q, int tokenNumber, Customer *foundCustomer);
bool cancelCustomerByToken(CircularQueue *q, int tokenNumber, Customer *cancelledCustomer);
void displayWaitingCustomers(const CircularQueue *q);
void displayQueueStatus(const CircularQueue *q);

#endif /* QUEUE_H */
