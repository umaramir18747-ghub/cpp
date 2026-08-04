/*
 * ============================================================
 *  Student Record Management System
 * ============================================================
 *  Features:
 *    - Add, Display, Search, Update, Delete student records
 *    - Sorting (Bubble Sort, Selection Sort, Insertion Sort)
 *    - Searching (Linear Search, Binary Search)
 *    - Two storage backends:
 *         1. Fixed-size Array
 *         2. Singly Linked List
 *  Data Structures Used: Arrays + Linked Lists
 *  Algorithms: Searching + Sorting
 * ============================================================
 */

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

// ============================================================
//  Student Structure
// ============================================================
struct Student {
    int    id;
    string name;
    int    age;
    string department;
    float  gpa;

    // Default constructor
    Student() : id(0), name(""), age(0), department(""), gpa(0.0f) {}

    // Parameterized constructor
    Student(int i, string n, int a, string d, float g)
        : id(i), name(n), age(a), department(d), gpa(g) {}
};

// ============================================================
//  Node for Linked List
// ============================================================
struct Node {
    Student data;
    Node*   next;

    Node(const Student& s) : data(s), next(nullptr) {}
};

// ============================================================
//  Global Constants
// ============================================================
const int MAX_STUDENTS = 100;          // Maximum capacity for array storage

// ============================================================
//  Array-based Storage
// ============================================================
Student studentArray[MAX_STUDENTS];
int     arrayCount = 0;                // Current number of students in array

// ============================================================
//  Linked List Storage
// ============================================================
Node* head = nullptr;                  // Head of the linked list
int   listCount = 0;                   // Number of nodes in the list

// ============================================================
//  Utility Functions
// ============================================================

// Clear input buffer safely
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Pause until user presses Enter
void pause() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

// Print a horizontal line
void printLine(char ch = '-', int length = 70) {
    cout << string(length, ch) << endl;
}

// Print table header
void printHeader() {
    printLine('=');
    cout << left
         << setw(8)  << "ID"
         << setw(20) << "Name"
         << setw(8)  << "Age"
         << setw(18) << "Department"
         << setw(8)  << "GPA" << endl;
    printLine('=');
}

// Print a single student record
void printStudent(const Student& s) {
    cout << left
         << setw(8)  << s.id
         << setw(20) << s.name
         << setw(8)  << s.age
         << setw(18) << s.department
         << fixed << setprecision(2) << setw(8) << s.gpa << endl;
}

// ============================================================
//  Input Validation Helpers
// ============================================================

int getValidInteger(const string& prompt, int minVal = INT_MIN, int maxVal = INT_MAX) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                clearInputBuffer();
                return value;
            }
            cout << "  [Error] Value must be between " << minVal << " and " << maxVal << ".\n";
        } else {
            cout << "  [Error] Please enter a valid integer.\n";
            clearInputBuffer();
        }
    }
}

float getValidFloat(const string& prompt, float minVal = 0.0f, float maxVal = 4.0f) {
    float value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                clearInputBuffer();
                return value;
            }
            cout << "  [Error] GPA must be between " << minVal << " and " << maxVal << ".\n";
        } else {
            cout << "  [Error] Please enter a valid number.\n";
            clearInputBuffer();
        }
    }
}

string getNonEmptyString(const string& prompt) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        // Trim leading/trailing spaces
        size_t start = value.find_first_not_of(" \t");
        size_t end   = value.find_last_not_of(" \t");
        if (start != string::npos) {
            value = value.substr(start, end - start + 1);
            if (!value.empty()) return value;
        }
        cout << "  [Error] Input cannot be empty.\n";
    }
}

// ============================================================
//  ARRAY OPERATIONS
// ============================================================

// Check if ID already exists in array
bool idExistsInArray(int id) {
    for (int i = 0; i < arrayCount; ++i) {
        if (studentArray[i].id == id) return true;
    }
    return false;
}

// Add a student to the array
void addStudentToArray() {
    if (arrayCount >= MAX_STUDENTS) {
        cout << "\n[Error] Array is full! Cannot add more students.\n";
        return;
    }

    cout << "\n--- Add Student (Array) ---\n";
    int id = getValidInteger("Enter Student ID: ", 1);

    if (idExistsInArray(id)) {
        cout << "[Error] Student with ID " << id << " already exists.\n";
        return;
    }

    string name       = getNonEmptyString("Enter Name: ");
    int    age        = getValidInteger("Enter Age: ", 15, 100);
    string department = getNonEmptyString("Enter Department: ");
    float  gpa        = getValidFloat("Enter GPA (0.0 - 4.0): ");

    studentArray[arrayCount++] = Student(id, name, age, department, gpa);
    cout << "\n[Success] Student added to Array. Total students: " << arrayCount << endl;
}

