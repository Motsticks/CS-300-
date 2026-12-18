
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

// Stores information about one course.
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};

// Represents one node in the AVL tree.
struct Node {
    Course course;
    Node* left;
    Node* right;
    int height;

    Node(Course newCourse) {
        course = newCourse;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

class CourseTree {
private:
    Node* root;

    int getHeight(Node* node) {
        if (node == nullptr) {
            return 0;
        }
        return node->height;
    }

    int getBalance(Node* node) {
        if (node == nullptr) {
            return 0;
        }
        return getHeight(node->left) - getHeight(node->right);
    }

    // Performs a right rotation.
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        y->height = 1 + max(getHeight(y->left),
                            getHeight(y->right));

        x->height = 1 + max(getHeight(x->left),
                            getHeight(x->right));

        return x;
    }

    // Performs a left rotation.
    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        x->height = 1 + max(getHeight(x->left),
                            getHeight(x->right));

        y->height = 1 + max(getHeight(y->left),
                            getHeight(y->right));

        return y;
    }

    // Inserts a course while keeping the AVL tree balanced.
    Node* insertNode(Node* node, Course course, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node(course);
        }

        if (course.courseNumber < node->course.courseNumber) {
            node->left = insertNode(node->left, course, inserted);
        }
        else if (course.courseNumber > node->course.courseNumber) {
            node->right = insertNode(node->right, course, inserted);
        }
        else {
            return node;
        }

        node->height = 1 + max(getHeight(node->left),
                               getHeight(node->right));

        int balance = getBalance(node);

        // Left Left case.
        if (balance > 1 &&
            course.courseNumber < node->left->course.courseNumber) {
            return rotateRight(node);
        }

        // Right Right case.
        if (balance < -1 &&
            course.courseNumber > node->right->course.courseNumber) {
            return rotateLeft(node);
        }

        // Left Right case.
        if (balance > 1 &&
            course.courseNumber > node->left->course.courseNumber) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // Right Left case.
        if (balance < -1 &&
            course.courseNumber < node->right->course.courseNumber) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    // Searches the tree for a course number.
    Node* searchNode(Node* node, string courseNumber) {
        if (node == nullptr ||
            node->course.courseNumber == courseNumber) {
            return node;
        }

        if (courseNumber < node->course.courseNumber) {
            return searchNode(node->left, courseNumber);
        }

        return searchNode(node->right, courseNumber);
    }

    // Prints courses in alphanumeric order.
    void printInOrder(Node* node) {
        if (node == nullptr) {
            return;
        }

        printInOrder(node->left);

        cout << node->course.courseNumber << ", "
             << node->course.courseName << endl;

        printInOrder(node->right);
    }

