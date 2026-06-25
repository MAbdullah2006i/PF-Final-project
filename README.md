# The Campus Analytics Engine

A menu-driven C++ Programming Fundamentals project for managing and
analyzing campus student, course, attendance, grade, and fee data.

## Project structure

The implementation is split into the exact eight required `.cpp` units.
Each of the seven modules has its own GitHub-friendly folder:

```text
Campus_Analytics_Engine/
|-- main.cpp
|-- M1_filehandler/
|   |-- filehandler.cpp
|   `-- filehandler.h
|-- M2_student_ops/
|   |-- student_ops.cpp
|   `-- student_ops.h
|-- M3_course_ops/
|   |-- course_ops.cpp
|   `-- course_ops.h
|-- M4_attendance/
|   |-- attendance.cpp
|   `-- attendance.h
|-- M5_grades/
|   |-- grades.cpp
|   `-- grades.h
|-- M6_fee_tracker/
|   |-- fee_tracker.cpp
|   `-- fee_tracker.h
|-- M7_reports/
|   |-- reports.cpp
|   `-- reports.h
|-- students.txt
|-- courses.txt
|-- enrollments.txt
|-- attendance_log.txt
|-- fees.txt
|-- campus_analytics.exe
`-- README.md
```

- `main.cpp` - entry point and three-level nested menus
- `M1_filehandler` - CSV-style TXT reading, writing, appending, and search
- `M2_student_ops` - student validation and record operations
- `M3_course_ops` - enrollment, dropping, prerequisites, and credit load
- `M4_attendance` - attendance, percentages, shortage, daily sheet, and undo
- `M5_grades` - marks, weighted totals, grades, GPA, and statistics
- `M6_fee_tracker` - payments, manual date arithmetic, fines, and receipts
- `M7_reports` - merit, defaulter, result, and department reports

The five supplied data files are included unchanged:

- `students.txt`
- `courses.txt`
- `enrollments.txt`
- `attendance_log.txt`
- `fees.txt`

## Grade storage note

The assignment says the submission must contain exactly five TXT data files,
but its prerequisite specification also refers to a grades file that is not
included in that list or in the supplied archive. To satisfy both requirements,
grade fields are appended to matching rows in `enrollments.txt` only after
marks are entered. The original enrollment fields remain unchanged:

`enrollment_id, roll_no, course_code, semester, enrollment_date, status`

The optional added fields are:

`quiz_average, assignment_average, mid_marks, final_marks, weighted_total,
letter_grade, gpa_points`

## Compile and run

### Visual Studio Community 2026

This folder contains a ready-to-open Visual Studio solution:

`Campus_Analytics_Engine.sln`

Before opening it for the first time:

1. Open **Visual Studio Installer**.
2. Find **Visual Studio Community 2026** and select **Modify**.
3. Select the **Desktop development with C++** workload.
4. Make sure the MSVC v143 build tools and a Windows 10 or 11 SDK are selected.
5. Finish the installation.

To build and run:

1. Double-click `Campus_Analytics_Engine.sln`.
2. Choose `Debug` and `x64` from the top toolbar.
3. Select **Build > Build Solution**, or press `Ctrl+Shift+B`.
4. Press `Ctrl+F5` to run without the debugger, or `F5` to debug.

All eight `.cpp` files and all seven headers are already added to the project.
The five TXT data files are copied beside the Visual Studio build automatically,
so the program can read and update them when it runs.

### Command-line alternatives

Open a terminal in this folder and compile all eight implementation files.

### Windows with MinGW g++

```text
g++ -std=c++11 -Wall -Wextra main.cpp M1_filehandler/filehandler.cpp M2_student_ops/student_ops.cpp M3_course_ops/course_ops.cpp M4_attendance/attendance.cpp M5_grades/grades.cpp M6_fee_tracker/fee_tracker.cpp M7_reports/reports.cpp -o campus_analytics.exe
campus_analytics.exe
```

### Linux or macOS

```text
g++ -std=c++11 -Wall -Wextra main.cpp M1_filehandler/filehandler.cpp M2_student_ops/student_ops.cpp M3_course_ops/course_ops.cpp M4_attendance/attendance.cpp M5_grades/grades.cpp M6_fee_tracker/fee_tracker.cpp M7_reports/reports.cpp -o campus_analytics
./campus_analytics
```

Run the program from this project folder so it can locate the five TXT files.

A self-contained Windows build, `campus_analytics.exe`, is also included and
can be run directly from this folder.

## Main features

- Roll validation using `substr` and character checks
- Duplicate prevention, CGPA validation, updates, and soft deletion
- Active-student selection sort by roll number
- Bonus search-as-you-type prefix matching
- Course capacity, duplicate enrollment, 21-credit limit, and prerequisites
- Attendance P/A/L entry, late half-credit, shortage flag, and one-step undo
- Best-three-of-five quizzes without an STL sorting function
- Weighted totals, attendance penalty, letter grades, GPA, and statistics
- Manual DD-MM-YYYY validation and date arithmetic without `<ctime>`
- Late fine at 2% per complete overdue week
- Merit, attendance, fee, semester-result, and department reports
- Report export by temporarily redirecting `cout` to an output file
- Quoted comma support in TXT fields, including the supplied `Khan, Ahmed`

## Sample run

```text
=============================================
       THE CAMPUS ANALYTICS ENGINE
=============================================

=== Main Menu ===
1. Academic management
2. Finance management
3. Analytics and reports
0. Exit
Choice: 3

=== Analytics and Reports ===
1. Open report actions
0. Back
Choice: 1

--- Report Actions ---
1. Merit list
2. Attendance defaulters
3. Fee defaulters
4. Semester result
5. Department summary
6. Export report to TXT
0. Back
Choice: 1

MERIT LIST
Rank   Roll Number    Student Name                CGPA
--------------------------------------------------------------
1      BSAI-23-006    Sana Pervez                 3.90
```

## Programming Fundamentals restrictions followed

- No `algorithm` header or STL sorting/searching functions
- No map, unordered map, or set containers
- No OOP type declarations
- No regular expressions
- No `ctime`
- No hardcoded student, course, attendance, enrollment, or fee records
- Sorting uses manually written selection sort or bubble sort
- Grouping and cross-file lookups use loops, arrays, vectors, and structs

## Suggested Git commit sequence

Create the repository before development and commit each completed module.
Descriptive examples:

1. `Add generic TXT file handling module`
2. `Implement validated student operations`
3. `Implement course enrollment and prerequisite checks`
4. `Add attendance marking shortage and undo`
5. `Add grade calculations GPA and statistics`
6. `Implement fee payments date arithmetic and receipts`
7. `Add formatted analytics report module`
8. `Integrate three-level menu system`
9. `Add supplied datasets documentation and final checks`

Do not submit the whole project as one first commit; the rubric explicitly
requires meaningful module-by-module history.

## Viva preparation map

- TXT parser: `parseCSVLine` in `M1_filehandler/filehandler.cpp`
- Selection sort: `listActiveStudents` and `printMeritList`
- Nested file lookup: `getCreditLoad`
- Accumulator: `getAttendancePct`
- Excluding two minimum values: `bestThreeOfFive`
- Credit-weighted average: `computeGPA`
- Manual date conversion: `daysBetween`
- Bubble sort: `getDefaulters`
- Parallel arrays: `printDepartmentSummary`
- Cross-module chain example:
  `printSemesterResult -> getStoredGrade / computeGPA / getAttendancePct`
