
#ifndef INDEX_MANAGER_H
#define INDEX_MANAGER_H

#include "record.h"

#include <unordered_map>
#include <vector>

class IndexManager {
private:
    std::unordered_map<int, size_t> index;

public:
    // Build the index using all existing records
    void buildIndex(const std::vector<Record>& records);

    // Find the position of a record using its ID
    bool findRecord(int id, size_t& position) const;

    // Add or update an index entry
    void addToIndex(int id, size_t position);

    // Remove an index entry
    void removeFromIndex(int id);

    // Clear the complete index
    void clearIndex();

    // Return the number of indexed records
    size_t size() const;
};

#endif
