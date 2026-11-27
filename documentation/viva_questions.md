# Viva Questions & Answers – SmartQueue

This guide contains **28 viva questions and answers** covering C programming concepts, circular queues, FIFO behavior, and SmartQueue implementation details.

---

### 1. What is SmartQueue?
**Answer:** SmartQueue is a C99 console-based Ticket Counter Queue Management Simulator that manages waiting customers using an array-based circular queue following the FIFO (First In, First Out) principle.

### 2. What is a Queue data structure?
**Answer:** A queue is a linear data structure in which insertions (enqueue) happen at one end called the **rear** and deletions (dequeue) happen at the opposite end called the **front**.

### 3. What does FIFO mean, and how does it apply to a ticket counter?
**Answer:** FIFO stands for **First In, First Out**. The customer who arrives first and receives the earliest token is served first at the ticket counter.

### 4. Why did you choose a Circular Queue instead of a simple Linear Queue?
**Answer:** In a linear array queue, once `rear` reaches the last index (`MAX_CAPACITY - 1`), new customers cannot be added even if earlier slots at the front were freed by dequeuing. A circular queue wraps `rear` and `front` back to index `0` using modulo arithmetic, reusing all freed spaces.

### 5. How is circular wrap-around implemented in C?
**Answer:** Using the modulo operator (`%`):
- Enqueue: `q->rear = (q->rear + 1) % MAX_CAPACITY;`
- Dequeue: `q->front = (q->front + 1) % MAX_CAPACITY;`

### 6. Why is `rear` initialized to `-1` while `front` is initialized to `0`?
**Answer:** When the queue is empty (`count = 0`), setting `rear = -1` ensures that on the first enqueue, `(rear + 1) % MAX_CAPACITY` becomes `(-1 + 1) % 50 = 0`, aligning `rear` with `front = 0`.

### 7. How do you distinguish between an empty queue and a full queue in your design?
**Answer:** SmartQueue tracks a `count` variable inside `CircularQueue`:
- Empty: `count == 0`
- Full: `count == MAX_CAPACITY` (`50`)
This avoids wasting an array slot and makes full/empty checks $O(1)$ and unambiguous.

### 8. What is the maximum capacity of SmartQueue, and where is it defined?
**Answer:** The maximum capacity is **50 customers**, defined via the preprocessor macro `#define MAX_CAPACITY 50` in `queue.h`.

### 9. What fields are stored in the `Customer` structure?
**Answer:** Each `Customer` struct stores:
- `int tokenNumber` (unique auto-generated ID starting from 101)
- `char name[MAX_NAME_LENGTH]` (customer name)
- `int ticketCount` (number of tickets requested)

### 10. How are unique token numbers generated?
**Answer:** `CircularQueue` maintains an integer `nextToken` initialized to `101`. Every successful `enqueueCustomer` assigns `q->nextToken` to the new customer and increments `nextToken` by 1. Even if a customer is served or cancelled, `nextToken` never goes backward, ensuring uniqueness.

### 11. What is Queue Overflow, and how does SmartQueue handle it?
**Answer:** Queue Overflow occurs when trying to add a customer while `count == MAX_CAPACITY`. SmartQueue checks `isQueueFull(q)` before enqueueing, rejects the insertion, and displays a clear overflow message.

### 12. What is Queue Underflow, and how does SmartQueue handle it?
**Answer:** Queue Underflow occurs when trying to serve (dequeue) or cancel from an empty queue (`count == 0`). SmartQueue checks `isQueueEmpty(q)` and displays an underflow message instead of reading invalid array memory.

### 13. What is the difference between Dequeue (Option 2) and Peek (Option 4)?
**Answer:**
- **Dequeue** retrieves the front customer **and removes** them from the queue (`front` advances and `count` decreases).
- **Peek** only **views** the front customer without modifying `front` or `count`.

### 14. How do you display all waiting customers in FIFO order when `rear < front`?
**Answer:** Instead of looping from `front` to `rear` directly, the loop runs `i` from `0` to `count - 1` and computes `index = (q->front + i) % MAX_CAPACITY`. This naturally wraps around the end of the array and prints every customer in true FIFO order.

