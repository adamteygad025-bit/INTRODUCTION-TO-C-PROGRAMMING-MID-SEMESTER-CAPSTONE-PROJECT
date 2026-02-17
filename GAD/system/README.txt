Digital Attendance System

Course Code: EEE227
Programme: HND Electrical Engineering Level 200
Assessment Type: Mid Semester Capstone Project

Project Description

This project is a console based Digital Attendance System developed in C++.
It replaces paper based lecture attendance with a persistent digital solution.
The system stores student records and attendance sessions using text files.
Data remains available after the program closes.

Problem Addressed

Manual attendance causes:
• Lecture delays
• Lost records
• Poor summary reporting
• Difficulty tracking student participation

This system solves these issues using structured programming and file storage.

Key Features

Student Management
• Register students
• View all registered students
• Search students by index number
• Save student records to file
• Load student records automatically at startup

Attendance Session Management
• Create lecture session with course code, date, start time, and duration
• Mark attendance as Present, Absent, or Late
• Update attendance records
• Save session to file
• Load existing session from file

Reports and Summary
• Display full attendance list for a session
• Display summary totals for Present, Absent, and Late

Technical Details

Programming Language: C++
Interface: Console based
Data Storage: Text files using fstream
Platform: Windows
Development Environment: VS Code

File Structure

digital-attendance-system
main.cpp
students.txt
session_COURSECODE_DATE.txt
README.txt

How the System Works

1. On startup, the program loads students from students.txt.
2. Users manage students through the main menu.
3. When creating a session, the program records attendance for all registered students.
4. The session is saved as a text file using the format:

session_COURSECODE_YYYY_MM_DD.txt

5. Users can later load a session file, view the report, and update records if needed.

Compilation Instructions

Open terminal in project folder.

Compile using:
g++ main.cpp -o attendance

Run using:
attendance.exe

Version Control

The project uses GitHub for version control.
Commits were made weekly to show steady development progress.

Learning Outcomes Demonstrated

• Use of classes and objects
• Use of vectors
• File handling with fstream
• Menu driven program design
• Persistent data storage
• Input handling and control structures
• Practical problem solving in engineering context

Author

Student Name:
Index Number:
Programme: HND Electrical Engineering Level 200

End of README.
