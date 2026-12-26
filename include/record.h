
#ifndef RECORD_H
#define RECORD_H

#include <string>
#include <sstream>
#include <iomanip>

struct Record {
    int id;
    std::string name;
    std::string course;

    Record() : id(0), name(""), course("") {}

    Record(int recordId, const std::string& recordName,
           const std::string& recordCourse)
        : id(recordId), name(recordName), course(recordCourse) {}

    // Convert a record into a storable text format
    std::string serialize() const {
        std::ostringstream output;

        output << id << " "
               << std::quoted(name) << " "
               << std::quoted(course);

        return output.str();
    }

    // Convert stored text back into a record
    static bool deserialize(const std::string& data, Record& record) {
        std::istringstream input(data);

        Record temp;

        if (!(input >> temp.id
                    >> std::quoted(temp.name)
                    >> std::quoted(temp.course))) {
            return false;
        }

        // Reject unexpected extra data
        input >> std::ws;

        if (!input.eof()) {
            return false;
        }

        record = temp;
        return true;
    }
};

#endif
