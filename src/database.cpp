
#include "database.h"

#include <unordered_set>

// Constructor: load existing records and build the index
Database::Database(const std::string& fileName)
    : fileManager(fileName), ready(false) {

    std::lock_guard<std::mutex> lock(databaseMutex);

    if (!fileManager.loadAll(records)) {
        return;
    }

    // Check for duplicate IDs in the stored file
    std::unordered_set<int> ids;

    for (const Record& record : records) {
        if (record.id <= 0 || !ids.insert(record.id).second) {
            records.clear();
            return;
        }
    }

    indexManager.buildIndex(records);
    ready = true;
}

// Check whether the database loaded successfully
bool Database::isReady() const {
    std::lock_guard<std::mutex> lock(databaseMutex);
    return ready;
}

// Create a new record
bool Database::createRecord(const Record& record) {
    std::lock_guard<std::mutex> lock(databaseMutex);

    if (!ready || record.id <= 0 ||
        record.name.empty() || record.course.empty()) {
        return false;
    }

    size_t position;

    // Do not allow duplicate IDs
    if (indexManager.findRecord(record.id, position)) {
        return false;
    }

    // Save to file before updating memory
    if (!fileManager.appendRecord(record)) {
        return false;
    }

    records.push_back(record);
    indexManager.addToIndex(record.id, records.size() - 1);

    return true;
}

// Read a record using its ID
bool Database::readRecord(int id, Record& result) const {
    std::lock_guard<std::mutex> lock(databaseMutex);

    if (!ready) {
        return false;
    }

    size_t position;

    if (!indexManager.findRecord(id, position)) {
        return false;
    }

    result = records[position];
    return true;
}

// Read all records
std::vector<Record> Database::readAll() const {
    std::lock_guard<std::mutex> lock(databaseMutex);

    if (!ready) {
        return {};
    }

    return records;
}

// Update an existing record
bool Database::updateRecord(int id, const Record& updatedRecord) {
    std::lock_guard<std::mutex> lock(databaseMutex);

    if (!ready || updatedRecord.id != id ||
        updatedRecord.name.empty() || updatedRecord.course.empty()) {
        return false;
    }

    size_t position;

    if (!indexManager.findRecord(id, position)) {
        return false;
    }

    std::vector<Record> updatedRecords = records;
    updatedRecords[position] = updatedRecord;

    if (!fileManager.saveAll(updatedRecords)) {
        return false;
    }

    records = updatedRecords;
    indexManager.buildIndex(records);

    return true;
}

// Delete a record
bool Database::deleteRecord(int id) {
    std::lock_guard<std::mutex> lock(databaseMutex);

    if (!ready) {
        return false;
    }

    size_t position;

    if (!indexManager.findRecord(id, position)) {
        return false;
    }

    std::vector<Record> updatedRecords = records;
    updatedRecords.erase(updatedRecords.begin() + position);

    if (!fileManager.saveAll(updatedRecords)) {
        return false;
    }

    records = updatedRecords;
    indexManager.buildIndex(records);

    return true;
}

// Search for a record using its ID
bool Database::searchRecord(int id, Record& result) const {
    return readRecord(id, result);
}
