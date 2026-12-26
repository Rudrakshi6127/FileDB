
#include "database.h"

#include <iostream>
#include <limits>

using namespace std;

// Read an integer safely
int getInteger() {
    int value;

    while (!(cin >> value)) {
        cout << "Invalid input. Enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

// Display one record
void displayRecord(const Record& record) {
    cout << "\nID: " << record.id
         << "\nName: " << record.name
         << "\nCourse: " << record.course << "\n";
}

int main() {
    Database database("data/database.txt");

    if (!database.isReady()) {
        cout << "Error: Could not load the database.\n";
        return 1;
    }

    int choice;

    do {
        cout << "\n===== FILE-BASED DATABASE SYSTEM =====\n";
        cout << "1. Create Record\n";
        cout << "2. Read/Search Record\n";
        cout << "3. Display All Records\n";
        cout << "4. Update Record\n";
        cout << "5. Delete Record\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        choice = getInteger();

        if (choice == 1) {
            int id;
            string name, course;

            cout << "Enter ID: ";
            id = getInteger();

            cout << "Enter name: ";
            getline(cin, name);

            cout << "Enter course: ";
            getline(cin, course);

            if (database.createRecord(Record(id, name, course))) {
                cout << "Record created successfully!\n";
            } else {
                cout << "Could not create record. Check the ID or input.\n";
            }
        }

        else if (choice == 2) {
            int id;
            Record record;

            cout << "Enter ID to search: ";
            id = getInteger();

            if (database.searchRecord(id, record)) {
                displayRecord(record);
            } else {
                cout << "Record not found.\n";
            }
        }

        else if (choice == 3) {
            vector<Record> records = database.readAll();

            if (records.empty()) {
                cout << "No records available.\n";
            } else {
                cout << "\n===== ALL RECORDS =====\n";

                for (const Record& record : records) {
                    displayRecord(record);
                }
            }
        }

        else if (choice == 4) {
            int id;
            string name, course;

            cout << "Enter ID to update: ";
            id = getInteger();

            cout << "Enter new name: ";
            getline(cin, name);

            cout << "Enter new course: ";
            getline(cin, course);

            if (database.updateRecord(id, Record(id, name, course))) {
                cout << "Record updated successfully!\n";
            } else {
                cout << "Could not update record.\n";
            }
        }

        else if (choice == 5) {
            int id;

            cout << "Enter ID to delete: ";
            id = getInteger();

            if (database.deleteRecord(id)) {
                cout << "Record deleted successfully!\n";
            } else {
                cout << "Record not found or could not be deleted.\n";
            }
        }

        else if (choice == 0) {
            cout << "Exiting database system. Goodbye!\n";
        }

        else {
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}
