#include "M4_attendance/attendance.h"
#include "M3_course_ops/course_ops.h"
#include "M6_fee_tracker/fee_tracker.h"
#include "M5_grades/grades.h"
#include "M7_reports/reports.h"
#include "M2_student_ops/student_ops.h"

#include <cctype>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

static string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

static int readInt(const string& prompt) {
    while (true) {
        string text = readText(prompt);
        stringstream parser(text);
        int value;
        char extra;
        if ((parser >> value) && !(parser >> extra)) {
            return value;
        }
        cout << "Please enter a valid whole number.\n";
    }
}

static double readDouble(const string& prompt) {
    while (true) {
        string text = readText(prompt);
        stringstream parser(text);
        double value;
        char extra;
        if ((parser >> value) && !(parser >> extra)) {
            return value;
        }
        cout << "Please enter a valid number.\n";
    }
}

static string lowerText(string text) {
    for (int i = 0; i < static_cast<int>(text.length()); i++) {
        text[i] = static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
    }
    return text;
}

static void pauseScreen() {
    readText("\nPress Enter to continue...");
}

static void printStudent(const Row& student) {
    if (student.size() < 6) {
        cout << "Student not found.\n";
        return;
    }

    cout << left
         << setw(16) << "Roll Number:" << student[0] << "\n"
         << setw(16) << "Name:" << student[1] << "\n"
         << setw(16) << "Department:" << student[2] << "\n"
         << setw(16) << "Semester:" << student[3] << "\n"
         << setw(16) << "CGPA:" << student[4] << "\n"
         << setw(16) << "Status:" << student[5] << "\n";
}

static void printStudentTable(const Table& students) {
    cout << left << setw(15) << "Roll Number"
         << setw(28) << "Name"
         << setw(26) << "Department"
         << setw(10) << "Semester"
         << setw(8) << "CGPA"
         << setw(10) << "Status" << "\n";
    cout << string(97, '-') << "\n";

    for (int i = 0; i < static_cast<int>(students.size()); i++) {
        if (students[i].size() >= 6) {
            cout << left << setw(15) << students[i][0]
                 << setw(28) << students[i][1]
                 << setw(26) << students[i][2]
                 << setw(10) << students[i][3]
                 << setw(8) << students[i][4]
                 << setw(10) << students[i][5] << "\n";
        }
    }
}

static void searchAsYouType() {
    Table students = listActiveStudents();
    string prefix;

    cout << "\nEnter one character per step. Enter 0 to stop, "
         << "- to erase the last character.\n";

    while (true) {
        string entry = readText("Next character: ");
        if (entry == "0") {
            break;
        }
        if (entry == "-") {
            if (!prefix.empty()) {
                prefix.erase(prefix.length() - 1);
            }
        } else if (!entry.empty()) {
            prefix += entry[0];
        }

        string wanted = lowerText(prefix);
        cout << "\nMatching students for prefix \"" << prefix << "\":\n";
        int matches = 0;

        for (int i = 0; i < static_cast<int>(students.size()); i++) {
            string name = lowerText(students[i][1]);
            if (wanted.length() <= name.length()
                && name.substr(0, wanted.length()) == wanted) {
                cout << students[i][0] << " - " << students[i][1] << "\n";
                matches++;
            }
        }

        if (matches == 0) {
            cout << "No matching active students.\n";
        }
    }
}

