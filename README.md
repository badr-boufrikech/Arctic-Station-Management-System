# ArcticStock — Arctic Research Station Management System

A C++ console-based inventory management and audit system designed to track essential resources in an Arctic research station.

The application provides resource monitoring, stock consumption management, inventory sorting, persistent data storage, and timestamped activity logging.

## Features

- Load and manage resources from an external data file.
- Classify resources into vital, technical, and consumable categories.
- Monitor inventory levels and resource specifications.
- Manage resource consumption with stock validation.
- Sort resources by quantity using efficient sorting algorithms.
- Automatically save inventory changes to persistent storage.
- Record operations and errors in a timestamped activity log.
- Handle invalid input and file errors through exception handling.

## Technologies and Concepts

- C++17
- Standard Template Library (STL)
- Dynamic containers (std::vector)
- Sorting algorithms (std::sort)
- Structures, unions, and enumerations
- Pointers and references
- File handling and data persistence
- Exception handling and input validation
- Activity logging

## Project Structure

| File | Description |
|------|-------------|
| main.cpp | Application source code |
| database1.txt | Sample inventory data |
| README.md | Project documentation |
| .gitignore | Git exclusion rules |

## Build and Run

A C++17-compatible compiler is required.

### Compilation

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o ArcticStock
```

### Linux / macOS

```bash
./ArcticStock
```

### Windows

```bash
ArcticStock.exe
```

Make sure database1.txt is located in the working directory when running the application.

## Application Menu

1. Display inventory
2. Consume a resource
3. Sort resources by quantity
4. Exit the application

The application interface is currently in French.

## Data Persistence and Logging

Inventory changes are automatically saved to database1.txt.

The application generates a journal_bord.txt file containing timestamped records of operations and errors.

The provided inventory contains fictional data for demonstration purposes.

## Project Background

Originally developed as an academic C++ project at Université de Moncton, ArcticStock was subsequently enhanced to improve scalability, algorithmic efficiency, reliability, and data persistence.

## Author

**Badr Boufrikech**

Applied Computer Science — Co-op Program

Université de Moncton, Canada
