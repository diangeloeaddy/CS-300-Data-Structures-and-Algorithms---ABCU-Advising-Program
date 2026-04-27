#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;


// Structure to hold course information
struct Course {
    string courseNumber;
    string title;
    vector<string> prerequisites;

    Course() {}
};

// Internal structure for tree node
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Default constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // Initialize with a course
    Node(Course aCourse) : Node() {
        this->course = aCourse;
    }
};

// Binary Search Tree class logic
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
};

/**
 * Default constructor
 */
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

/**
 * Destructor - handles memory cleanup
 */
BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

/**
 * Recursive helper for the destructor to prevent memory leaks
 */
void BinarySearchTree::destroyTree(Node* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

/**
 * Public call for InOrder traversal
 */
void BinarySearchTree::InOrder() {
    this->inOrder(root);
}

/**
 * Insert a course into the tree
 */
void BinarySearchTree::Insert(Course course) {
    if (root == nullptr) {
        root = new Node(course);
    } else {
        this->addNode(root, course);
    }
}

/**
 * Search for a course by its number
 */
Course BinarySearchTree::Search(string courseNumber) {
    Node* current = root;

    while (current != nullptr) {
        if (current->course.courseNumber == courseNumber) {
            return current->course;
        }

        if (courseNumber < current->course.courseNumber) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return Course(); // Return empty course if not found
}

/**
 * Internal recursive method to add a node
 */
void BinarySearchTree::addNode(Node* node, Course course) {
    if (course.courseNumber < node->course.courseNumber) {
        if (node->left == nullptr) {
            node->left = new Node(course);
        } else {
            this->addNode(node->left, course);
        }
    } else {
        if (node->right == nullptr) {
            node->right = new Node(course);
        } else {
            this->addNode(node->right, course);
        }
    }
}

/**
 * Internal recursive method for InOrder traversal (Alphanumeric Sort)
 */
void BinarySearchTree::inOrder(Node* node) {
    if (node != nullptr) {
        inOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.title << endl;
        inOrder(node->right);
    }
}


/**
 * Load courses from a CSV-style file into the BST
 */
void loadCourses(string fileName, BinarySearchTree* bst) {
    cout << "Loading file: " << fileName << endl;

    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: Could not open file. Please check the name and try again." << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string token;
        vector<string> tokens;

        // Split line by comma
        while (getline(ss, token, ',')) {
            tokens.push_back(token);
        }

        // Basic validation: must have ID and Title
        if (tokens.size() < 2) {
            cout << "Error: Skipping malformed line." << endl;
            continue;
        }

        Course course;
        course.courseNumber = tokens[0];
        course.title = tokens[1];

        // Add prerequisites if they exist
        for (size_t i = 2; i < tokens.size(); i++) {
            course.prerequisites.push_back(tokens[i]);
        }

        bst->Insert(course);
    }

    file.close();
    cout << "Data loaded successfully." << endl;
}

/**
 * Display a single course and its prerequisite details
 */
void displayCourse(Course course) {
    cout << course.courseNumber << ", " << course.title << endl;
    cout << "Prerequisites: ";
    
    if (course.prerequisites.empty()) {
        cout << "None" << endl;
    } else {
        for (size_t i = 0; i < course.prerequisites.size(); i++) {
            cout << course.prerequisites[i];
            if (i < course.prerequisites.size() - 1) cout << ", ";
        }
        cout << endl;
    }
}

/**
 * Main application loop
 */
int main() {
    BinarySearchTree* bst = new BinarySearchTree();
    string csvPath;
    string courseKey;
    int choice = 0;

    cout << "Welcome to the ABCU Advising Assistance Program!" << endl;

    while (choice != 9) {
        cout << "\n1. Load Data Structure" << endl;
        cout << "2. Print Course List" << endl;
        cout << "3. Print Course" << endl;
        cout << "9. Exit" << endl;
        cout << "What would you like to do? ";
        
        // Handle non-integer input to prevent infinite loops
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number (1, 2, 3, or 9)." << endl;
            cin.clear();
            cin.ignore(100, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Enter the file name: ";
                cin >> csvPath;
                loadCourses(csvPath, bst);
                break;

            case 2:
                cout << "\nHere is a sample schedule:\n" << endl;
                bst->InOrder();
                break;

            case 3:
                cout << "What course do you want to know about? ";
                cin >> courseKey;
                // Convert search to uppercase to match standard file formatting
                transform(courseKey.begin(), courseKey.end(), courseKey.begin(), ::toupper);
                
                {
                    Course course = bst->Search(courseKey);
                    if (!course.courseNumber.empty()) {
                        displayCourse(course);
                    } else {
                        cout << "Course ID " << courseKey << " not found." << endl;
                    }
                }
                break;

            case 9:
                cout << "Thank you for using the advising assistance program!" << endl;
                break;

            default:
                cout << choice << " is not a valid option." << endl;
                break;
        }
    }

    delete bst; // Cleanup
    return 0;
}