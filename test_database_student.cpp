#include <cassert>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>

// Rename the original program's main function so this test file can provide
// its own main function.
#define main studentDatabaseProgramMain
#include "database_student.cpp"
#undef main

using namespace std;

string captureOutput(const function<void()>& operation) {
    ostringstream capturedOutput;
    streambuf* originalBuffer = cout.rdbuf(capturedOutput.rdbuf());
    operation();
    cout.rdbuf(originalBuffer);
    return capturedOutput.str();
}

void testStudentLookup() {
    StudentDatabase database;
    database.addStudent({101, "Bob Smith", 3.8});

    string output = captureOutput([&]() {
        database.findStudent(101);
    });

    assert(output.find("ID: 101 | Name: Bob Smith | GPA: 3.8") != string::npos);
}

void testAVLOrdering() {
    StudentDatabase database;
    database.addStudent({102, "Alice Brown", 3.2});
    database.addStudent({101, "Bob Smith", 3.8});
    database.addStudent({103, "Carol Jones", 3.5});

    string output = captureOutput([&]() {
        database.showStudentsSortedById();
    });

    size_t id101 = output.find("ID: 101");
    size_t id102 = output.find("ID: 102");
    size_t id103 = output.find("ID: 103");

    assert(id101 != string::npos);
    assert(id102 != string::npos);
    assert(id103 != string::npos);
    assert(id101 < id102 && id102 < id103);
}

void testHighestGPA() {
    StudentDatabase database;
    database.addStudent({101, "Bob Smith", 3.8});
    database.addStudent({102, "Alice Brown", 3.2});
    database.addStudent({103, "Carol Jones", 3.5});

    string output = captureOutput([&]() {
        database.showTopStudent();
    });

    assert(output.find("ID: 101 | Name: Bob Smith | GPA: 3.8") != string::npos);
}

void testUpdatedRecord() {
    StudentDatabase database;
    database.addStudent({101, "Bob Smith", 2.0});
    database.addStudent({101, "Bob Smith", 4.0});

    string output = captureOutput([&]() {
        database.findStudent(101);
    });

    assert(output.find("ID: 101 | Name: Bob Smith | GPA: 4") != string::npos);
}

void testRegistrationQueue() {
    StudentDatabase database;
    database.enqueueRegistration({102, "Alice Brown", 3.2});
    database.enqueueRegistration({101, "Bob Smith", 3.8});

    string firstOutput = captureOutput([&]() {
        database.processNextRegistration();
    });
    string secondOutput = captureOutput([&]() {
        database.processNextRegistration();
    });
    string emptyOutput = captureOutput([&]() {
        database.processNextRegistration();
    });

    assert(firstOutput.find("ID: 102 | Name: Alice Brown | GPA: 3.2") != string::npos);
    assert(secondOutput.find("ID: 101 | Name: Bob Smith | GPA: 3.8") != string::npos);
    assert(emptyOutput.find("Registration queue is empty.") != string::npos);
}

int main() {
    testStudentLookup();
    cout << "PASS: Student lookup\n";

    testAVLOrdering();
    cout << "PASS: AVL ordering\n";

    testHighestGPA();
    cout << "PASS: Highest GPA\n";

    testUpdatedRecord();
    cout << "PASS: Student update\n";

    testRegistrationQueue();
    cout << "PASS: Registration queue FIFO and empty handling\n";

    cout << "\nALL C++ TESTS PASSED\n";
    return 0;
}
