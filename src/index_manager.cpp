
#include "index_manager.h"

// Build the index using all existing records
void IndexManager::buildIndex(const std::vector<Record>& records) {
    index.clear();

    for (size_t i = 0; i < records.size(); i++) {
        index[records[i].id] = i;
    }
}

// Find a record using its ID
bool IndexManager::findRecord(int id, size_t& position) const {
    auto it = index.find(id);

    if (it == index.end()) {
        return false;
    }

    position = it->second;
    return true;
}

// Add or update an index entry
void IndexManager::addToIndex(int id, size_t position) {
    index[id] = position;
}

// Remove an index entry
void IndexManager::removeFromIndex(int id) {
    index.erase(id);
}

// Clear the complete index
void IndexManager::clearIndex() {
    index.clear();
}

// Return the number of indexed records
size_t IndexManager::size() const {
    return index.size();
}
