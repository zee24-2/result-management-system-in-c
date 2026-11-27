# Result Management System

A console-based student result management system written in C11. Supports dynamic student records, configurable subjects, CSV/binary persistence, academic insights, and class-wide analytics.

## Features

- **Authentication**: Password-protected admin login (3 attempts).
- **Configurable Subjects**: Up to 10 subjects with custom names and maximum marks, saved to `subjects.cfg`.
- **Student CRUD**:
  - Add individual students or bulk-input a batch
  - Partial field updates (Name, Marks, Attendance, or All fields)
  - Delete records with confirmation
  - Search by roll number or case-insensitive partial name match
  - Unsaved-changes warning on exit
- **File Operations**:
  - Save/load records in CSV (`students.csv`, with automatic backup to `students_backup.csv`)
  - Export sorted CSV (`students_sorted.csv`) by roll number, percentage, name, or rank
  - Save/load binary files (`students.dat`) with config compatibility validation
- **Academic Insights & Reports**:
  - Subject-wise toppers, overall topper, bottom N students, distinction list (`>= 75%`), and failed students
  - Individual performance report cards with attendance warnings (`< 75%`)
  - Class analytics dashboard (mean, median, standard deviation, grade distribution bar chart, and per-subject averages)

## Build & Run

Requires `gcc` and `make`.

```bash
make        # Build the 'rms' executable
make run    # Build and run
make clean  # Remove object files and executable
```

## Grading Scale

A student must score at least `40.0` (`PASS_MARK`) in **every** subject to pass overall.

| Percentage | Grade |
|---|---|
| `>= 75%` | A |
| `>= 60%` | B |
| `>= 50%` | C |
| `>= 40%` | D |
| `< 40%` or any subject failed | F |

## Project Structure

- `main.c` — Entry point and interactive menus
- `student.h` — Data structures, constants, and function prototypes
- `student.c` — Student CRUD, bulk input, and result calculation
- `file_ops.c` — CSV and binary file I/O
- `analytics.c` — Insights, report cards, and class dashboard
- `utilities.c` — Authentication, config management, ranking, statistics, and comparators
- `Makefile` — Build configuration