static void studentMenu() {
    while (true) {
        cout << "\n--- Student Operations ---\n"
             << "1. Add student\n"
             << "2. Search by roll number\n"
             << "3. Search by name\n"
             << "4. Search as you type (bonus)\n"
             << "5. Update student\n"
             << "6. Soft-delete student\n"
             << "7. List active students\n"
             << "0. Back\n";
        int choice = readInt("Choice: ");

        if (choice == 0) return;

        if (choice == 1) {
            string roll = readText("Roll number: ");
            string name = readText("Name: ");
            string department = readText("Department: ");
            int semester = readInt("Semester: ");
            double cgpa = readDouble("CGPA: ");
            cout << (addStudent(roll, name, department, semester, cgpa)
                     ? "Student added successfully.\n"
                     : "Student could not be added.\n");
        } else if (choice == 2) {
            printStudent(searchByRoll(readText("Roll number: ")));
        } else if (choice == 3) {
            Table matches = searchByName(readText("Name or part of name: "));
            printStudentTable(matches);
        } else if (choice == 4) {
            searchAsYouType();
        } else if (choice == 5) {
            string roll = readText("Roll number: ");
            cout << "Fields: name, department, semester, cgpa, status\n";
            string field = lowerText(readText("Field to update: "));
            string value = readText("New value: ");
            cout << (updateStudent(roll, field, value)
                     ? "Student updated.\n"
                     : "Update failed. Check the roll, field, and value.\n");
        } else if (choice == 6) {
            cout << (softDelete(readText("Roll number: "))
                     ? "Student marked inactive.\n"
                     : "Student could not be updated.\n");
        } else if (choice == 7) {
            printStudentTable(listActiveStudents());
        } else {
            cout << "Unknown option.\n";
        }
        pauseScreen();
    }
}

static void courseMenu() {
    while (true) {
        cout << "\n--- Course Operations ---\n"
             << "1. Enroll student\n"
             << "2. Drop course\n"
             << "3. Show credit load\n"
             << "4. Check prerequisite\n"
             << "5. List enrolled students\n"
             << "0. Back\n";
        int choice = readInt("Choice: ");

        if (choice == 0) return;

        string roll;
        string course;
        int semester;

        if (choice == 1) {
            roll = readText("Roll number: ");
            course = readText("Course code: ");
            semester = readInt("Semester: ");
            string date = readText("Enrollment date (DD-MM-YYYY): ");
            EnrollResult result = enrollStudent(roll, course, semester, date);
            cout << enrollResultMessage(result) << "\n";
        } else if (choice == 2) {
            roll = readText("Roll number: ");
            course = readText("Course code: ");
            semester = readInt("Semester: ");
            cout << (dropCourse(roll, course, semester)
                     ? "Course dropped.\n"
                     : "Drop denied. Attendance may already exist.\n");
        } else if (choice == 3) {
            roll = readText("Roll number: ");
            semester = readInt("Semester: ");
            cout << "Credit load: " << getCreditLoad(roll, semester) << "\n";
        } else if (choice == 4) {
            roll = readText("Roll number: ");
            course = readText("Course code: ");
            cout << (checkPrerequisite(roll, course)
                     ? "Prerequisite requirement is satisfied.\n"
                     : "Prerequisite requirement is not satisfied.\n");
        } else if (choice == 5) {
            course = readText("Course code: ");
            semester = readInt("Semester: ");
            printStudentTable(listEnrolledStudents(course, semester));
        } else {
            cout << "Unknown option.\n";
        }
        pauseScreen();
    }
}

static void attendanceMenu() {
    while (true) {
        cout << "\n--- Attendance Operations ---\n"
             << "1. Mark attendance\n"
             << "2. Calculate attendance percentage\n"
             << "3. Show shortage list\n"
             << "4. Undo last marked session\n"
             << "5. Print daily sheet\n"
             << "0. Back\n";
        int choice = readInt("Choice: ");

        if (choice == 0) return;

        if (choice == 1) {
            string course = readText("Course code: ");
            int semester = readInt("Semester: ");
            string date = readText("Session date (DD-MM-YYYY): ");
            cout << (markAttendance(course, semester, date)
                     ? "Attendance saved.\n"
                     : "Attendance was not saved.\n");
        } else if (choice == 2) {
            string roll = readText("Roll number: ");
            string course = readText("Course code: ");
            cout << fixed << setprecision(2)
                 << "Attendance: " << getAttendancePct(roll, course)
                 << "%\n";
        } else if (choice == 3) {
            printAttendanceDefaulters();
        } else if (choice == 4) {
            cout << (undoLastSession()
                     ? "The last session was undone.\n"
                     : "No attendance backup is available.\n");
        } else if (choice == 5) {
            string course = readText("Course code: ");
            string date = readText("Session date (DD-MM-YYYY): ");
            printDailySheet(course, date);
        } else {
            cout << "Unknown option.\n";
        }
        pauseScreen();
    }
}

