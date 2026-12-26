
#include "database.h"

#include <iostream>

int main() {
    // Create a database using a separate example file
    Database database("data/example_database.txt");

    if (!database.isReady()) {
        std::cout << "Database initialization failed.\n";
        return 1;
    }

    // Create sample records
    Record student1(101, "Aarav Sharma", "Computer Engineering");
    Record student2(102, "Riya Mehta", "Data Science");

    database.createRecord(student1);
    database.createRecord(student2);

    // Search for a record
    Record result;

    if (database.searchRecord(101, result)) {
        std::cout << "Record found:\n";
        std::cout << "ID: " << result.id << "\n";
        std::cout << "Name: " << result.name << "\n";
        std::cout << "Course: " << result.course << "\n";
    }

    // Display all records
    std::cout << "\nAll database records:\n";

    for (const Record& record : database.readAll()) {
        std::cout << record.id << " | "
                  << record.name << " | "
                  << record.course << "\n";
    }

    return 0;
}
