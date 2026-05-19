#include <iostream>
#include <fstream>
using namespace std;

class Student {
public:
    int rollNo;
    char name[50];
    float marks;

    void input() {
        cout << "\nEnter Roll Number: ";
        cin >> rollNo;

        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Marks: ";
        cin >> marks;
    }

    void display() {
        cout << "\nRoll Number : " << rollNo;
        cout << "\nName        : " << name;
        cout << "\nMarks       : " << marks << endl;
    }
};

// Add Student
void addStudent() {
    Student s;

    ofstream file("students.dat", ios::binary | ios::app);

    s.input();

    file.write((char*)&s, sizeof(s));

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

// Display Students
void displayStudents() {
    Student s;

    ifstream file("students.dat", ios::binary);

    if (!file) {
        cout << "\nNo Records Found!\n";
        return;
    }

    cout << "\n===== Student Records =====\n";

    while (file.read((char*)&s, sizeof(s))) {
        s.display();
        cout << "---------------------------\n";
    }

    file.close();
}

// Search Student
void searchStudent() {
    Student s;
    int roll;
    bool found = false;

    ifstream file("students.dat", ios::binary);

    cout << "\nEnter Roll Number to Search: ";
    cin >> roll;

    while (file.read((char*)&s, sizeof(s))) {
        if (s.rollNo == roll) {
            cout << "\nStudent Found!\n";
            s.display();
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nStudent Not Found!\n";
    }

    file.close();
}

// Update Student
void updateStudent() {
    Student s;
    int roll;
    bool found = false;

    fstream file("students.dat", ios::binary | ios::in | ios::out);

    cout << "\nEnter Roll Number to Update: ";
    cin >> roll;

    while (file.read((char*)&s, sizeof(s))) {

        if (s.rollNo == roll) {

            cout << "\nEnter New Details:\n";
            s.input();

            int pos = -1 * sizeof(s);

            file.seekp(pos, ios::cur);

            file.write((char*)&s, sizeof(s));

            cout << "\nRecord Updated Successfully!\n";

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nStudent Not Found!\n";
    }

    file.close();
}

// Delete Student
void deleteStudent() {
    Student s;
    int roll;
    bool found = false;

    ifstream file("students.dat", ios::binary);

    ofstream temp("temp.dat", ios::binary);

    cout << "\nEnter Roll Number to Delete: ";
    cin >> roll;

    while (file.read((char*)&s, sizeof(s))) {

        if (s.rollNo == roll) {
            found = true;
        }
        else {
            temp.write((char*)&s, sizeof(s));
        }
    }

    file.close();
    temp.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found) {
        cout << "\nRecord Deleted Successfully!\n";
    }
    else {
        cout << "\nStudent Not Found!\n";
    }
}

int main() {

    int choice;

    do {

        cout << "\n========== Student Management System ==========\n";

        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\nEnter Your Choice: ";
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
                cout << "\nProgram Exited Successfully!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
