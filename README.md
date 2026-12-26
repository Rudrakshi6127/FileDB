
# FileDB — File-Based Database System

A C++17 file-based database application that provides persistent record storage, CRUD operations, ID-based indexing, searching, serialization, and basic thread synchronization.

## Overview

FileDB is a student-record management system built using C++17.

It stores records in a local text file and allows users to create, read, search, update, and delete records through an interactive command-line interface.

## Features

- Create student records.
- Read individual records.
- Display all records.
- Update existing records.
- Delete records.
- Search records using unique IDs.
- Persistent file-based storage.
- Record serialization and deserialization.
- ID-based indexing using `unordered_map`.
- Thread synchronization using `std::mutex`.
- Automated unit testing.
- CMake-based build configuration.

## Technologies Used

- C++17
- STL
- File I/O
- CMake
- Mutex and Threads
- Git and GitHub

## Project Structure

```text
FileDB/
├── include/
│   ├── record.h
│   ├── database.h
│   ├── file_manager.h
│   └── index_manager.h
├── src/
│   ├── database.cpp
│   ├── file_manager.cpp
│   ├── index_manager.cpp
│   └── main.cpp
├── tests/
│   └── test_database.cpp
├── examples/
│   └── usage_example.cpp
├── docs/
│   └── documentation.md
├── data/
│   └── .gitkeep
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Build Instructions

Requirements:
- C++17-compatible compiler
- CMake 3.12 or later
- Thread support

Configure:

```bash
cmake -S . -B build
```

Build:

```bash
cmake --build build
```

## Run the Application

```bash
./build/filedb
```

## Run Unit Tests

```bash
./build/unit_tests
```

## Run the Usage Example

```bash
./build/usage_example
```

## Database Operations

| Operation | Description |
|---|---|
| Create | Add a new student record |
| Read | Retrieve a record by ID |
| Search | Find a record using the index |
| Update | Modify an existing record |
| Delete | Remove a record |
| Display All | Show all stored records |

## Storage Format

Records are stored in:

`data/database.txt`

Example:

```text
101 "Aarav Sharma" "Computer Engineering"
```

The database loads existing records when the application starts.

## Testing

The automated test suite checks:

- Database initialization
- Record creation
- Duplicate ID rejection
- Record retrieval
- Searching
- Record updates
- Record deletion
- Persistence after reopening
- Concurrent record creation

Latest test result: **13 passed, 0 failed.**

## Concurrency

A mutex protects operations performed by threads sharing the same Database instance.

The current implementation does not provide cross-process file locking.

## Documentation

Detailed technical documentation is available in:

`docs/documentation.md`

## Author

Developed as a C++17 file-based database system project.
