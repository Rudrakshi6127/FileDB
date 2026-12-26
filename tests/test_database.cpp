
#include "database.h"

#include <iostream>
#include <cstdio>
#include <thread>
#include <vector>
#include <atomic>

using namespace std;

int main() {
    const string testFile = "data/test_database.txt";

    // Start with a clean test file
    remove(testFile.c_str());

    int passed = 0;
    int failed = 0;

    auto check = [&](bool condition, const string& testName) {
        if (condition) {
            cout << "[PASSED] " << testName << "\n";
            passed++;
        } else {
            cout << "[FAILED] " << testName << "\n";
            failed++;
        }
    };

    {
        Database database(testFile);

        check(database.isReady(), "Database initialization");

        // CREATE
        Record first(1, "Alice Smith", "Computer Engineering");

        check(database.createRecord(first),
              "Create a new record");

        check(!database.createRecord(first),
              "Reject duplicate record ID");

        // READ
        Record result;

        check(database.readRecord(1, result) &&
              result.name == "Alice Smith",
              "Read an existing record");

        check(!database.readRecord(99, result),
              "Handle a missing record");

        // SEARCH
        check(database.searchRecord(1, result),
              "Search using record ID");

        // UPDATE
        Record updated(1, "Alice Brown", "Data Science");

        check(database.updateRecord(1, updated),
              "Update an existing record");

        check(database.readRecord(1, result) &&
              result.name == "Alice Brown",
              "Verify updated record");

        // DELETE
        check(database.deleteRecord(1),
              "Delete an existing record");

        check(!database.readRecord(1, result),
              "Verify deleted record is unavailable");

        // PERSISTENCE
        check(database.createRecord(
                  Record(2, "Bob Kumar", "Mathematics")),
              "Create record for persistence test");
    }

    {
        Database database(testFile);
        Record result;

        check(database.isReady() &&
              database.readRecord(2, result) &&
              result.name == "Bob Kumar",
              "Load saved record after reopening database");
    }

    // CONCURRENT ACCESS
    {
        const string concurrentFile = "data/concurrent_test.txt";
        remove(concurrentFile.c_str());

        Database database(concurrentFile);
        atomic<int> successCount(0);

        vector<thread> workers;

        for (int i = 1; i <= 10; i++) {
            workers.emplace_back([&database, &successCount, i]() {
                if (database.createRecord(
                        Record(100 + i, "Student", "Engineering"))) {
                    successCount++;
                }
            });
        }

        for (thread& worker : workers) {
            worker.join();
        }

        check(successCount == 10 &&
              database.readAll().size() == 10,
              "Concurrent record creation");

        remove(concurrentFile.c_str());
    }

    remove(testFile.c_str());

    cout << "\n===== TEST SUMMARY =====\n";
    cout << "Passed: " << passed << "\n";
    cout << "Failed: " << failed << "\n";

    return failed == 0 ? 0 : 1;
}
