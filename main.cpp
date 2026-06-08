/*
 * =====================================================
 *   Student Management System - Console Application
 *   C++ | File Handling | Menu-Driven Operations
 * =====================================================
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <climits>
#include <algorithm>

using namespace std;

// ─── ANSI Color Codes ───────────────────────────────
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[36m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define RED     "\033[31m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define WHITE   "\033[37m"

const string DATA_FILE = "students.dat";

// ─── Student Structure ──────────────────────────────
struct Student {
    int    id;
    string name;
    int    age;
    string course;
    double gpa;

    // Serialize to CSV line
    string serialize() const {
        ostringstream oss;
        oss << id << "," << name << "," << age << ","
            << course << "," << fixed << setprecision(2) << gpa;
        return oss.str();
    }

    // Deserialize from CSV line
    static Student deserialize(const string& line) {
        Student s;
        istringstream iss(line);
        string token;

        getline(iss, token, ','); s.id     = stoi(token);
        getline(iss, s.name,    ',');
        getline(iss, token, ','); s.age    = stoi(token);
        getline(iss, s.course,  ',');
        getline(iss, token, ','); s.gpa    = stod(token);
        return s;
    }
};

// ─── File I/O ────────────────────────────────────────
vector<Student> loadStudents() {
    vector<Student> students;
    ifstream file(DATA_FILE);
    if (!file.is_open()) return students;

    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            try {
                students.push_back(Student::deserialize(line));
            } catch (...) {
                // Skip malformed lines
            }
        }
    }
    file.close();
    return students;
}

void saveStudents(const vector<Student>& students) {
    ofstream file(DATA_FILE, ios::trunc);
    for (const auto& s : students)
        file << s.serialize() << "\n";
    file.close();
}

// ─── UI Helpers ──────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause() {
    cout << "\n" << YELLOW << "  Press Enter to continue..." << RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void printDivider(const string& c = "-", int width = 58) {
    cout << CYAN;
    for (int i = 0; i < width; ++i) cout << c;
    cout << RESET << "\n";
}

void printHeader(const string& title) {
    clearScreen();
    cout << "\n";
    printDivider("=");
    cout << BOLD << CYAN
         << "  *  Student Management System  *\n"
         << RESET;
    printDivider("=");
    if (!title.empty()) {
        cout << BOLD << GREEN << "  >> " << title << "\n" << RESET;
        printDivider();
    }
}

void printSuccess(const string& msg) {
    cout << "\n" << GREEN << "  ✔  " << msg << RESET << "\n";
}

void printError(const string& msg) {
    cout << "\n" << RED << "  ✘  " << msg << RESET << "\n";
}

void printInfo(const string& msg) {
    cout << YELLOW << "  ℹ  " << msg << RESET << "\n";
}

void printStudentRow(const Student& s, bool header = false) {
    if (header) {
        cout << BOLD << CYAN
             << "  " << left
             << setw(6)  << "ID"
             << setw(20) << "Name"
             << setw(6)  << "Age"
             << setw(18) << "Course"
             << setw(6)  << "GPA"
             << RESET << "\n";
        printDivider("-");
    }
    cout << "  " << left
         << setw(6)  << s.id
         << setw(20) << s.name
         << setw(6)  << s.age
         << setw(18) << s.course
         << fixed << setprecision(2) << s.gpa
         << "\n";
}

// ─── Input Helpers ───────────────────────────────────
int getNextId(const vector<Student>& students) {
    int maxId = 0;
    for (const auto& s : students)
        if (s.id > maxId) maxId = s.id;
    return maxId + 1;
}

int getIntInput(const string& prompt, int minVal = INT_MIN, int maxVal = INT_MAX) {
    int val;
    while (true) {
        cout << "  " << YELLOW << prompt << RESET << ": ";
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore();
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printError("Invalid input. Try again.");
    }
}

double getDoubleInput(const string& prompt, double minVal = 0.0, double maxVal = 4.0) {
    double val;
    while (true) {
        cout << "  " << YELLOW << prompt << RESET << ": ";
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore();
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        printError("Invalid input. Enter a value between " +
                   to_string(minVal) + " and " + to_string(maxVal) + ".");
    }
}

string getStringInput(const string& prompt) {
    string val;
    cout << "  " << YELLOW << prompt << RESET << ": ";
    getline(cin, val);
    return val;
}

// ─── Core Operations ─────────────────────────────────

// 1. Add Student
void addStudent() {
    printHeader("Add New Student");

    vector<Student> students = loadStudents();
    Student s;
    s.id     = getNextId(students);
    s.name   = getStringInput("Full Name");
    s.age    = getIntInput("Age", 1, 120);
    s.course = getStringInput("Course / Department");
    s.gpa    = getDoubleInput("GPA (0.00 – 4.00)");

    students.push_back(s);
    saveStudents(students);

    printSuccess("Student added successfully! (ID: " + to_string(s.id) + ")");
    pause();
}

// 2. Display All Students
void displayAllStudents() {
    printHeader("All Students");

    vector<Student> students = loadStudents();
    if (students.empty()) {
        printInfo("No student records found.");
        pause();
        return;
    }

    printStudentRow({}, true);   // header
    for (const auto& s : students)
        printStudentRow(s);

    printDivider();
    cout << MAGENTA << "  Total records: " << students.size() << RESET << "\n";
    pause();
}

// 3. Search Student
void searchStudent() {
    printHeader("Search Student");

    cout << "  " << BOLD << "Search by:\n" << RESET;
    cout << "  [1] Student ID\n";
    cout << "  [2] Name\n";
    int choice = getIntInput("Choice", 1, 2);

    vector<Student> students = loadStudents();
    vector<Student> results;

    if (choice == 1) {
        int id = getIntInput("Enter Student ID");
        for (const auto& s : students)
            if (s.id == id) results.push_back(s);
    } else {
        string name = getStringInput("Enter Name (partial match)");
        string lname = name;
        transform(lname.begin(), lname.end(), lname.begin(), ::tolower);
        for (const auto& s : students) {
            string sname = s.name;
            transform(sname.begin(), sname.end(), sname.begin(), ::tolower);
            if (sname.find(lname) != string::npos)
                results.push_back(s);
        }
    }

    if (results.empty()) {
        printError("No matching student found.");
    } else {
        printStudentRow({}, true);
        for (const auto& s : results) printStudentRow(s);
        printDivider();
        cout << MAGENTA << "  Matches found: " << results.size() << RESET << "\n";
    }
    pause();
}

// 4. Update Student
void updateStudent() {
    printHeader("Update Student Record");

    int id = getIntInput("Enter Student ID to Update");
    vector<Student> students = loadStudents();

    auto it = find_if(students.begin(), students.end(),
                      [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        printError("Student with ID " + to_string(id) + " not found.");
        pause();
        return;
    }

    cout << "\n  " << CYAN << "Current record:\n" << RESET;
    printStudentRow(*it, true);

    cout << "\n  " << BOLD << "What would you like to update?\n" << RESET;
    cout << "  [1] Name\n";
    cout << "  [2] Age\n";
    cout << "  [3] Course\n";
    cout << "  [4] GPA\n";
    cout << "  [5] Update All Fields\n";

    int field = getIntInput("Choice", 1, 5);

    if (field == 1 || field == 5)
        it->name   = getStringInput("New Name");
    if (field == 2 || field == 5)
        it->age    = getIntInput("New Age", 1, 120);
    if (field == 3 || field == 5)
        it->course = getStringInput("New Course");
    if (field == 4 || field == 5)
        it->gpa    = getDoubleInput("New GPA (0.00 – 4.00)");

    saveStudents(students);
    printSuccess("Student record updated successfully.");
    pause();
}

// 5. Delete Student
void deleteStudent() {
    printHeader("Delete Student Record");

    int id = getIntInput("Enter Student ID to Delete");
    vector<Student> students = loadStudents();

    auto it = find_if(students.begin(), students.end(),
                      [id](const Student& s){ return s.id == id; });

    if (it == students.end()) {
        printError("Student with ID " + to_string(id) + " not found.");
        pause();
        return;
    }

    cout << "\n  " << CYAN << "Record to delete:\n" << RESET;
    printStudentRow(*it, true);

    cout << "\n  " << RED << "Confirm deletion? [y/N]: " << RESET;
    char confirm;
    cin >> confirm;
    cin.ignore();

    if (tolower(confirm) == 'y') {
        students.erase(it);
        saveStudents(students);
        printSuccess("Student record deleted.");
    } else {
        printInfo("Deletion cancelled.");
    }
    pause();
}

// 6. Statistics
void showStatistics() {
    printHeader("Statistics");

    vector<Student> students = loadStudents();
    if (students.empty()) {
        printInfo("No data available.");
        pause();
        return;
    }

    double totalGpa = 0, maxGpa = -1, minGpa = 5;
    string topName, lowName;

    for (const auto& s : students) {
        totalGpa += s.gpa;
        if (s.gpa > maxGpa) { maxGpa = s.gpa; topName = s.name; }
        if (s.gpa < minGpa) { minGpa = s.gpa; lowName = s.name; }
    }

    double avgGpa = totalGpa / students.size();

    cout << "\n";
    cout << "  " << CYAN << "Total Students   : " << RESET << BOLD << students.size() << RESET << "\n";
    cout << "  " << CYAN << "Average GPA      : " << RESET << BOLD << fixed << setprecision(2) << avgGpa << RESET << "\n";
    cout << "  " << GREEN << "Highest GPA      : " << RESET << BOLD << maxGpa << " (" << topName << ")" << RESET << "\n";
    cout << "  " << RED   << "Lowest GPA       : " << RESET << BOLD << minGpa << " (" << lowName << ")" << RESET << "\n";

    cout << "\n  " << CYAN << "GPA Distribution:\n" << RESET;
    int excellent = 0, good = 0, average = 0, poor = 0;
    for (const auto& s : students) {
        if      (s.gpa >= 3.5) excellent++;
        else if (s.gpa >= 3.0) good++;
        else if (s.gpa >= 2.0) average++;
        else                   poor++;
    }
    auto bar = [](int count, int total) {
        int filled = (total > 0) ? (count * 20 / total) : 0;
        string b = "  [";
        for (int i = 0; i < 20; i++) b += (i < filled ? "█" : "░");
        b += "] ";
        return b;
    };
    cout << GREEN   << bar(excellent, students.size()) << "A (3.5–4.0): " << excellent << "\n" << RESET;
    cout << CYAN    << bar(good,      students.size()) << "B (3.0–3.4): " << good      << "\n" << RESET;
    cout << YELLOW  << bar(average,   students.size()) << "C (2.0–2.9): " << average   << "\n" << RESET;
    cout << RED     << bar(poor,      students.size()) << "D (<2.0)   : " << poor      << "\n" << RESET;

    pause();
}

// ─── Main Menu ───────────────────────────────────────
void showMenu() {
    printHeader("");
    cout << BOLD << "\n  Main Menu\n\n" << RESET;
    cout << "  " << CYAN << "[1]" << RESET << "  Add New Student\n";
    cout << "  " << CYAN << "[2]" << RESET << "  Display All Students\n";
    cout << "  " << CYAN << "[3]" << RESET << "  Search Student\n";
    cout << "  " << CYAN << "[4]" << RESET << "  Update Student Record\n";
    cout << "  " << CYAN << "[5]" << RESET << "  Delete Student Record\n";
    cout << "  " << CYAN << "[6]" << RESET << "  View Statistics\n";
    cout << "  " << RED  << "[0]" << RESET << "  Exit\n";
    printDivider();
}

// ─── Entry Point ─────────────────────────────────────
int main() {
    int choice;
    do {
        showMenu();
        choice = getIntInput("Enter your choice", 0, 6);
        switch (choice) {
            case 1: addStudent();       break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent();    break;
            case 4: updateStudent();    break;
            case 5: deleteStudent();    break;
            case 6: showStatistics();   break;
            case 0:
                printHeader("");
                cout << GREEN << "\n  Goodbye! Data saved to '" << DATA_FILE << "'\n\n" << RESET;
                break;
            default:
                printError("Invalid option. Try again.");
                pause();
        }
    } while (choice != 0);

    return 0;
}