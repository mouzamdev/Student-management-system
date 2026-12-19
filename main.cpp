#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <iomanip>
#include <cstdlib>
#include <cstddef>

using namespace std;

struct Student {
    int id;
    string name;
    int age;
    string course;
    double gpa;
};

const string DATA_FILE = "students.txt";
vector<Student> students;

string clean(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == ',') s[i] = ' ';
    }
    return s;
}

bool parseInt(const string &text, int &result) {
    istringstream in(text);
    return !(in >> result).fail();
}

bool parseDouble(const string &text, double &result) {
    istringstream in(text);
    return !(in >> result).fail();
}

int readInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid number.\n";
    }
}

double readDouble(const string &prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a valid number.\n";
    }
}

string readLine(const string &prompt) {
    string text;
    cout << prompt;
    if (!getline(cin, text)) exit(0);
    return clean(text);
}

void loadStudents() {
    students.clear();
    ifstream in(DATA_FILE.c_str());
    if (!in) return;

    string line;
    while (getline(in, line)) {
        stringstream ss(line);
        string idPart, agePart, gpaPart;
        Student s;
        getline(ss, idPart, ',');
        getline(ss, s.name, ',');
        getline(ss, agePart, ',');
        getline(ss, s.course, ',');
        getline(ss, gpaPart, ',');
        if (!parseInt(idPart, s.id) || !parseInt(agePart, s.age) ||
            !parseDouble(gpaPart, s.gpa)) {
            continue;
        }
        students.push_back(s);
    }
}

void saveStudents() {
    ofstream out(DATA_FILE.c_str());
    for (size_t i = 0; i < students.size(); i++) {
        out << students[i].id << ',' << students[i].name << ','
            << students[i].age << ',' << students[i].course << ','
            << students[i].gpa << '\n';
    }
}

int findIndexById(int id) {
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].id == id) return (int)i;
    }
    return -1;
}

void printHeader() {
    cout << left << setw(8) << "ID" << setw(22) << "Name"
         << setw(6) << "Age" << setw(18) << "Course" << "GPA\n";
    cout << string(60, '-') << "\n";
}

void printStudent(const Student &s) {
    cout << left << setw(8) << s.id << setw(22) << s.name
         << setw(6) << s.age << setw(18) << s.course
         << fixed << setprecision(2) << s.gpa << "\n";
}

void addStudent() {
    Student s;
    s.id = readInt("Student ID: ");
    if (findIndexById(s.id) != -1) {
        cout << "A student with this ID already exists.\n";
        return;
    }
    s.name = readLine("Name: ");
    s.age = readInt("Age: ");
    s.course = readLine("Course: ");
    s.gpa = readDouble("GPA (0.0 - 4.0): ");
    if (s.gpa < 0.0 || s.gpa > 4.0) {
        cout << "GPA must be between 0.0 and 4.0.\n";
        return;
    }
    students.push_back(s);
    saveStudents();
    cout << "Student added.\n";
}

void viewAll() {
    if (students.empty()) {
        cout << "No records found.\n";
        return;
    }
    printHeader();
    for (size_t i = 0; i < students.size(); i++) printStudent(students[i]);
    cout << "\nTotal students: " << students.size() << "\n";
}

void searchById() {
    int id = readInt("Enter ID: ");
    int index = findIndexById(id);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }
    printHeader();
    printStudent(students[index]);
}

void searchByName() {
    string key = readLine("Enter name or part of it: ");
    bool found = false;
    for (size_t i = 0; i < students.size(); i++) {
        if (students[i].name.find(key) != string::npos) {
            if (!found) printHeader();
            printStudent(students[i]);
            found = true;
        }
    }
    if (!found) cout << "No matching students.\n";
}

void updateStudent() {
    int id = readInt("ID of the student to update: ");
    int index = findIndexById(id);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }
    string name = readLine("New name: ");
    int age = readInt("New age: ");
    string course = readLine("New course: ");
    double gpa = readDouble("New GPA: ");
    if (gpa < 0.0 || gpa > 4.0) {
        cout << "Invalid GPA. Update cancelled.\n";
        return;
    }
    students[index].name = name;
    students[index].age = age;
    students[index].course = course;
    students[index].gpa = gpa;
    saveStudents();
    cout << "Record updated.\n";
}

void deleteStudent() {
    int id = readInt("ID of the student to delete: ");
    int index = findIndexById(id);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }
    students.erase(students.begin() + index);
    saveStudents();
    cout << "Record deleted.\n";
}

void showTopStudent() {
    if (students.empty()) {
        cout << "No records found.\n";
        return;
    }
    size_t best = 0;
    double total = 0;
    for (size_t i = 0; i < students.size(); i++) {
        total += students[i].gpa;
        if (students[i].gpa > students[best].gpa) best = i;
    }
    cout << "Top student:\n";
    printHeader();
    printStudent(students[best]);
    cout << "\nAverage GPA: " << fixed << setprecision(2)
         << total / students.size() << "\n";
}

void showMenu() {
    cout << "\n===== Student Management System =====\n"
         << "1. Add student\n"
         << "2. View all students\n"
         << "3. Search by ID\n"
         << "4. Search by name\n"
         << "5. Update student\n"
         << "6. Delete student\n"
         << "7. Top student and average GPA\n"
         << "0. Exit\n";
}

int main() {
    loadStudents();
    int choice;
    do {
        showMenu();
        choice = readInt("Choose an option: ");
        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewAll(); break;
            case 3: searchById(); break;
            case 4: searchByName(); break;
            case 5: updateStudent(); break;
            case 6: deleteStudent(); break;
            case 7: showTopStudent(); break;
            case 0: cout << "Goodbye.\n"; break;
            default: cout << "Invalid option.\n";
        }
    } while (choice != 0);
    return 0;
}
