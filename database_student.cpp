#include <algorithm>
#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Student {
    int id{};
    string name;
    double gpa{};
};

void printStudent(const Student& student) {
    cout << "ID: " << student.id
         << " | Name: " << student.name
         << " | GPA: " << student.gpa << '\n';
}

// AVL tree: sorts students by ID
class AVLTree {
private:
    struct Node {
        Student student;
        Node* left{nullptr};
        Node* right{nullptr};
        int height{1};

        explicit Node(const Student& value) : student(value) {}
    };

    Node* root{nullptr};

    static int height(Node* node) { 
        if (node) {
            return node->height;
        }
        return 0;
    }

    static int balanceFactor(Node* node) {
        if (node) {
            return height(node->left) - height(node->right);
        }
        return 0;
    }

    static void updateHeight(Node* node) {
        node->height = 1 + max(height(node->left), height(node->right));
    }

    static Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* middle = x->right;
        x->right = y;
        y->left = middle;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    static Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* middle = y->left;
        y->left = x;
        x->right = middle;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    static Node* insert(Node* node, const Student& student) {
        if (!node) { 
            return new Node(student);
        }

        if (student.id < node->student.id) {
            node->left = insert(node->left, student);
        } else if (student.id > node->student.id) {
            node->right = insert(node->right, student);
        } else {
            node->student = student; // Update an existing ID
            return node;
        }

        updateHeight(node);
        int balance = balanceFactor(node);

        if (balance > 1 && student.id < node->left->student.id) {
            return rotateRight(node);
        }
        if (balance < -1 && student.id > node->right->student.id) {
            return rotateLeft(node);
        }
        if (balance > 1 && student.id > node->left->student.id) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && student.id < node->right->student.id) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    static Node* find(Node* node, int id) {
        if (!node || node->student.id == id) {
            return node;
        }
        if (id < node->student.id) {
            return find(node->left, id);
        }
        return find(node->right, id);
    }

    static void inOrder(Node* node) {
        if (!node) {
            return;
        }
        inOrder(node->left);
        printStudent(node->student);
        inOrder(node->right);
    }

    static void destroy(Node* node) {
        if (!node) {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~AVLTree() { destroy(root); }

    void insert(const Student& student) { root = insert(root, student); }

    Student* find(int id) {
        Node* result = find(root, id);
        if (result) {
            return &result->student;
        }
        return nullptr;
    }

    void displayInOrder() const {
        if (!root) {
            cout << "No students found.\n";
            return;
        }
        inOrder(root);
    }
};

// Max-heap: shows the student with the highest GPA first
struct GPACompare {
    bool operator()(const Student& a, const Student& b) const {
        if (a.gpa == b.gpa) { 
        return a.id > b.id;
        }
        return a.gpa < b.gpa;
    }
};

// Linked-list queue
class RegistrationQueue {
private:
    struct Node {
        Student student;
        Node* next{nullptr};

        explicit Node(const Student& value) : student(value) {}
    };

    Node* head{nullptr};
    Node* tail{nullptr};

public:
    ~RegistrationQueue() {
        while (head) {
            Node* nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
        }
        tail = nullptr;
    }

    bool empty() const {
        return head == nullptr;
    }

    void enqueue(const Student& student) {
        Node* newNode = new Node(student);

        if (tail) {
            tail->next = newNode;
        } else {
            head = newNode;
        }
        tail = newNode;
    }

    const Student& front() const {
        return head->student;
    }

    void dequeue() {
        Node* nodeToDelete = head;
        head = head->next;

        if (!head) {
            tail = nullptr;
        }
        delete nodeToDelete;
    }
};

class StudentDatabase {
private:
    AVLTree studentsById;
    priority_queue<Student, vector<Student>, GPACompare> gpaHeap;
    RegistrationQueue registrationQueue;
    unordered_map<int, Student> studentsByHash;

public:
    void addStudent(const Student& student) {
        studentsById.insert(student);
        studentsByHash[student.id] = student;

        gpaHeap.push(student);
        cout << "Student saved.\n";
    }

    void findStudent(int id) const {
        auto it = studentsByHash.find(id);
        if (it == studentsByHash.end()) {
            cout << "Student not found.\n";
            return;
        }
        printStudent(it->second);
    }

    void showStudentsSortedById() const {
        cout << "\nStudents sorted by ID (AVL tree):\n";
        studentsById.displayInOrder();
    }

    void showTopStudent() {
        while (!gpaHeap.empty()) {
            const Student& top = gpaHeap.top();
            auto it = studentsByHash.find(top.id);
            if ((it != studentsByHash.end()) && (it->second.gpa == top.gpa)) {
                cout << "\nHighest GPA (heap):\n";
                printStudent(top);
                return;
            }
            gpaHeap.pop();
        }
        cout << "No students in the GPA heap.\n";
    }

    void enqueueRegistration(const Student& student) {
        registrationQueue.enqueue(student);
        cout << "Student added to the registration queue.\n";
    }

    void processNextRegistration() {
        if (registrationQueue.empty()) {
            cout << "Registration queue is empty.\n";
            return;
        }
        cout << "Processing registration for:\n";
        printStudent(registrationQueue.front());
        registrationQueue.dequeue();
    }
};

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        cout << "Please enter a valid integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readGPA() {
    double gpa;
    while (true) {
        cout << "GPA (0.0 - 4.0): ";
        if ((cin >> gpa) && (gpa >= 0.0) && (gpa <= 4.0)) {
            return gpa;
        }
        cout << "Please enter a GPA from 0.0 to 4.0.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

Student readStudent() {
    Student student;
    student.id = readInt("Student ID: ");
    cout << "Student name: ";
    cin >> ws;
    getline(cin, student.name);
    student.gpa = readGPA();
    return student;
}

void printMenu() {
    cout << "\n=== Student Database ===\n"
         << "1. Add or update student\n"
         << "2. Find student by ID\n"
         << "3. Display students sorted by ID\n"
         << "4. Show highest GPA\n"
         << "5. Register student to meeting queue\n"
         << "6. Process next meeting in queue\n"
         << "0. Exit\n";
}

int main() {
    StudentDatabase database;
    int choice;

    do {
        printMenu();
        choice = readInt("Choose an option: ");

        switch (choice) {
            case 1:
                database.addStudent(readStudent());
                break;
            case 2:
                database.findStudent(readInt("Enter student ID: "));
                break;
            case 3:
                database.showStudentsSortedById();
                break;
            case 4:
                database.showTopStudent();
                break;
            case 5:
                database.enqueueRegistration(readStudent());
                break;
            case 6:
                database.processNextRegistration();
                break;
            case 0:
                cout << "Closing Program\n";
                break;
            default:
                cout << "Invalid option.\n";
        }
    } while (choice != 0);

    return 0;
}
