#include <iostream>
#include <string>
#include <limits> // for numeric_limits
using namespace std;

// Node structure for linked list
struct Student {
    int rollNo;
    string name;
    float marks;
    Student* next;
};

// Function prototypes
void addStudent(Student*& head);
void displayStudents(Student* head);
void deleteStudent(Student*& head);
void searchStudent(Student* head);

int main() {
    Student* head = nullptr; // start with empty list
    int choice;

    do {
        cout << "\n--- Student Record System ---\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Delete Student\n";
        cout << "4. Search Student\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if(cin.fail()){ // invalid input handling
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number between 1-5.\n";
            continue;
        }

        switch(choice) {
            case 1: addStudent(head); break;
            case 2: displayStudents(head); break;
            case 3: deleteStudent(head); break;
            case 4: searchStudent(head); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while(choice != 5);

    // Free memory
    Student* temp;
    while(head != nullptr) {
        temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}

// Function to add student
void addStudent(Student*& head) {
    Student* newStudent = new Student();
    cout << "Enter Roll No: "; 
    cin >> newStudent->rollNo;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear buffer
    cout << "Enter Name: "; 
    getline(cin, newStudent->name);
    cout << "Enter Marks: "; 
    cin >> newStudent->marks;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear buffer

    newStudent->next = nullptr;

    if(head == nullptr) {
        head = newStudent;
    } else {
        Student* temp = head;
        while(temp->next != nullptr) temp = temp->next;
        temp->next = newStudent;
    }
    cout << "Student added successfully!\n";
}

// Function to display all students
void displayStudents(Student* head) {
    if(head == nullptr) {
        cout << "No students to display.\n";
        return;
    }
    cout << "\n--- Student List ---\n";
    Student* temp = head;
    while(temp != nullptr) {
        cout << "Roll No: " << temp->rollNo 
             << ", Name: " << temp->name 
             << ", Marks: " << temp->marks << endl;
        temp = temp->next;
    }
}

// Function to delete a student by roll number
void deleteStudent(Student*& head) {
    if(head == nullptr) {
        cout << "No students to delete.\n";
        return;
    }
    int roll;
    cout << "Enter Roll No to delete: ";
    cin >> roll;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear buffer

    Student* temp = head;
    Student* prev = nullptr;

    while(temp != nullptr && temp->rollNo != roll) {
        prev = temp;
        temp = temp->next;
    }

    if(temp == nullptr) {
        cout << "Student not found!\n";
        return;
    }

    if(prev == nullptr) { // deleting head
        head = head->next;
    } else {
        prev->next = temp->next;
    }
    delete temp;
    cout << "Student deleted successfully!\n";
}

// Function to search a student by roll number
void searchStudent(Student* head) {
    if(head == nullptr) {
        cout << "No students to search.\n";
        return;
    }
    int roll;
    cout << "Enter Roll No to search: ";
    cin >> roll;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear buffer

    Student* temp = head;
    while(temp != nullptr) {
        if(temp->rollNo == roll) {
            cout << "Student found: " 
                 << temp->name << ", Marks: " << temp->marks << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Student not found!\n";
}

