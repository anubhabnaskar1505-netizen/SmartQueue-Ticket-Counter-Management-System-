# Algorithms – SmartQueue (Array-Based Circular Queue)

This document explains the algorithms used in **SmartQueue – Ticket Counter Queue Management Simulator** (`queue.h`, `queue.c`, `main.c`).

---

## 1. Queue Representation

The circular queue stores up to `MAX_CAPACITY = 50` `Customer` records in a fixed-size array `items[50]` along with:
- `front`: array index of the oldest waiting customer (initially `0`)
- `rear`: array index of the newest waiting customer (initially `-1`)
- `count`: number of customers currently in the queue (initially `0`)
- `nextToken`: next unique token ID to assign (initially `101`)

Invariant when `count > 0`:
```text
rear = (front + count - 1) % MAX_CAPACITY
```

---

## 2. Algorithm: Initialize Queue (`initQueue`)

1. Set `q->front = 0`
2. Set `q->rear = -1`
3. Set `q->count = 0`
4. Set `q->nextToken = 101`

*Why `rear = -1`?* On the very first enqueue, `(rear + 1) % MAX_CAPACITY` evaluates to `0`, which matches `front = 0`.

---

## 3. Algorithm: Check Empty & Full (`isQueueEmpty`, `isQueueFull`)

- **Is Empty**: Return `true` if `q->count == 0`, else `false`.
- **Is Full**: Return `true` if `q->count == MAX_CAPACITY`, else `false`.

---

## 4. Algorithm: Enqueue Customer (`enqueueCustomer`)

**Input:** Queue pointer `q`, customer `name`, `ticketCount`  
**Output:** `true` if added, `false` on overflow or invalid input

1. Validate `q != NULL`, `name` is non-empty, and `ticketCount > 0`.
2. If `isQueueFull(q)` is `true`:
   - Return `false` (**Queue Overflow**).
3. Update `rear` circularly:
   - `q->rear = (q->rear + 1) % MAX_CAPACITY`
4. Create `Customer` record:
   - `tokenNumber = q->nextToken`
   - Increment `q->nextToken` by `1`
   - Copy `name` safely (bounded to `MAX_NAME_LENGTH - 1` + `'\0'`)
   - Store `ticketCount`
5. Place record at `q->items[q->rear]`.
6. Increment `q->count` by `1`.
7. Return `true`.

---

## 5. Algorithm: Serve Next Customer / Dequeue (`dequeueCustomer`)

**Input:** Queue pointer `q`, output pointer `servedCustomer`  
**Output:** `true` if served, `false` on underflow

1. If `isQueueEmpty(q)` is `true`:
   - Return `false` (**Queue Underflow**).
2. Copy `q->items[q->front]` into `*servedCustomer`.
3. Advance `front` circularly:
   - `q->front = (q->front + 1) % MAX_CAPACITY`
4. Decrement `q->count` by `1`.
5. Return `true`.

---

## 6. Algorithm: Show Next Customer / Peek (`peekNextCustomer`)

1. If `isQueueEmpty(q)` is `true`, return `false`.
2. Copy `q->items[q->front]` into `*nextCustomer` without modifying `front` or `count`.
3. Return `true`.

---

## 7. Algorithm: Display Waiting Customers (`displayWaitingCustomers`)

1. If `isQueueEmpty(q)` is `true`, display an empty-queue notice and return.
2. Print table header.
3. For `i = 0` to `q->count - 1`:
   - Compute circular index: `index = (q->front + i) % MAX_CAPACITY`
   - Print position `i + 1`, `items[index].tokenNumber`, `items[index].name`, and `items[index].ticketCount`.
4. Print total waiting count.

---

## 8. Algorithm: Search Customer by Token (`searchCustomerByToken`)

**Input:** Queue pointer `q`, `tokenNumber`, output pointer `foundCustomer`  
**Output:** 1-based waiting position (`1..count`) if found, `-1` otherwise

1. If `isQueueEmpty(q)` or `tokenNumber < 101`, return `-1`.
2. For `i = 0` to `q->count - 1`:
   - `index = (q->front + i) % MAX_CAPACITY`
   - If `q->items[index].tokenNumber == tokenNumber`:
     - Copy `q->items[index]` to `*foundCustomer`
     - Return `i + 1`
3. Return `-1` (not found).

---

## 9. Algorithm: Cancel Customer Token (`cancelCustomerByToken`)

**Goal:** Remove a customer with a matching `tokenNumber` while preserving exact FIFO order of remaining customers.

1. If `isQueueEmpty(q)` or `tokenNumber < 101`, return `false`.
2. Search for `targetOffset` (`0 <= targetOffset < q->count`) where `q->items[(q->front + targetOffset) % MAX_CAPACITY].tokenNumber == tokenNumber`.
3. If `targetOffset == -1`, return `false` (token not found).
4. Save the cancelled customer from `q->items[(q->front + targetOffset) % MAX_CAPACITY]`.
5. **Optimization for front element (`targetOffset == 0`)**:
   - Advance `q->front = (q->front + 1) % MAX_CAPACITY`
   - Decrement `q->count` by `1`
   - Return `true`.
6. **Middle or rear element (`targetOffset > 0`)**:
   - For `i = targetOffset` to `q->count - 2`:
     - `currentIndex = (q->front + i) % MAX_CAPACITY`
     - `nextIndex = (q->front + i + 1) % MAX_CAPACITY`
     - `q->items[currentIndex] = q->items[nextIndex]`
   - Update `rear` backward circularly:
     - `q->rear = (q->rear - 1 + MAX_CAPACITY) % MAX_CAPACITY`
   - Decrement `q->count` by `1`.
   - Return `true`.

*Why `+ MAX_CAPACITY` when decrementing `rear`?* In C, if `rear == 0`, `(0 - 1) % 50` evaluates to `-1` instead of `49`. Adding `MAX_CAPACITY` ensures the result is always non-negative (`49`).

---

## 10. Time and Space Complexity

| Operation | Time Complexity | Space Complexity | Notes |
| :--- | :---: | :---: | :--- |
| `initQueue` | $O(1)$ | $O(1)$ | Initializes fixed struct fields |
| `isQueueEmpty` / `isQueueFull` / `getQueueCount` | $O(1)$ | $O(1)$ | Direct check on `count` |
| `enqueueCustomer` | $O(1)$ | $O(1)$ | Circular index update |
| `dequeueCustomer` | $O(1)$ | $O(1)$ | Circular index update |
| `peekNextCustomer` | $O(1)$ | $O(1)$ | Direct access at `front` |
| `searchCustomerByToken` | $O(n)$ | $O(1)$ | Linear scan over `count` items |
| `cancelCustomerByToken` | $O(n)$ | $O(1)$ | $O(1)$ if at front; $O(n)$ circular shift otherwise |
| `displayWaitingCustomers` | $O(n)$ | $O(1)$ | Prints `count` items |
| **Overall Queue Storage** | — | $O(MAX\_CAPACITY)$ | Fixed array of 50 `Customer` structs |
