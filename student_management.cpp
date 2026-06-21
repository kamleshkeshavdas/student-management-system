#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

class Student {
public:
    int rollNo;
    string name;
    int age;
    string course;

    void input() {
        cout << "Enter Roll No: ";
        cin >> rollNo;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();

        cout << "Enter Course: ";
        getline(cin, course);
    }

    void display() {
        cout << "Roll No: " << rollNo << endl;
        cout << "Name   : " << name << endl;
        cout << "Age    : " << age << endl;
        cout << "Course : " << course << endl;
        cout << "-----------------------------" << endl;
    }

    string toFileString() {
        return to_string(rollNo) + "|" + name + "|" + to_string(age) + "|" + course;
    }
};

const string filename = "students.txt";

// Load all students from file into vector
vector<Student> loadStudents() {
    vector<Student> students;
    ifstream fin(filename);

    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string rollStr, name, ageStr, course;

        getline(ss, rollStr, '|');
        getline(ss, name, '|');
        getline(ss, ageStr, '|');
        getline(ss, course, '|');

        Student s;
        s.rollNo = stoi(rollStr);
        s.name = name;
        s.age = stoi(ageStr);
        s.course = course;

        students.push_back(s);
    }

    fin.close();
    return students;
}

// Save all students back to file
void saveStudents(vector<Student>& students) {
    ofstream fout(filename);

    for (auto &s : students) {
        fout << s.toFileString() << endl;
    }

    fout.close();
}

// Add student
void addStudent() {
    vector<Student> students = loadStudents();
    Student s;
    s.input();

    // Check duplicate roll no
    for (auto &st : students) {
        if (st.rollNo == s.rollNo) {
            cout << "Student with this Roll No already exists!\n";
            return;
        }
    }

    students.push_back(s);
    saveStudents(students);
    cout << "Student added successfully!\n";
}

// Display all students
void displayStudents() {
    vector<Student> students = loadStudents();

    if (students.empty()) {
        cout << "No student records found!\n";
        return;
    }

    cout << "\n===== Student Records =====\n";
    for (auto &s : students) {
        s.display();
    }
}

// Search student by roll no
void searchStudent() {
    vector<Student> students = loadStudents();
    int roll;
    cout << "Enter Roll No to search: ";
    cin >> roll;

    for (auto &s : students) {
        if (s.rollNo == roll) {
            cout << "\nStudent Found:\n";
            s.display();
            return;
        }
    }

    cout << "Student not found!\n";
}

// Update student
void updateStudent() {
    vector<Student> students = loadStudents();
    int roll;
    cout << "Enter Roll No to update: ";
    cin >> roll;
    cin.ignore();

    for (auto &s : students) {
        if (s.rollNo == roll) {
            cout << "Enter new details:\n";

            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;
            cin.ignore();

            cout << "Enter New Course: ";
            getline(cin, s.course);

            saveStudents(students);
            cout << "Student record updated successfully!\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

// Delete student
void deleteStudent() {
    vector<Student> students = loadStudents();
    int roll;
    cout << "Enter Roll No to delete: ";
    cin >> roll;

    bool found = false;
    vector<Student> newStudents;

    for (auto &s : students) {
        if (s.rollNo == roll) {
            found = true;
        } else {
            newStudents.push_back(s);
        }
    }

    if (found) {
        saveStudents(newStudents);
        cout << "Student record deleted successfully!\n";
    } else {
        cout << "Student not found!\n";
    }
}

int main() {
    int choice;

    do {
        cout << "\n========== STUDENT MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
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
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}