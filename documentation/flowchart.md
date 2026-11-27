# Flowcharts – SmartQueue Ticket Counter Simulator

This document illustrates the control flow of **SmartQueue** and its core circular queue operations.

---

## 1. Main Program Menu Flow

```mermaid
flowchart TD
    Start([Start Program]) --> Init[Initialize CircularQueue: front=0, rear=-1, count=0, nextToken=101]
    Init --> Menu[Display Menu Options 1 to 9]
    Menu --> ReadChoice[Read & Validate Choice 1-9]
    ReadChoice --> Switch{Choice?}

    Switch -->|1| Op1[Add Customer / Enqueue]
    Switch -->|2| Op2[Serve Next Customer / Dequeue]
    Switch -->|3| Op3[Display Waiting Customers]
    Switch -->|4| Op4[Show Next Customer / Peek]
    Switch -->|5| Op5[Search Customer by Token]
    Switch -->|6| Op6[Cancel Customer Token]
    Switch -->|7| Op7[Count Waiting Customers]
    Switch -->|8| Op8[Check Queue Status]
    Switch -->|9| ExitNode([Exit Program])

    Op1 --> Menu
    Op2 --> Menu
    Op3 --> Menu
    Op4 --> Menu
    Op5 --> Menu
    Op6 --> Menu
    Op7 --> Menu
    Op8 --> Menu
```

---

## 2. Enqueue Operation (Add Customer)

```mermaid
flowchart TD
    A([Start Enqueue]) --> B{Is count == 50?}
    B -->|Yes| C[Display Queue Overflow Message]
    C --> Z([Return to Menu])

    B -->|No| D[Read & Validate Customer Name]
    D --> E[Read & Validate Ticket Count >= 1]
    E --> F["rear = (rear + 1) % 50"]
    F --> G["Assign token = nextToken; nextToken++"]
    G --> H["Store Customer at items[rear]"]
    H --> I["count++"]
    I --> J[Display Success & Token Details]
    J --> Z
```

---

## 3. Dequeue Operation (Serve Next Customer - FIFO)

```mermaid
flowchart TD
    A([Start Dequeue]) --> B{Is count == 0?}
    B -->|Yes| C[Display Queue Underflow Message]
    C --> Z([Return to Menu])

    B -->|No| D["Read served = items[front]"]
    D --> E["front = (front + 1) % 50"]
    E --> F["count--"]
    F --> G[Display Served Customer Details]
    G --> Z
```

---

## 4. Cancel Customer Token (FIFO-Preserving Circular Shift)

```mermaid
flowchart TD
    A([Start Cancel]) --> B{Is count == 0?}
    B -->|Yes| C[Display Queue Underflow]
    C --> Z([Return to Menu])

    B -->|No| D[Read & Validate Token >= 101]
    D --> E["Scan i = 0..count-1 at (front + i) % 50"]
    E --> F{Token Found at targetOffset?}
    F -->|No| G[Display Token Not Found]
    G --> Z

    F -->|Yes| H{targetOffset == 0?}
    H -->|Yes| I["front = (front + 1) % 50"]
    I --> J["count--"]
    J --> M[Display Cancelled Customer Details]

    H -->|No| K["Shift items[(front+i)%50] = items[(front+i+1)%50] for i = targetOffset..count-2"]
    K --> L["rear = (rear - 1 + 50) % 50; count--"]
    L --> M
    M --> Z
```

---

## 5. Circular Wrap-Around Concept (ASCII Diagram)

```text
   Index:   [ 0 ] [ 1 ] [ 2 ] ... [48 ] [49 ]
              ^                     ^
            rear                  front

   When front = 48, rear = 49 (2 customers), and a 3rd customer arrives:
   rear = (49 + 1) % 50 = 0   <-- wraps cleanly around to index 0!

   Waiting order (FIFO): index 48 -> index 49 -> index 0
```