### 15. How does `cancelCustomerByToken` maintain FIFO order?
**Answer:** After locating the customer at `targetOffset`:
- If `targetOffset == 0` (front customer), `front` is simply incremented circularly in $O(1)$ time.
- Otherwise, every customer behind the cancelled one (`i = targetOffset` to `count - 2`) is shifted one position forward along the circular array, `rear` is decremented circularly, and `count` is reduced by 1.

### 16. Why does `cancelCustomerByToken` compute `(q->rear - 1 + MAX_CAPACITY) % MAX_CAPACITY`?
**Answer:** In C, the `%` operator can produce negative values if the left operand is negative (e.g., if `rear == 0`, `(0 - 1) % 50` is `-1`, not `49`). Adding `MAX_CAPACITY` before taking `% MAX_CAPACITY` guarantees a valid index in `0..49`.

### 17. What are the time complexities of Enqueue, Dequeue, Search, and Cancel?
**Answer:**
- Enqueue: $O(1)$
- Dequeue: $O(1)$
- Peek / Count / Status: $O(1)$
- Search by Token: $O(n)$
- Cancel by Token: $O(1)$ at the front, $O(n)$ in the middle/rear due to shifting.

### 18. Why split the project into `queue.h`, `queue.c`, and `main.c`?
**Answer:** Separating interface (`queue.h`), implementation (`queue.c`), and user interface (`main.c`) improves modularity, readability, maintainability, and allows `queue.c` to be reused or tested independently.

### 19. What is the purpose of `#ifndef QUEUE_H` / `#define QUEUE_H` / `#endif`?
**Answer:** These are **header include guards**. They prevent the compiler from including `queue.h` multiple times in the same translation unit, avoiding redefinition errors.

### 20. Why did you use `fgets` and `strtol` instead of `scanf` for user input?
**Answer:** `scanf("%d", ...)` leaves invalid characters and newlines in `stdin`, which can cause infinite loops or skipped `fgets` calls. Reading whole lines with `fgets` and parsing integers with `strtol` allows complete validation of non-numeric input, overflow, and whitespace.

### 21. How do you prevent buffer overflow when storing the customer's name?
**Answer:** `readLineTrimmed` reads at most `INPUT_BUFFER_SIZE - 1` characters and clears any extra characters on the line. `readValidName` checks that the length is less than `MAX_NAME_LENGTH`, and `enqueueCustomer` uses `strncpy` and explicitly sets `name[MAX_NAME_LENGTH - 1] = '\0'`.

### 22. What does `const CircularQueue *q` mean in function parameters?
**Answer:** Passing a `const` pointer allows read-only functions (`isQueueEmpty`, `peekNextCustomer`, `searchCustomerByToken`, `displayWaitingCustomers`) to access the struct efficiently without copying 50 `Customer` structs, while preventing accidental modification.

### 23. Which C99 features are used in this project?
**Answer:**
- `<stdbool.h>` (`bool`, `true`, `false`)
- Loop-initial declarations (`for (int i = 0; ...)`)
- Single-line comments (`//` if used, though standard `/* ... */` is also supported) and mixed declarations inside blocks.

### 24. What happens if a user searches for a token that has already been served or cancelled?
**Answer:** Since served and cancelled customers are no longer in the active circular array (`front`..`rear`), `searchCustomerByToken` scans the active elements, does not find the token, and returns `-1`, displaying a "Not Found" message.

### 25. What happens if the user enters a negative number or `0` for the number of tickets?
**Answer:** `readIntInRange(..., 1, 1000, &tickets)` rejects values below `1`, displays an out-of-range message, and prompts the user again until a valid positive integer is entered.

### 26. How could you implement this queue using a Linked List instead of an array, and what are the tradeoffs?
**Answer:** A linked list dynamically allocates a node per customer with `malloc` and frees it on dequeue/cancel, removing the fixed 50-customer limit. However, an array-based circular queue has zero dynamic allocation overhead, no memory leaks, better cache locality, and bounded memory usage.

### 27. What does `displayQueueStatus` show?
**Answer:** It displays the maximum capacity (`50`), waiting count, available slots, queue state (`EMPTY`, `ACTIVE`, or `FULL`), internal `front` and `rear` indices, and the `nextToken` counter.

### 28. Why does `main.c` use `static` on helper functions like `printMenu` and `readIntInRange`?
**Answer:** Marking helper functions `static` gives them **internal linkage**, meaning they are private to `main.c` and cannot collide with symbols in `queue.c` or other files.
