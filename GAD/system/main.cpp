#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

class Student {
private:
    string name;
    string indexNumber;
    string programme;

public:
    Student() {}

    Student(string n, string i, string p) {
        name = n;
        indexNumber = i;
        programme = p;
    }

    string getIndexNumber() const {
        return indexNumber;
    }

    string getName() const {
        return name;
    }

    void display() const {
        cout << name << " | "
             << indexNumber << " | "
             << programme << endl;
    }

    string toFileString() const {
        return name + "," + indexNumber + "," + programme;
    }

    static Student fromFileString(string line) {
        stringstream ss(line);
        string n, i, p;

        getline(ss, n, ',');
        getline(ss, i, ',');
        getline(ss, p, ',');

        return Student(n, i, p);
    }
};

class AttendanceSession {
private:
    string courseCode;
    string date;
    string startTime;
    int duration;

    vector<string> studentIndex;
    vector<string> attendanceStatus;

public:
    AttendanceSession() {
        duration = 0;
    }

    AttendanceSession(string code, string d,
                      string time, int dur) {
        courseCode = code;
        date = d;
        startTime = time;
        duration = dur;
    }

    string getFileName() const {
        return "session_" + courseCode +
               "_" + date + ".txt";
    }

    void createSession(const vector<Student>& students) {
        studentIndex.clear();
        attendanceStatus.clear();

        for (int i = 0; i < students.size(); i++) {
            string choice;

            cout << "\nStudent: "
                 << students[i].getName() << endl;
            cout << "Enter P, A, or L: ";
            cin >> choice;

            studentIndex.push_back(
                students[i].getIndexNumber());
            attendanceStatus.push_back(choice);
        }
    }

    void updateAttendance() {
        string index;
        cout << "Enter Index Number to update: ";
        cin >> index;

        for (int i = 0; i < studentIndex.size(); i++) {
            if (studentIndex[i] == index) {
                cout << "Current Status: "
                     << attendanceStatus[i] << endl;

                cout << "Enter New Status (P/A/L): ";
                cin >> attendanceStatus[i];

                cout << "Record updated\n";
                return;
            }
        }

        cout << "Student not found in session\n";
    }

    void displayReport() const {
        int present = 0;
        int absent = 0;
        int late = 0;

        cout << "\nAttendance List\n";

        for (int i = 0; i < studentIndex.size(); i++) {
            cout << studentIndex[i]
                 << " : "
                 << attendanceStatus[i]
                 << endl;

            if (attendanceStatus[i] == "P")
                present++;
            else if (attendanceStatus[i] == "A")
                absent++;
            else if (attendanceStatus[i] == "L")
                late++;
        }

        cout << "\nSummary\n";
        cout << "Present: " << present << endl;
        cout << "Absent: " << absent << endl;
        cout << "Late: " << late << endl;
    }

    void saveToFile() const {
        ofstream file(getFileName());

        file << courseCode << endl;
        file << date << endl;
        file << startTime << endl;
        file << duration << endl;

        for (int i = 0; i < studentIndex.size(); i++) {
            file << studentIndex[i]
                 << ","
                 << attendanceStatus[i]
                 << endl;
        }

        file.close();

        cout << "Session saved\n";
    }

    void loadFromFile(string filename) {
        ifstream file(filename);

        if (!file) {
            cout << "File not found\n";
            return;
        }

        studentIndex.clear();
        attendanceStatus.clear();

        getline(file, courseCode);
        getline(file, date);
        getline(file, startTime);
        file >> duration;
        file.ignore();

        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            string index, status;

            getline(ss, index, ',');
            getline(ss, status, ',');

            studentIndex.push_back(index);
            attendanceStatus.push_back(status);
        }

        file.close();

        cout << "Session loaded\n";
    }
};

vector<Student> students;

void loadStudents() {
    ifstream file("students.txt");
    string line;

    while (getline(file, line)) {
        students.push_back(
            Student::fromFileString(line));
    }

    file.close();
}

void saveStudents() {
    ofstream file("students.txt");

    for (int i = 0; i < students.size(); i++) {
        file << students[i].toFileString()
             << endl;
    }

    file.close();
}

void registerStudent() {
    cin.ignore();

    string name, index, programme;

    cout << "Name: ";
    getline(cin, name);

    cout << "Index Number: ";
    getline(cin, index);

    cout << "Programme: ";
    getline(cin, programme);

    students.push_back(
        Student(name, index, programme));

    saveStudents();

    cout << "Student registered\n";
}

void viewStudents() {
    for (int i = 0; i < students.size(); i++) {
        students[i].display();
    }
}

void searchStudent() {
    string index;
    cout << "Enter Index Number: ";
    cin >> index;

    for (int i = 0; i < students.size(); i++) {
        if (students[i].getIndexNumber() == index) {
            students[i].display();
            return;
        }
    }

    cout << "Student not found\n";
}

int main() {

    loadStudents();

    int choice;

    do {
        cout << "\n===== Digital Attendance System =====\n";
        cout << "1. Register Student\n";
        cout << "2. View Students\n";
        cout << "3. Search Student\n";
        cout << "4. Create Attendance Session\n";
        cout << "5. Load Attendance Session\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        cin >> choice;

        switch (choice) {

            case 1:
                registerStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4: {
                string code, date, time;
                int duration;

                cout << "Course Code: ";
                cin >> code;

                cout << "Date (YYYY_MM_DD): ";
                cin >> date;

                cout << "Start Time: ";
                cin >> time;

                cout << "Duration (minutes): ";
                cin >> duration;

                AttendanceSession session(
                    code, date, time, duration);

                session.createSession(students);
                session.displayReport();
                session.saveToFile();

                break;
            }

            case 5: {
                string filename;

                cout << "Enter session filename: ";
                cin >> filename;

                AttendanceSession session;

                session.loadFromFile(filename);
                session.displayReport();

                int updateChoice;

                cout << "Update record? (1 Yes / 0 No): ";
                cin >> updateChoice;

                if (updateChoice == 1) {
                    session.updateAttendance();
                    session.saveToFile();
                }

                break;
            }

            case 6:
                cout << "Exiting program\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while (choice != 6);

    return 0;
}
