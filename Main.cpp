```cpp
#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <string>
using namespace std;

// Student Structure
struct Student {
    int rollNo;
    string name;
    string email;
    float gpa;
    string department;
    vector<float> marks;

    void display() const {
        cout << left << setw(10) << rollNo 
             << setw(20) << name 
             << setw(25) << email 
             << setw(10) << fixed << setprecision(2) << gpa 
             << setw(15) << department << endl;
    }
};

// Student Management System Class
class StudentManagementSystem {
private:
    vector<Student> students;
    const string filename = "students.txt";

public:
    // Add Student
    void addStudent() {
        Student s;
        
        cout << "\n=== Add New Student ===" << endl;
        cout << "Enter Roll Number: ";
        cin >> s.rollNo;
        
        // Check if student already exists
        if (findStudent(s.rollNo)) {
            cout << "Student with this roll number already exists!" << endl;
            return;
        }
        
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, s.name);
        
        cout << "Enter Email: ";
        getline(cin, s.email);
        
        cout << "Enter GPA: ";
        cin >> s.gpa;
        
        cin.ignore();
        cout << "Enter Department: ";
        getline(cin, s.department);
        
        cout << "Enter number of subjects: ";
        int numSubjects;
        cin >> numSubjects;
        
        s.marks.resize(numSubjects);
        for (int i = 0; i < numSubjects; i++) {
            cout << "Enter marks for subject " << (i + 1) << ": ";
            cin >> s.marks[i];
        }
        
        students.push_back(s);
        cout << "\n✓ Student added successfully!" << endl;
    }

    // Find Student
    bool findStudent(int rollNo) {
        for (const auto& s : students) {
            if (s.rollNo == rollNo) {
                return true;
            }
        }
        return false;
    }

    // Display All Students
    void displayAllStudents() {
        if (students.empty()) {
            cout << "\nNo students in the system!" << endl;
            return;
        }
        
        cout << "\n=== All Students ===" << endl;
        cout << left << setw(10) << "Roll No" 
             << setw(20) << "Name" 
             << setw(25) << "Email" 
             << setw(10) << "GPA" 
             << setw(15) << "Department" << endl;
        cout << string(80, '-') << endl;
        
        for (const auto& s : students) {
            s.display();
        }
    }

    // Search Student
    void searchStudent() {
        cout << "\nEnter Roll Number to search: ";
        int rollNo;
        cin >> rollNo;
        
        for (const auto& s : students) {
            if (s.rollNo == rollNo) {
                cout << "\n=== Student Found ===" << endl;
                cout << "Roll No: " << s.rollNo << endl;
                cout << "Name: " << s.name << endl;
                cout << "Email: " << s.email << endl;
                cout << "GPA: " << fixed << setprecision(2) << s.gpa << endl;
                cout << "Department: " << s.department << endl;
                cout << "Marks: ";
                for (float mark : s.marks) {
                    cout << mark << " ";
                }
                cout << endl;
                return;
            }
        }
        cout << "Student not found!" << endl;
    }

    // Update Student
    void updateStudent() {
        cout << "\nEnter Roll Number to update: ";
        int rollNo;
        cin >> rollNo;
        
        for (auto& s : students) {
            if (s.rollNo == rollNo) {
                cout << "\nWhat do you want to update?" << endl;
                cout << "1. GPA\n2. Email\n3. Department\nChoice: ";
                int choice;
                cin >> choice;
                
                cin.ignore();
                if (choice == 1) {
                    cout << "Enter new GPA: ";
                    cin >> s.gpa;
                } else if (choice == 2) {
                    cout << "Enter new Email: ";
                    getline(cin, s.email);
                } else if (choice == 3) {
                    cout << "Enter new Department: ";
                    getline(cin, s.department);
                }
                cout << "✓ Updated successfully!" << endl;
                return;
            }
        }
        cout << "Student not found!" << endl;
    }

    // Delete Student
    void deleteStudent() {
        cout << "\nEnter Roll Number to delete: ";
        int rollNo;
        cin >> rollNo;
        
        auto it = remove_if(students.begin(), students.end(),
            [rollNo](const Student& s) { return s.rollNo == rollNo; });
        
        if (it != students.end()) {
            students.erase(it, students.end());
            cout << "✓ Student deleted successfully!" << endl;
        } else {
            cout << "Student not found!" << endl;
        }
    }

    // Calculate Average Marks
    void calculateAverageMarks() {
        cout << "\nEnter Roll Number: ";
        int rollNo;
        cin >> rollNo;
        
        for (const auto& s : students) {
            if (s.rollNo == rollNo) {
                float sum = 0;
                for (float mark : s.marks) {
                    sum += mark;
                }
                float average = sum / s.marks.size();
                cout << "Average Marks: " << fixed << setprecision(2) << average << endl;
                return;
            }
        }
        cout << "Student not found!" << endl;
    }

    // Sort by GPA
    void sortByGPA() {
        sort(students.begin(), students.end(),
            [](const Student& a, const Student& b) {
                return a.gpa > b.gpa;
            });
        cout << "✓ Students sorted by GPA (descending)" << endl;
        displayAllStudents();
    }

    // Display Menu
    void displayMenu() {
        cout << "\n╔════════════════════════════════════════╗" << endl;
        cout << "║  STUDENT MANAGEMENT SYSTEM             ║" << endl;
        cout << "╚════════════════════════════════════════╝" << endl;
        cout << "1. Add Student" << endl;
        cout << "2. Display All Students" << endl;
        cout << "3. Search Student" << endl;
        cout << "4. Update Student" << endl;
        cout << "5. Delete Student" << endl;
        cout << "6. Calculate Average Marks" << endl;
        cout << "7. Sort by GPA" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter your choice: ";
    }

    // Run System
    void run() {
        int choice;
        while (true) {
            displayMenu();
            cin >> choice;
            
            switch (choice) {
                case 1:
                    addStudent();
                    break;
                case 2:
                    displayAllStudents();
                    break;
                case 3:
                    searchStudent();
                    break;
                case 4:
                    updateStudent();
                    break;
                case 5:
                    deleteStudent();
                    break;
                case 6:
                    calculateAverageMarks();
                    break;
                case 7:
                    sortByGPA();
                    break;
                case 8:
                    cout << "\nThank you for using Student Management System!" << endl;
                    return;
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
        }
    }
};

// Main Function
int main() {
    StudentManagementSystem sms;
    sms.run();
    return 0;
}
```
