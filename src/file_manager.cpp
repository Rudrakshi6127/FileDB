
#include "file_manager.h"

#include <fstream>
#include <filesystem>

FileManager::FileManager(const std::string& name)
    : fileName(name) {
}

// Read all records from the database file
bool FileManager::loadAll(std::vector<Record>& records) {
    std::ifstream file(fileName);

    if (!file.is_open()) {
        // A database file that doesn't exist yet is treated as empty
        if (!std::filesystem::exists(fileName)) {
            records.clear();
            return true;
        }

        return false;
    }

    std::vector<Record> loadedRecords;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        Record record;

        if (!Record::deserialize(line, record)) {
            return false;
        }

        loadedRecords.push_back(record);
    }

    if (file.bad()) {
        return false;
    }

    records = loadedRecords;
    return true;
}

// Append a new record to the database file
bool FileManager::appendRecord(const Record& record) {
    std::ofstream file(fileName, std::ios::app);

    if (!file.is_open()) {
        return false;
    }

    file << record.serialize() << '\n';
    file.flush();

    return file.good();
}

// Rewrite the complete database file
bool FileManager::saveAll(const std::vector<Record>& records) {
    std::string tempFileName = fileName + ".tmp";

    {
        std::ofstream file(tempFileName, std::ios::trunc);

        if (!file.is_open()) {
            return false;
        }

        for (const Record& record : records) {
            file << record.serialize() << '\n';
        }

        file.flush();

        if (!file.good()) {
            return false;
        }
    }

    // Replace the old database file with the temporary file
    std::error_code error;

    std::filesystem::rename(tempFileName, fileName, error);

    return !error;
}
