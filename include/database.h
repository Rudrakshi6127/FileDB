
#ifndef DATABASE_H
#define DATABASE_H

#include "record.h"
#include "file_manager.h"
#include "index_manager.h"

#include <string>
#include <vector>
#include <mutex>

class Database {
private:
    std::vector<Record> records;

    FileManager fileManager;
    IndexManager indexManager;

    // Protect database operations from simultaneous thread access
    mutable std::mutex databaseMutex;

    bool ready;

public:
    // Constructor
    explicit Database(const std::string& fileName = "data/database.txt");

    // Check whether the database loaded successfully
    bool isReady() const;

    // Create a new record
    bool createRecord(const Record& record);

    // Read a record using its ID
    bool readRecord(int id, Record& result) const;

    // Read all records
    std::vector<Record> readAll() const;

    // Update an existing record
    bool updateRecord(int id, const Record& updatedRecord);

    // Delete a record
    bool deleteRecord(int id);

    // Search for a record using its ID
    bool searchRecord(int id, Record& result) const;
};

#endif
