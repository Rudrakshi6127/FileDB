
# File-Based Database System

## 1. Introduction

The File-Based Database System is a C++17 application that stores and manages student records using file-based persistent storage.

It provides CRUD operations, record indexing, searching, data serialization, and basic thread synchronization.

## 2. Project Features

- Create new student records.
- Read individual records using their IDs.
- Display all stored records.
- Update existing records.
- Delete records.
- Search records using an ID-based index.
- Store records permanently in a text file.
- Serialize and deserialize records.
- Protect database operations using mutex-based synchronization.
- Validate operations through unit tests.

## 3. Record Structure

Each record contains three fields:

| Field | Description |
|---|---|
| ID | Unique student identifier |
| Name | Student's name |
| Course | Student's course |

Records are serialized into text using C++ stream operations and `std::quoted`, allowing names and courses to contain spaces.

## 4. Project Architecture

### Header Files

- `record.h`: Defines the Record structure and serialization functions.
- `database.h`: Declares the main Database class and CRUD operations.
- `file_manager.h`: Declares file reading and writing operations.
- `index_manager.h`: Declares record indexing operations.

### Source Files

- `database.cpp`: Implements database operations.
- `file_manager.cpp`: Handles persistent file storage.
- `index_manager.cpp`: Maintains the ID-based index.
- `main.cpp`: Provides the interactive command-line interface.

### Other Files

- `test_database.cpp`: Contains automated tests.
- `usage_example.cpp`: Demonstrates database usage.
- `CMakeLists.txt`: Configures the project build.
- `.gitignore`: Excludes generated files.

## 5. Storage and Serialization

Records are stored in:

`data/database.txt`

Each record occupies one line.

The serialization format stores the ID followed by the quoted name and course.

Example:

`101 "Aarav Sharma" "Computer Engineering"`

When the application starts, the FileManager loads existing records and the IndexManager rebuilds the record index.

## 6. Indexing and Searching

The IndexManager uses an `unordered_map` to associate each record ID with its position in the in-memory record collection.

This allows average-case O(1) lookup by ID.

The index is rebuilt after update and delete operations to keep record positions consistent.

## 7. Concurrency Considerations

The Database class uses `std::mutex` and `std::lock_guard` to protect operations on a shared Database instance.

This prevents multiple threads using the same instance from modifying its in-memory records and file simultaneously.

The current implementation does not provide operating-system-level file locking between separate processes or independent Database instances.

## 8. Building the Project

Requirements:

- C++17-compatible compiler
- CMake 3.12 or later
- Thread support

Build commands:

```bash
cmake -S . -B build
cmake --build build
```

## 9. Running the Application

```bash
./build/filedb
```

The application displays a menu with these operations:

1. Create Record
2. Read/Search Record
3. Display All Records
4. Update Record
5. Delete Record
0. Exit

## 10. Running Unit Tests

```bash
./build/unit_tests
```

Or use CTest:

```bash
cd build
ctest --output-on-failure
```

## 11. Running the Usage Example

```bash
./build/usage_example
```

The example creates sample student records, searches for a record, and displays stored records.

## 12. Error Handling

The application checks for:

- Duplicate record IDs.
- Invalid or non-positive IDs.
- Empty names and courses.
- Missing records.
- File opening and reading failures.
- Invalid stored record formats.
- Failed file-writing operations.

## 13. Limitations

- The database uses a text file rather than a relational database engine.
- Synchronization is limited to threads sharing one Database instance.
- Separate processes are not coordinated through an operating-system file lock.
- The index is maintained in memory and rebuilt when the database is opened.

## 14. Conclusion

This project demonstrates persistent record storage, CRUD operations, serialization, indexing, searching, file handling, and basic concurrency control using C++17.
