/*
 * ProjectTwo.cpp
 *
 *  Created on: Dec 1, 2026
 *      Author: Rolfe H. Green
 *
 *  Data structure:
 *  This program uses a conventional binary search tree, matching the Project One
 *  pseudocode. The caveat is the worst case. If courses are inserted in sorted order,
 *  an unbalanced tree degrades toward a linked list, search becomes O(n), and the
 *  load becomes O(n^2). A self-balancing tree (for example AVL or red-black) would
 *  keep insertions and searches at O(log n) and is the form I would use in the
 *  implementation.
 *
 *  Course list order:
 *  Option 2 prints courses in true alphanumeric order from an in-order walk of the
 *  tree, so CSCI300 comes before CSCI301. The sample program output showed CSCI301
 *  before CSCI300. The rubric asks for the list to be sorted properly, including
 *  the math courses.
 *
 *  Course information:
 *  Option 3 prints the course number and title, then each prerequisite's course
 *  number and title. The sample showed prerequisite numbers only. The directions
 *  require both the numbers and the titles.
 *
 *  AI Usage Acknowledgment:
 *  I used AI tools (Grok and ChatGPT) to help review the assignment and to walk
 *  through writing and checking this program. I typed the code in Eclipse, compiled
 *  it, and tested it. The binary search tree recommendation and the decisions above
 *  follow my Project One design.
 */

#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

// One course: its number, its title, and zero or more prerequisite course numbers.
struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;
};

// One node in the binary search tree.
struct Node {
    Course course;
    Node* left;
    Node* right;

    // An empty node has no children yet.
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // A node that already holds a course.
    Node(Course aCourse) : Node() {
        course = aCourse;
    }
};

class BinarySearchTree {
private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);
    void destroyTree(Node* node);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();

    void InOrder();
    void Insert(Course course);
    Course Search(string courseNumber);
    void Clear();
};

// The tree starts empty.
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

// Place a course in the tree by its course number.
void BinarySearchTree::addNode(Node* node, Course course) {
    // Smaller course number goes left.
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        }
        else {
            addNode(node->left, course);
        }
    }
    // Larger course number goes right.
    else {
        if (node->right == nullptr) {
            node->right = new Node(course);
        }
        else {
            addNode(node->right, course);
        }
    }
}

// Add a course to the tree.
void BinarySearchTree::Insert(Course course) {
    // The first course becomes the root.
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        addNode(root, course);
    }
}

// Find a course by its course number. Returns an empty course if it is not found.
Course BinarySearchTree::Search(string courseNumber) {
    Node* current = root;

    while (current != nullptr) {
        if (current->course.courseNumber == courseNumber) {
            return current->course;
        }
        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    Course course;
    return course;
}

// Walk the tree left, node, right. That visits course numbers from lowest to highest.
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.title << endl;
        inOrder(node->right);
    }
}

// Print every course in alphanumeric order.
void BinarySearchTree::InOrder() {
    inOrder(root);
}

// Give back every node, children first, then the node itself.
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

// When the tree is destroyed, give back all of its nodes.
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

// Empty the tree so a different file can be loaded.
void BinarySearchTree::Clear() {
    destroyTree(root);
    root = nullptr;
}

// Read courses from a CSV file into the tree.
void loadCourses(string fileName, BinarySearchTree* bst) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << fileName << " could not be opened." << endl;
        return;
    }

    vector<Course> courses;
    string line;

    while (getline(file, line)) {
        // A Windows file ends each line with \r\n. getline keeps the \r, so remove it.
        if (!line.empty() && line.at(line.size() - 1) == '\r') {
            line = line.substr(0, line.size() - 1);
        }

        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string field;
        vector<string> fields;

        while (getline(ss, field, ',')) {
            fields.push_back(field);
        }

        if (fields.size() < 2) {
            cout << "A line is missing a course number or title." << endl;
            continue;
        }

        Course course;
        course.courseNumber = fields.at(0);
        course.title = fields.at(1);

        for (unsigned int i = 2; i < fields.size(); ++i) {
            if (!fields.at(i).empty()) {
                course.prerequisites.push_back(fields.at(i));
            }
        }

        courses.push_back(course);
    }

    file.close();

    // Make sure every prerequisite is also a course in this file.
    bool allValid = true;

    for (unsigned int i = 0; i < courses.size(); ++i) {
        for (unsigned int j = 0; j < courses.at(i).prerequisites.size(); ++j) {
            string prereq = courses.at(i).prerequisites.at(j);
            bool found = false;

            for (unsigned int k = 0; k < courses.size(); ++k) {
                if (courses.at(k).courseNumber == prereq) {
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << prereq << " is listed as a prerequisite of "
                     << courses.at(i).courseNumber
                     << " but is not a course in the file." << endl;
                allValid = false;
            }
        }
    }

    // Only replace the tree after the file opened and every prerequisite checked out.
    if (allValid) {
        bst->Clear();

        for (unsigned int i = 0; i < courses.size(); ++i) {
            bst->Insert(courses.at(i));
        }
    }
}

// Print the menu. The question stays on the same line as the user's choice.
void displayMenu() {
    cout << "    1. Load Data Structure." << endl;
    cout << "    2. Print Course List." << endl;
    cout << "    3. Print Course." << endl;
    cout << "    9. Exit" << endl;
    cout << endl;
    cout << "What would you like to do? ";
}

// Look up one course and print its title and each prerequisite's number and title.
void printCourse(BinarySearchTree* bst) {
    string courseNumber;

    cout << "What course do you want to know about? ";
    cin >> courseNumber;

    // The sample types csci400 and finds CSCI400, so make the typed number uppercase.
    for (unsigned int i = 0; i < courseNumber.size(); ++i) {
        courseNumber.at(i) = toupper(courseNumber.at(i));
    }

    Course course = bst->Search(courseNumber);

    if (course.courseNumber.empty()) {
        cout << courseNumber << " was not found." << endl;
        cout << endl;
        return;
    }

    cout << course.courseNumber << ", " << course.title << endl;

    if (course.prerequisites.size() == 0) {
        cout << "Prerequisites: None" << endl;
    }
    else {
        cout << "Prerequisites: ";

        for (unsigned int i = 0; i < course.prerequisites.size(); ++i) {
            Course prereq = bst->Search(course.prerequisites.at(i));

            if (i > 0) {
                cout << "; ";
            }

            // The sample shows numbers only. The directions also require each title.
            cout << prereq.courseNumber << ", " << prereq.title;
        }

        cout << endl;
    }

    cout << endl;
}

int main() {
    BinarySearchTree* bst = new BinarySearchTree();
    int choice = 0;

    cout << "Welcome to the course planner." << endl;
    cout << endl;

    while (choice != 9) {
        displayMenu();

        // A non-number, such as a letter, is not a valid option either.
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "That is not a valid option." << endl;
            cout << endl;
            continue;
        }

        // Clear the rest of the line so the next getline starts fresh.
        cin.ignore(1000, '\n');

        switch (choice) {
        case 1: {
            string fileName;

            cout << "Enter the course data file name: ";
            getline(cin, fileName);
            loadCourses(fileName, bst);
            cout << endl;
            break;
        }
        case 2:
            cout << "Here is a sample schedule:" << endl;
            cout << endl;
            bst->InOrder();
            cout << endl;
            break;
        case 3:
            printCourse(bst);
            break;
        case 9:
            cout << "Thank you for using the course planner!" << endl;
            break;
        default:
            cout << choice << " is not a valid option." << endl;
            cout << endl;
            break;
        }
    }

    delete bst;
    return 0;
}
