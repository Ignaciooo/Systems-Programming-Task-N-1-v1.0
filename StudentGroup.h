#pragma once
#include "lib.h"
#include "Student.h"

template <typename Container>
class StudentGroup {
    Container students;

    static bool isFailed(const Student &s, Method m) {
        return s.finalGrade(m) < PASS_MARK;
    }

public:
    static constexpr double PASS_MARK = 5.0;

    void add(Student s) { students.push_back(std::move(s)); }
    size_t size() const { return students.size(); }
    bool empty() const { return students.empty(); }
    const Container &all() const { return students; }

    size_t load(const string &path) {
        std::ifstream file(path);
        if (!file) throw std::ios_base::failure("Cannot open file for reading: " + path);

        std::stringstream buffer;
        buffer << file.rdbuf();
        file.close();

        string header;
        std::getline(buffer, header);

        size_t skipped = 0;
        while (true) {
            Student s;
            if (buffer >> s) {
                students.push_back(std::move(s));
            } else if (buffer.eof()) {
                break;
            } else {
                buffer.clear();
                ++skipped;
            }
        }
        return skipped;
    }

    void save(const string &path) const {
        std::ofstream out(path);
        if (!out) throw std::ios_base::failure("Cannot open file for writing: " + path);

        std::ostringstream buffer;
        Student::printHeaderBothTo(buffer);
        for (const Student &s : students) buffer << s << '\n';
        out << buffer.str();
        out.flush();
        if (!out) throw std::ios_base::failure("Write failed: " + path);
    }

    // Strategy 1

    // loops
    void splitCopyLoops(Method m, StudentGroup &failed, StudentGroup &passed) const {
        for (const Student &s : students) {
            if (isFailed(s, m)) failed.students.push_back(s);
            else                passed.students.push_back(s);
        }
    }

    // <algorithm>
    void splitCopyAlgo(Method m, StudentGroup &failed, StudentGroup &passed) const {
        std::copy_if(students.begin(), students.end(), std::back_inserter(failed.students),
                     [m](const Student &s) { return isFailed(s, m); });
        std::remove_copy_if(students.begin(), students.end(), std::back_inserter(passed.students),
                            [m](const Student &s) { return isFailed(s, m); });
    }

    // Strategy 2

    StudentGroup splitMoveLoops(Method m) {
        StudentGroup failed;
        auto it = students.begin();
        while (it != students.end()) {
            if (isFailed(*it, m)) {
                failed.students.push_back(std::move(*it));
                it = students.erase(it);
            } else {
                ++it;
            }
        }
        return failed;
    }

    StudentGroup splitMoveAlgo(Method m) {
        StudentGroup failed;
        auto firstFailed = std::partition(students.begin(), students.end(),
            [m](const Student &s) { return !isFailed(s, m); });
        failed.students.assign(std::make_move_iterator(firstFailed),
                               std::make_move_iterator(students.end()));
        students.erase(firstFailed, students.end());
        return failed;
    }
};