    // Releases the memory used by the tree.
    void deleteTree(Node* node) {
        if (node == nullptr) {
            return;
        }

        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    CourseTree() {
        root = nullptr;
    }

    ~CourseTree() {
        clear();
    }

    void clear() {
        deleteTree(root);
        root = nullptr;
    }

    bool insert(Course course) {
        bool inserted = false;
        root = insertNode(root, course, inserted);
        return inserted;
    }

    Course* search(string courseNumber) {
        Node* result = searchNode(root, courseNumber);

        if (result == nullptr) {
            return nullptr;
        }

        return &result->course;
    }

    void printCourses() {
        printInOrder(root);
    }
};

// Removes extra spaces from course information.
string trim(string value) {
    size_t first = value.find_first_not_of(" \t\r\n");

    if (first == string::npos) {
        return "";
    }

    size_t last = value.find_last_not_of(" \t\r\n");

    return value.substr(first, last - first + 1);
}

// Converts course numbers to uppercase.
string toUpperCase(string value) {
    transform(value.begin(), value.end(), value.begin(),
        [](unsigned char c) {
            return static_cast<char>(toupper(c));
        });

    return value;
}

// Splits a CSV line into individual fields.
vector<string> splitLine(string line) {
    vector<string> fields;
    string field;
    stringstream stream(line);

    while (getline(stream, field, ',')) {
        fields.push_back(trim(field));
    }

    return fields;
}

// Loads course information from the CSV file.
bool loadCourses(string fileName, CourseTree& courseTree) {
    ifstream inputFile(fileName);

    if (!inputFile.is_open()) {
        cout << "Error: Unable to open the file." << endl;
        cout << "Check the file name and location." << endl;
        return false;
    }

    courseTree.clear();

    string line;
    int coursesLoaded = 0;

    while (getline(inputFile, line)) {
        if (trim(line).empty()) {
            continue;
        }

        vector<string> fields = splitLine(line);

        if (fields.size() < 2 ||
            fields[0].empty() ||
            fields[1].empty()) {
            cout << "Warning: Skipping an invalid course record."
                 << endl;
            continue;
        }

        Course course;
        course.courseNumber = toUpperCase(fields[0]);
        course.courseName = fields[1];

        // Store any prerequisites listed in the CSV file.
        for (size_t i = 2; i < fields.size(); i++) {
            if (!fields[i].empty()) {
                course.prerequisites.push_back(
                    toUpperCase(fields[i]));
            }
        }

        if (courseTree.insert(course)) {
            coursesLoaded++;
        }
        else {
            cout << "Warning: Duplicate course "
                 << course.courseNumber << " was skipped."
                 << endl;
        }
    }

    inputFile.close();

    if (coursesLoaded == 0) {
        cout << "Error: No courses were loaded." << endl;
        return false;
    }

    cout << coursesLoaded << " courses loaded successfully."
         << endl;

    return true;
}

// Displays information about one course.
void printCourseInformation(string courseNumber,
                             CourseTree& courseTree) {
    courseNumber = toUpperCase(trim(courseNumber));

    Course* course = courseTree.search(courseNumber);

    if (course == nullptr) {
        cout << "Course not found: " << courseNumber << endl;
        return;
    }

    cout << course->courseNumber << ", "
         << course->courseName << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    }
    else {
        cout << "Prerequisites:" << endl;

        for (size_t i = 0;
             i < course->prerequisites.size(); i++) {

            string prerequisiteCode =
                course->prerequisites[i];

            Course* prerequisite =
                courseTree.search(prerequisiteCode);

            if (prerequisite != nullptr) {
                cout << "  " << prerequisite->courseNumber
                     << ", " << prerequisite->courseName
                     << endl;
            }
            else {
                cout << "  " << prerequisiteCode
                     << " (course information unavailable)"
                     << endl;
            }
        }
    }
}

// Displays the program menu.
void displayMenu() {
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << "What would you like to do? ";
}

int main() {
    CourseTree courseTree;
    bool dataLoaded = false;
    string choice;

    cout << "Welcome to the course planner." << endl;

    while (true) {
        displayMenu();

        getline(cin, choice);

        if (choice == "1") {
            string fileName;

            cout << "Enter the course data file name: ";
            getline(cin, fileName);

            if (loadCourses(fileName, courseTree)) {
                dataLoaded = true;
            }
            else {
                dataLoaded = false;
            }
        }
        else if (choice == "2") {
            if (!dataLoaded) {
                cout << "Please load the course data first."
                     << endl;
            }
            else {
                cout << "Here is a sample schedule:" << endl;
                courseTree.printCourses();
            }
        }
        else if (choice == "3") {
            if (!dataLoaded) {
                cout << "Please load the course data first."
                     << endl;
            }
            else {
                string courseNumber;

                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);

                printCourseInformation(courseNumber, courseTree);
            }
        }
        else if (choice == "9") {
            cout << "Thank you for using the course planner!"
                 << endl;
            break;
        }
        else {
            cout << choice << " is not a valid option."
                 << endl;
        }

        cout << endl;
    }

    return 0;
}
