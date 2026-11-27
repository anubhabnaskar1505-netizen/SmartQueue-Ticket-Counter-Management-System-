# SmartQueue – Ticket Counter Queue Management Simulator

A C99-based **Ticket Counter Queue Management Simulator** implemented using an **Array-Based Circular Queue** following the **FIFO (First In, First Out)** principle. Designed as a clean, beginner-friendly college mini project with modular C files, strict input validation, and complete queue operation handling.

---

## Features

- **Array-Based Circular Queue** with a fixed maximum capacity of **50 customers** (`MAX_CAPACITY = 50`).
- **Strict FIFO Service Order**: Customers are served in the exact order they arrive.
- **Unique Auto-Generated Token Numbers**: Automatically assigns unique tokens starting from **101** (`101, 102, 103, ...`).
- **Circular Wrap-Around**: Reuses array slots freed by served customers using modulo arithmetic (`% MAX_CAPACITY`), avoiding false overflow.
- **FIFO-Preserving Token Cancellation**: Allows cancelling any waiting token while shifting subsequent waiting customers circularly to maintain exact FIFO order.
- **Overflow & Underflow Protection**: Gracefully handles attempts to enqueue into a full queue or dequeue/cancel from an empty queue.
- **Robust Input Validation**: Uses safe line-based input (`fgets` + `strtol`) to reject invalid numbers, empty names, non-alphabetic names, and out-of-range menu choices.
- **Modular Multi-File Architecture**: Separated into `queue.h`, `queue.c`, and `main.c`.

---

## Project Structure

```text
SmartQueue-Ticket-Counter-Management-System-/
├── main.c                        # Interactive menu UI and input validation
├── queue.c                       # Circular Queue implementation
├── queue.h                       # Data structures, constants, and function prototypes
├── README.md                     # Project overview and usage guide
└── documentation/
    ├── algorithm.md              # Step-by-step algorithms and complexity analysis
    ├── flowchart.md              # Program and operation flowcharts
    └── viva_questions.md         # 28 Viva questions and answers
```

---

## Data Structures

Defined in `queue.h`:

- **`Customer`**:
  - `int tokenNumber` – Unique auto-generated token starting at `101`
  - `char name[50]` – Customer name
  - `int ticketCount` – Number of tickets requested (`>= 1`)

- **`CircularQueue`**:
  - `Customer items[50]` – Fixed-size array storing waiting customers
  - `int front` – Index of the frontmost customer (next to be served)
  - `int rear` – Index of the most recently added customer
  - `int count` – Current number of waiting customers (`0` to `50`)
  - `int nextToken` – Next unique token number to assign

---

## Menu Options

1. **Add Customer (Enqueue)** – Add a customer with name and ticket count; assigns a unique token (`101+`).
2. **Serve Next Customer (Dequeue)** – Serve and remove the front customer in FIFO order.
3. **Display Waiting Customers** – Show a formatted table of all waiting customers from front to rear.
4. **Show Next Customer (Peek)** – View the front customer without removing them from the queue.
5. **Search Customer by Token** – Find a waiting customer and their 1-based queue position by token number.
6. **Cancel Customer Token** – Remove a specific waiting customer by token while preserving FIFO order.
7. **Count Waiting Customers** – Display the total number of waiting customers.
8. **Check Queue Status** – Show capacity, waiting count, available slots, queue state (`EMPTY`/`ACTIVE`/`FULL`), `front`, `rear`, and `nextToken`.
9. **Exit** – Exit the simulator cleanly.

---

## Compilation and Execution (C99)

### Using GCC (Linux / macOS / Windows MinGW)

```bash
gcc -std=c99 -Wall -Wextra -pedantic main.c queue.c -o smartqueue
```

Run on **Windows**:

```powershell
.\smartqueue.exe
```

Run on **Linux / macOS**:

```bash
./smartqueue
```

### Using Clang

```bash
clang -std=c99 -Wall -Wextra -pedantic main.c queue.c -o smartqueue
```

### Running in VS Code Terminal

1. Open the project folder (`SmartQueue-Ticket-Counter-Management-System-`) in **VS Code**.
2. Open the integrated terminal (`Ctrl + ~` or **Terminal → New Terminal**).
3. Compile using:
   ```powershell
   gcc -std=c99 -Wall -Wextra main.c queue.c -o smartqueue.exe
   ```
4. Execute the program:
   ```powershell
   .\smartqueue.exe
   ```

---

## Documentation

- [Algorithms & Complexity Analysis](documentation/algorithm.md)
- [Program Flowcharts](documentation/flowchart.md)
- [Viva Questions & Answers (28 Q&As)](documentation/viva_questions.md)