// Display all students in the array
void displayArrayStudents() {
    if (arrayCount == 0) {
        cout << "\n[Info] No students in the Array.\n";
        return;
    }

    cout << "\n--- Student Records (Array Storage) ---\n";
    printHeader();
    for (int i = 0; i < arrayCount; ++i) {
        printStudent(studentArray[i]);
    }
    printLine();
    cout << "Total: " << arrayCount << " student(s)\n";
}

// Linear Search in Array by ID
int linearSearchArray(int id) {
    for (int i = 0; i < arrayCount; ++i) {
        if (studentArray[i].id == id) return i;
    }
    return -1; // Not found
}

// Binary Search in Array by ID (requires sorted array by ID)
int binarySearchArray(int id) {
    int low = 0, high = arrayCount - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (studentArray[mid].id == id) return mid;
        if (studentArray[mid].id < id)  low  = mid + 1;
        else                            high = mid - 1;
    }
    return -1;
}

// Search student in Array
void searchStudentInArray() {
    if (arrayCount == 0) {
        cout << "\n[Info] Array is empty.\n";
        return;
    }

    cout << "\n--- Search Student (Array) ---\n";
    cout << "1. Linear Search\n";
    cout << "2. Binary Search (Array must be sorted by ID)\n";
    int choice = getValidInteger("Choose search method: ", 1, 2);

    int id = getValidInteger("Enter Student ID to search: ", 1);
    int index = -1;

    if (choice == 1) {
        index = linearSearchArray(id);
        cout << "\n[Linear Search] ";
    } else {
        index = binarySearchArray(id);
        cout << "\n[Binary Search] ";
    }

    if (index != -1) {
        cout << "Student found!\n";
        printHeader();
        printStudent(studentArray[index]);
        printLine();
    } else {
        cout << "Student with ID " << id << " not found.\n";
    }
}

// Update student in Array
void updateStudentInArray() {
    if (arrayCount == 0) {
        cout << "\n[Info] Array is empty.\n";
        return;
    }

    cout << "\n--- Update Student (Array) ---\n";
    int id = getValidInteger("Enter Student ID to update: ", 1);
    int index = linearSearchArray(id);

    if (index == -1) {
        cout << "[Error] Student not found.\n";
        return;
    }

    cout << "\nCurrent Record:\n";
    printHeader();
    printStudent(studentArray[index]);
    printLine();

    cout << "\nEnter new details (leave blank / 0 to keep current):\n";

    cout << "New Name [" << studentArray[index].name << "]: ";
    string name;
    getline(cin, name);
    if (!name.empty()) studentArray[index].name = name;

    cout << "New Age [" << studentArray[index].age << "] (0 to keep): ";
    int age;
    if (cin >> age && age != 0) {
        if (age >= 15 && age <= 100) studentArray[index].age = age;
        else cout << "  [Warning] Invalid age ignored.\n";
    }
    clearInputBuffer();

    cout << "New Department [" << studentArray[index].department << "]: ";
    string dept;
    getline(cin, dept);
    if (!dept.empty()) studentArray[index].department = dept;

    cout << "New GPA [" << studentArray[index].gpa << "] (-1 to keep): ";
    float gpa;
    if (cin >> gpa && gpa >= 0.0f) {
        if (gpa <= 4.0f) studentArray[index].gpa = gpa;
        else cout << "  [Warning] Invalid GPA ignored.\n";
    }
    clearInputBuffer();

    cout << "\n[Success] Student record updated.\n";
}

// Delete student from Array
void deleteStudentFromArray() {
    if (arrayCount == 0) {
        cout << "\n[Info] Array is empty.\n";
        return;
    }

    cout << "\n--- Delete Student (Array) ---\n";
    int id = getValidInteger("Enter Student ID to delete: ", 1);
    int index = linearSearchArray(id);

    if (index == -1) {
        cout << "[Error] Student not found.\n";
        return;
    }

    // Shift elements left
    for (int i = index; i < arrayCount - 1; ++i) {
        studentArray[i] = studentArray[i + 1];
    }
    arrayCount--;
    cout << "[Success] Student deleted. Remaining: " << arrayCount << endl;
}

// ============================================================
//  SORTING ALGORITHMS (Array)
// ============================================================