static vector<double> readMarkArray(const string& label, int count,
                                    double maximum) {
    vector<double> marks;
    for (int i = 0; i < count; i++) {
        while (true) {
            stringstream prompt;
            prompt << label << " " << i + 1 << " (0-" << maximum << "): ";
            double mark = readDouble(prompt.str());
            if (mark >= 0.0 && mark <= maximum) {
                marks.push_back(mark);
                break;
            }
            cout << "Mark is outside the allowed range.\n";
        }
    }
    return marks;
}

static void gradesMenu() {
    while (true) {
        cout << "\n--- Grade Operations ---\n"
             << "1. Enter marks\n"
             << "2. Calculate semester GPA\n"
             << "3. Show course statistics\n"
             << "4. View stored grade\n"
             << "0. Back\n";
        int choice = readInt("Choice: ");

        if (choice == 0) return;

        string roll;
        string course;
        int semester;

        if (choice == 1) {
            roll = readText("Roll number: ");
            course = readText("Course code: ");
            semester = readInt("Semester: ");
            int quizCount = readInt("Number of quizzes (1-5): ");
            while (quizCount < 1 || quizCount > 5) {
                quizCount = readInt("Enter a value from 1 to 5: ");
            }
            int assignmentCount = readInt("Number of assignments: ");
            while (assignmentCount < 1 || assignmentCount > 20) {
                assignmentCount = readInt("Enter a value from 1 to 20: ");
            }
            vector<double> quizzes =
                readMarkArray("Quiz", quizCount, 100.0);
            vector<double> assignments =
                readMarkArray("Assignment", assignmentCount, 100.0);
            double mid = readDouble("Midterm marks (0-40): ");
            double finalMarks = readDouble("Final marks (0-60): ");
            cout << (enterMarks(roll, course, semester, quizzes,
                                assignments, mid, finalMarks)
                     ? "Marks and computed grade saved.\n"
                     : "Marks could not be saved. Check all ranges and enrollment.\n");
        } else if (choice == 2) {
            roll = readText("Roll number: ");
            semester = readInt("Semester: ");
            cout << fixed << setprecision(2)
                 << "Semester GPA: " << computeGPA(roll, semester) << "\n";
        } else if (choice == 3) {
            course = readText("Course code: ");
            semester = readInt("Semester: ");
            Stats stats = computeClassState(course, semester);
            cout << fixed << setprecision(2)
                 << "Highest: " << stats.highest << "\n"
                 << "Lowest:  " << stats.lowest << "\n"
                 << "Mean:    " << stats.mean << "\n"
                 << "Median:  " << stats.median << "\n";
        } else if (choice == 4) {
            roll = readText("Roll number: ");
            course = readText("Course code: ");
            semester = readInt("Semester: ");
            GradeRecord record;
            if (getStoredGrade(roll, course, semester, record)) {
                cout << fixed << setprecision(2)
                     << "Quiz average:       " << record.quizAverage << "\n"
                     << "Assignment average: " << record.assignmentAverage << "\n"
                     << "Midterm:            " << record.midMarks << "\n"
                     << "Final:              " << record.finalMarks << "\n"
                     << "Weighted total:     " << record.weightedTotal << "\n"
                     << "Letter grade:       " << record.letterGrade << "\n"
                     << "GPA points:         " << record.gpaPoints << "\n";
            } else {
                cout << "No stored grade was found.\n";
            }
        } else {
            cout << "Unknown option.\n";
        }
        pauseScreen();
    }
}

static void academicMenu() {
    while (true) {
        cout << "\n=== Academic Management ===\n"
             << "1. Student operations\n"
             << "2. Course operations\n"
             << "3. Attendance operations\n"
             << "4. Grade operations\n"
             << "0. Back\n";
        int choice = readInt("Choice: ");

        if (choice == 0) return;
        if (choice == 1) studentMenu();
        else if (choice == 2) courseMenu();
        else if (choice == 3) attendanceMenu();
        else if (choice == 4) gradesMenu();
        else cout << "Unknown option.\n";
    }
}

