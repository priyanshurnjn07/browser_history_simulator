# Browser History Simulator

A console-based browser history simulator developed in **C++** using a **Doubly Linked List**. It demonstrates how a browser can keep track of visited pages and support backward and forward navigation.

## Features

- **Visit Page:** Add a new webpage to the browsing history.
- **Back:** Navigate to the previously visited webpage.
- **Forward:** Move to the next webpage in the browsing history.
- **Current Page:** Display the currently active webpage.
- **Search History:** Search for a URL or part of a URL in the browsing history.
- **Display History:** View all visited webpages and identify the current page.
- **Clear History:** Delete all browsing history.

When a new page is visited after moving backward, the simulator removes the forward history, matching the usual behavior of a web browser.

## Data Structure

The project uses a **Doubly Linked List**. Each node stores:
- The webpage URL.
- A `prev` pointer to the previous page.
- A `next` pointer to the next page.

The `head`, `tail`, and `current` pointers track the history and active webpage.

## Time Complexity

Let **n** be the number of pages in the history and **k** be the number of forward-history pages removed when visiting a new page.

| Operation | Time Complexity |
|---|---|
| Back Navigation | O(1) |
| Forward Navigation | O(1) |
| Current Page | O(1) |
| Visit Page | O(k), O(1) when no forward history exists |
| Search History | O(n) |
| Display History | O(n) |
| Clear History | O(n) |

## Requirements

- A C++ compiler such as **G++**.
- C++11 or later.

## How to Run

Clone the repository:

```bash
git clone https://github.com/priyanshurnjn07/browser_history_simulator.git
cd browser_history_simulator
```

Compile the program:

```bash
g++ -std=c++11 main.cpp -o browser_history
```

Run on Linux or macOS:

```bash
./browser_history
```

Run on Windows:

```bash
browser_history.exe
```

## Menu Options

1. Visit Page
2. Back
3. Forward
4. Current Page
5. Search History
6. Display History
7. Clear History
8. Exit

## Concepts Practiced

- Doubly Linked Lists
- Pointers and node manipulation
- Dynamic memory allocation and deallocation
- Linked-list traversal
- Navigation and history management

## Author

**Priyanshu Ranjan**