// Bubble Sort by ID (Ascending)
void bubbleSortByID() {
    for (int i = 0; i < arrayCount - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < arrayCount - i - 1; ++j) {
            if (studentArray[j].id > studentArray[j + 1].id) {
                swap(studentArray[j], studentArray[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break; // Already sorted
    }
    cout << "\n[Success] Array sorted by ID using Bubble Sort.\n";
}

// Selection Sort by Name (Ascending)
void selectionSortByName() {
    for (int i = 0; i < arrayCount - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < arrayCount; ++j) {
            if (studentArray[j].name < studentArray[minIdx].name) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swap(studentArray[i], studentArray[minIdx]);
        }
    }
    cout << "\n[Success] Array sorted by Name using Selection Sort.\n";
}

// Insertion Sort by GPA (Descending)
void insertionSortByGPA() {
    for (int i = 1; i < arrayCount; ++i) {
        Student key = studentArray[i];
        int j = i - 1;
        while (j >= 0 && studentArray[j].gpa < key.gpa) {
            studentArray[j + 1] = studentArray[j];
            j--;
        }
        studentArray[j + 1] = key;
    }
    cout << "\n[Success] Array sorted by GPA (Descending) using Insertion Sort.\n";
}

// Sorting Menu for Array
void sortArrayMenu() {
    if (arrayCount == 0) {
        cout << "\n[Info] Array is empty. Nothing to sort.\n";
        return;
    }

    cout << "\n--- Sorting Options (Array) ---\n";
    cout << "1. Bubble Sort by ID (Ascending)\n";
    cout << "2. Selection Sort by Name (Ascending)\n";
    cout << "3. Insertion Sort by GPA (Descending)\n";
    int choice = getValidInteger("Choose sorting method: ", 1, 3);

    switch (choice) {
        case 1: bubbleSortByID();      break;
        case 2: selectionSortByName(); break;
        case 3: insertionSortByGPA();  break;
    }
    displayArrayStudents();
}

// ============================================================
//  LINKED LIST OPERATIONS
// ============================================================

// Check if ID exists in Linked List
bool idExistsInList(int id) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.id == id) return true;
        current = current->next;
    }
    return false;
}