static void feeMenu() {
    while (true) {
        cout << "\n--- Fee Operations ---\n"
             << "1. Record payment\n"
             << "2. Calculate paid-date late fine\n"
             << "3. Generate receipt\n"
             << "4. List fee defaulters\n"
             << "0. Back\n";
        int choice = readInt("Choice: ");

        if (choice == 0) return;

        string roll;
        int semester;

        if (choice == 1) {
            roll = readText("Roll number: ");
            semester = readInt("Semester: ");
            double amount = readDouble("Payment amount: ");
            string date = readText("Payment date (DD-MM-YYYY): ");
            string method = readText("Payment method: ");
            cout << (recordPayment(roll, semester, amount, date, method)
                     ? "Payment recorded.\n"
                     : "Payment could not be recorded.\n");
        } else if (choice == 2) {
            roll = readText("Roll number: ");
            semester = readInt("Semester: ");
            cout << fixed << setprecision(2)
                 << "Late fine: " << computeLateFine(roll, semester) << "\n";
        } else if (choice == 3) {
            roll = readText("Roll number: ");
            semester = readInt("Semester: ");
            generateReceipt(roll, semester);
        } else if (choice == 4) {
            printFeeDefaulters(readText("Current date (DD-MM-YYYY): "));
        } else {
            cout << "Unknown option.\n";
        }
        pauseScreen();
    }
}

static void financeMenu() {
    while (true) {
        cout << "\n=== Finance Management ===\n"
             << "1. Fee tracker\n"
             << "0. Back\n";
        int choice = readInt("Choice: ");
        if (choice == 0) return;
        if (choice == 1) feeMenu();
        else cout << "Unknown option.\n";
    }
}

static void reportActionsMenu() {
    while (true) {
        cout << "\n--- Report Actions ---\n"
             << "1. Merit list\n"
             << "2. Attendance defaulters\n"
             << "3. Fee defaulters\n"
             << "4. Semester result\n"
             << "5. Department summary\n"
             << "6. Export report to TXT\n"
             << "0. Back\n";
        int choice = readInt("Choice: ");

        if (choice == 0) return;

        if (choice == 1) {
            printMeritList();
        } else if (choice == 2) {
            printAttendanceDefaulters();
        } else if (choice == 3) {
            printFeeDefaulters(readText("Current date (DD-MM-YYYY): "));
        } else if (choice == 4) {
            printSemesterResult(readInt("Semester: "));
        } else if (choice == 5) {
            printDepartmentSummary();
        } else if (choice == 6) {
            cout << "Report names: merit, attendance, fees, result, department\n";
            string reportName = lowerText(readText("Report name: "));
            string filename = readText("Output TXT filename: ");
            int semester = 0;
            string currentDate = "01-01-2000";
            if (reportName == "result") {
                semester = readInt("Semester: ");
            }
            if (reportName == "fees") {
                currentDate = readText("Current date (DD-MM-YYYY): ");
            }
            cout << (exportReportToFile(reportName, filename,
                                       semester, currentDate)
                     ? "Report exported.\n"
                     : "Report export failed.\n");
        } else {
            cout << "Unknown option.\n";
        }
        pauseScreen();
    }
}

static void reportsMenu() {
    while (true) {
        cout << "\n=== Analytics and Reports ===\n"
             << "1. Open report actions\n"
             << "0. Back\n";
        int choice = readInt("Choice: ");
        if (choice == 0) return;
        if (choice == 1) reportActionsMenu();
        else cout << "Unknown option.\n";
    }
}

int main() {
    cout << "=============================================\n"
         << "       THE CAMPUS ANALYTICS ENGINE\n"
         << "=============================================\n";

    while (true) {
        cout << "\n=== Main Menu ===\n"
             << "1. Academic management\n"
             << "2. Finance management\n"
             << "3. Analytics and reports\n"
             << "0. Exit\n";
        int choice = readInt("Choice: ");

        if (choice == 0) {
            cout << "Campus Analytics Engine closed safely.\n";
            return 0;
        }
        if (choice == 1) academicMenu();
        else if (choice == 2) financeMenu();
        else if (choice == 3) reportsMenu();
        else cout << "Unknown option.\n";
    }
}
