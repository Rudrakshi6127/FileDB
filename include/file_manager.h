
#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "record.h"

#include <string>
#include <vector>

class FileManager {
private:
    std::string fileName;

public:
    // Constructor
    FileManager(const std::string& name);

    // Read all records from the file
    bool loadAll(std::vector<Record>& records);

    // Append a new record
    bool appendRecord(const Record& record);

    // Rewrite the file with updated records
    bool saveAll(const std::vector<Record>& records);
};

#endif