// Add student to the end of Linked List
void addStudentToList() {
    cout << "\n--- Add Student (Linked List) ---\n";
    int id = getValidInteger("Enter Student ID: ", 1);

    if (idExistsInList(id)) {
        cout << "[Error] Student with ID " << id << " already exists.\n";
        return;
    }

    string name       = getNonEmptyString("Enter Name: ");
    int    age        = getValidInteger("Enter Age: ", 15, 100);
    string department = getNonEmptyString("Enter Department: ");
    float  gpa        = getValidFloat("Enter GPA (0.0 - 4.0): ");

    Student s(id, name, age, department, gpa);
    Node* newNode = new Node(s);

    if (head == nullptr) {
        head = newNode;
    } else {
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
    listCount++;
    cout << "\n[Success] Student added to Linked List. Total nodes: " << listCount << endl;
}

// Display all students in Linked List
void displayListStudents() {
    if (head == nullptr) {
        cout << "\n[Info] Linked List is empty.\n";
        return;
    }

    cout << "\n--- Student Records (Linked List Storage) ---\n";
    printHeader();
    Node* current = head;
    while (current != nullptr) {
        printStudent(current->data);
        current = current->next;
    }
    printLine();
    cout << "Total: " << listCount << " student(s)\n";
}

// Search student in Linked List (Linear Search)
void searchStudentInList() {
    if (head == nullptr) {
        cout << "\n[Info] Linked List is empty.\n";
        return;
    }

    cout << "\n--- Search Student (Linked List - Linear Search) ---\n";
    int id = getValidInteger("Enter Student ID to search: ", 1);

    Node* current = head;
    while (current != nullptr) {
        if (current->data.id == id) {
            cout << "\n[Success] Student found!\n";
            printHeader();
            printStudent(current->data);
            printLine();
            return;
        }
        current = current->next;
    }
    cout << "Student with ID " << id << " not found.\n";
}

// Update student in Linked List
void updateStudentInList() {
    if (head == nullptr) {
        cout << "\n[Info] Linked List is empty.\n";
        return;
    }

    cout << "\n--- Update Student (Linked List) ---\n";
    int id = getValidInteger("Enter Student ID to update: ", 1);

    Node* current = head;
    while (current != nullptr && current->data.id != id) {
        current = current->next;
    }

    if (current == nullptr) {
        cout << "[Error] Student not found.\n";
        return;
    }

    cout << "\nCurrent Record:\n";
    printHeader();
    printStudent(current->data);
    printLine();

    cout << "\nEnter new details (leave blank / 0 to keep current):\n";

    cout << "New Name [" << current->data.name << "]: ";
    string name;
    getline(cin, name);
    if (!name.empty()) current->data.name = name;

    cout << "New Age [" << current->data.age << "] (0 to keep): ";
    int age;
    if (cin >> age && age != 0) {
        if (age >= 15 && age <= 100) current->data.age = age;
        else cout << "  [Warning] Invalid age ignored.\n";
    }
    clearInputBuffer();

    cout << "New Department [" << current->data.department << "]: ";
    string dept;
    getline(cin, dept);
    if (!dept.empty()) current->data.department = dept;

    cout << "New GPA [" << current->data.gpa << "] (-1 to keep): ";
    float gpa;
    if (cin >> gpa && gpa >= 0.0f) {
        if (gpa <= 4.0f) current->data.gpa = gpa;
        else cout << "  [Warning] Invalid GPA ignored.\n";
    }
    clearInputBuffer();

    cout << "\n[Success] Student record updated in Linked List.\n";
}

// Delete student from Linked List
void deleteStudentFromList() {
    if (head == nullptr) {
        cout << "\n[Info] Linked List is empty.\n";
        return;
    }

    cout << "\n--- Delete Student (Linked List) ---\n";
    int id = getValidInteger("Enter Student ID to delete: ", 1);

    // Special case: deleting head
    if (head->data.id == id) {
        Node* temp = head;
        head = head->next;
        delete temp;
        listCount--;
        cout << "[Success] Student deleted. Remaining: " << listCount << endl;
        return;
    }

    Node* current = head;
    while (current->next != nullptr && current->next->data.id != id) {
        current = current->next;
    }

    if (current->next == nullptr) {
        cout << "[Error] Student not found.\n";
        return;
    }

    Node* temp = current->next;
    current->next = temp->next;
    delete temp;
    listCount--;
    cout << "[Success] Student deleted. Remaining: " << listCount << endl;
}

// Free entire Linked List (cleanup)
void freeLinkedList() {
    Node* current = head;
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
    listCount = 0;
}

// ============================================================
//  MENU SYSTEMS
// ============================================================

void arrayMenu() {
    int choice;
    do {
        cout << "\n========== ARRAY STORAGE MENU ==========\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Sort Students\n";
        cout << "0. Back to Main Menu\n";
        printLine('-', 40);
        choice = getValidInteger("Enter your choice: ", 0, 6);

        switch (choice) {
            case 1: addStudentToArray();      break;
            case 2: displayArrayStudents();   break;
            case 3: searchStudentInArray();   break;
            case 4: updateStudentInArray();   break;
            case 5: deleteStudentFromArray(); break;
            case 6: sortArrayMenu();          break;
            case 0: cout << "Returning to Main Menu...\n"; break;
        }
        if (choice != 0) pause();
    } while (choice != 0);
}

void linkedListMenu() {
    int choice;
    do {
        cout << "\n======= LINKED LIST STORAGE MENU =======\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "0. Back to Main Menu\n";
        printLine('-', 40);
        choice = getValidInteger("Enter your choice: ", 0, 5);

        switch (choice) {
            case 1: addStudentToList();      break;
            case 2: displayListStudents();   break;
            case 3: searchStudentInList();   break;
            case 4: updateStudentInList();   break;
            case 5: deleteStudentFromList(); break;
            case 0: cout << "Returning to Main Menu...\n"; break;
        }
        if (choice != 0) pause();
    } while (choice != 0);
}

void mainMenu() {
    int choice;
    do {
        cout << "\n";
        printLine('=', 50);
        cout << "   STUDENT RECORD MANAGEMENT SYSTEM\n";
        printLine('=', 50);
        cout << "1. Work with Array Storage\n";
        cout << "2. Work with Linked List Storage\n";
        cout << "3. About / Features\n";
        cout << "0. Exit Program\n";
        printLine('-', 50);
        choice = getValidInteger("Enter your choice: ", 0, 3);

        switch (choice) {
            case 1:
                arrayMenu();
                break;
            case 2:
                linkedListMenu();
                break;
            case 3:
                cout << "\n--- About This System ---\n";
                cout << "• Student Record Management System\n";
                cout << "• Features: Search, Update, Sorting, Delete\n";
                cout << "• Data Structures: Arrays + Singly Linked Lists\n";
                cout << "• Algorithms:\n";
                cout << "    - Linear Search & Binary Search\n";
                cout << "    - Bubble Sort, Selection Sort, Insertion Sort\n";
                cout << "• Student Fields: ID, Name, Age, Department, GPA\n";
                pause();
                break;
            case 0:
                cout << "\nCleaning up memory...\n";
                freeLinkedList();
                cout << "Thank you for using the Student Record Management System!\n";
                cout << "Goodbye!\n";
                break;
        }
    } while (choice != 0);
}

// ============================================================
//  MAIN FUNCTION
// ============================================================
int main() {
    // Optional: Pre-populate with sample data for demonstration
    // Uncomment the block below if you want sample data on startup.

    /*
    studentArray[0] = Student(101, "Ali Khan",      20, "Computer Science", 3.75f);
    studentArray[1] = Student(105, "Sara Ahmed",    21, "Software Eng",     3.90f);
    studentArray[2] = Student(103, "Hassan Raza",   19, "Electrical Eng",   3.20f);
    studentArray[3] = Student(102, "Fatima Noor",   22, "Computer Science", 3.60f);
    studentArray[4] = Student(104, "Usman Malik",   20, "Mechanical Eng",   3.45f);
    arrayCount = 5;
    */

    mainMenu();
    return 0;
}