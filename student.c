#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "student.h"

/* ═══════════════════════════════════════════════════════════════════
   SHARED HELPER: INPUT ONE STUDENT
   ═══════════════════════════════════════════════════════════════════ */

static void input_marks_and_recalc(Student *s)
{
    int total_max = 0;
    float sum = 0.0f;
    s->overall_pass = 1;

    for (int j = 0; j < g_cfg.subject_count; j++)
    {
        float m;
        while (1)
        {
            printf("Marks for %s (0-%d): ", g_cfg.subject_names[j], g_cfg.max_marks[j]);
            if (scanf("%f", &m) != 1)
            {
                clear_input_buffer();
                printf("Invalid input. Try again: ");
                continue;
            }
            if (m < 0 || m > g_cfg.max_marks[j])
            {
                printf("Marks must be between 0 and %d. Try again: ", g_cfg.max_marks[j]);
                continue;
            }
            break;
        }
        s->marks[j] = m;
        s->subject_pass[j] = (m >= PASS_MARK) ? 1 : 0;
        if (!s->subject_pass[j]) s->overall_pass = 0;
        sum += m;
        total_max += g_cfg.max_marks[j];
    }
    clear_input_buffer();

    s->total      = sum;
    s->percentage = (total_max > 0) ? (sum / total_max) * 100.0f : 0.0f;
    s->grade      = calculate_grade(s->percentage, s->overall_pass);
}

static void input_one_student(Student *s, Student *existing, int existing_count)
{
    printf("Roll number: ");
    while (1)
    {
        if (scanf("%d", &s->roll_number) != 1)
        {
            clear_input_buffer();
            printf("Invalid input. Enter roll number: ");
            continue;
        }
        if (roll_exists(existing, existing_count, s->roll_number, -1))
        {
            printf("Duplicate roll number. Enter unique roll number: ");
            continue;
        }
        break;
    }
    clear_input_buffer();

    printf("Name: ");
    read_full_name(s->name, NAME_LENGTH);

    input_marks_and_recalc(s);

    float att;
    while (1)
    {
        printf("Attendance percentage (0-100): ");
        if (scanf("%f", &att) != 1)
        {
            clear_input_buffer();
            printf("Invalid input. Try again: ");
            continue;
        }
        if (att < 0 || att > 100)
        {
            printf("Attendance must be 0-100. Try again: ");
            continue;
        }
        break;
    }
    clear_input_buffer();
    s->attendance = att;
}

/* ═══════════════════════════════════════════════════════════════════
   ADD A SINGLE STUDENT (dynamic resize)
   ═══════════════════════════════════════════════════════════════════ */

void add_student(Student **students, int *count, int *capacity)
{
    if (!ensure_capacity(students, *count, capacity))
        return;

    Student *s = &(*students)[*count];
    memset(s, 0, sizeof(Student));

    printf("\n--- Add New Student ---\n");
    input_one_student(s, *students, *count);

    (*count)++;
    g_is_dirty = 1;
    printf("Student added successfully.\n");
}

/* ═══════════════════════════════════════════════════════════════════
   BULK INPUT (initial load)
   ═══════════════════════════════════════════════════════════════════ */

void input_students(Student *students, int count)
{
    for (int i = 0; i < count; i++)
    {
        memset(&students[i], 0, sizeof(Student));
        printf("\nStudent %d\n", i + 1);
        input_one_student(&students[i], students, i);
    }
    g_is_dirty = 1;
}

/* ═══════════════════════════════════════════════════════════════════
   CALCULATE / RECALCULATE RESULTS
   ═══════════════════════════════════════════════════════════════════ */

void calculate_results(Student *students, int count)
{
    int total_max = 0;
    for (int j = 0; j < g_cfg.subject_count; j++)
        total_max += g_cfg.max_marks[j];

    for (int i = 0; i < count; i++)
    {
        float sum = 0.0f;
        students[i].overall_pass = 1;

        for (int j = 0; j < g_cfg.subject_count; j++)
        {
            sum += students[i].marks[j];
            students[i].subject_pass[j] = (students[i].marks[j] >= PASS_MARK) ? 1 : 0;
            if (!students[i].subject_pass[j]) students[i].overall_pass = 0;
        }

        students[i].total      = sum;
        students[i].percentage = (total_max > 0) ? (sum / total_max) * 100.0f : 0.0f;
        students[i].grade      = calculate_grade(students[i].percentage, students[i].overall_pass);
    }

    assign_ranks(students, count);
}

/* ═══════════════════════════════════════════════════════════════════
   DISPLAY ALL
   ═══════════════════════════════════════════════════════════════════ */

void display_students(Student *students, int count)
{
    if (count == 0) { printf("No records available.\n"); return; }

    print_line();
    printf("%-5s %-20s %-10s %-10s %-6s %-5s %-10s\n",
           "Roll", "Name", "Total", "Percentage", "Grade", "Rank", "Attendance");
    print_line();

    for (int i = 0; i < count; i++)
    {
        printf("%-5d %-20s %-10.2f %-10.2f%% %-6c %-5d %-10.1f%%\n",
               students[i].roll_number,
               students[i].name,
               students[i].total,
               students[i].percentage,
               students[i].grade,
               students[i].rank,
               students[i].attendance);
    }
    print_line();
}

/* ═══════════════════════════════════════════════════════════════════
   UPDATE
   ═══════════════════════════════════════════════════════════════════ */

void update_student(Student *students, int count)
{
    if (count == 0) { printf("No records to update.\n"); return; }

    int roll;
    printf("Enter roll number to update: ");
    while (scanf("%d", &roll) != 1) { clear_input_buffer(); printf("Invalid: "); }
    clear_input_buffer();

    for (int i = 0; i < count; i++)
    {
        if (students[i].roll_number != roll) continue;

        printf("Found: %s — what would you like to update?\n", students[i].name);
        printf("  1. Name\n");
        printf("  2. Marks\n");
        printf("  3. Attendance\n");
        printf("  4. All fields (including Roll Number)\n");
        printf("  5. Cancel\n");
        printf("Choice: ");
        int opt;
        if (scanf("%d", &opt) != 1) { clear_input_buffer(); printf("Update cancelled.\n"); return; }
        clear_input_buffer();
        if (opt == 5) { printf("Update cancelled.\n"); return; }

        if (opt == 4)
        {
            int new_roll;
            printf("New roll number (current: %d): ", students[i].roll_number);
            while (1)
            {
                if (scanf("%d", &new_roll) != 1) { clear_input_buffer(); printf("Invalid: "); continue; }
                if (roll_exists(students, count, new_roll, i)) { printf("Duplicate. Try again: "); continue; }
                break;
            }
            clear_input_buffer();
            students[i].roll_number = new_roll;
        }

        if (opt == 1 || opt == 4)
        {
            printf("New name: ");
            read_full_name(students[i].name, NAME_LENGTH);
        }

        if (opt == 2 || opt == 4)
        {
            input_marks_and_recalc(&students[i]);
        }

        if (opt == 3 || opt == 4)
        {
            float att;
            while (1)
            {
                printf("Attendance %% (0-100): ");
                if (scanf("%f", &att) != 1) { clear_input_buffer(); continue; }
                if (att < 0 || att > 100)   { printf("Must be 0-100. "); continue; }
                break;
            }
            clear_input_buffer();
            students[i].attendance = att;
        }

        if (opt < 1 || opt > 4)
        {
            printf("Invalid option. Update cancelled.\n");
            return;
        }

        g_is_dirty = 1;
        printf("Student updated successfully.\n");
        return;
    }

    printf("No student found with roll number %d.\n", roll);
}

/* ═══════════════════════════════════════════════════════════════════
   SEARCH (by roll OR by name)
   ═══════════════════════════════════════════════════════════════════ */

void search_student(Student *students, int count)
{
    if (count == 0) { printf("No records available.\n"); return; }

    printf("Search by: 1) Roll Number  2) Name\nChoice: ");
    int choice;
    if (scanf("%d", &choice) != 1) { clear_input_buffer(); return; }
    clear_input_buffer();

    if (choice == 1)
    {
        int roll;
        printf("Enter roll number: ");
        scanf("%d", &roll);
        clear_input_buffer();

        int found = 0;
        for (int i = 0; i < count; i++)
        {
            if (students[i].roll_number == roll)
            {
                printf("\nRoll       : %d\n", students[i].roll_number);
                printf("Name       : %s\n",   students[i].name);
                printf("Total      : %.2f\n", students[i].total);
                printf("Percentage : %.2f%%\n", students[i].percentage);
                printf("Grade      : %c\n",   students[i].grade);
                printf("Rank       : %d\n",   students[i].rank);
                printf("Attendance : %.1f%%\n", students[i].attendance);
                printf("Status     : %s\n",   students[i].overall_pass ? "PASS" : "FAIL");
                found = 1;
                break;
            }
        }
        if (!found) printf("No student found with roll number %d.\n", roll);
    }
    else if (choice == 2)
    {
        char query[NAME_LENGTH];
        printf("Enter name (or part of name): ");
        read_full_name(query, NAME_LENGTH);

        /* Case-insensitive partial match */
        char q_lower[NAME_LENGTH];
        for (int k = 0; query[k]; k++) q_lower[k] = tolower((unsigned char)query[k]);
        q_lower[strlen(query)] = '\0';

        int found = 0;
        for (int i = 0; i < count; i++)
        {
            char n_lower[NAME_LENGTH];
            for (int k = 0; students[i].name[k]; k++)
                n_lower[k] = tolower((unsigned char)students[i].name[k]);
            n_lower[strlen(students[i].name)] = '\0';

            if (strstr(n_lower, q_lower))
            {
                printf("  Roll %-4d | %-20s | %.2f%% | Grade %c\n",
                       students[i].roll_number,
                       students[i].name,
                       students[i].percentage,
                       students[i].grade);
                found = 1;
            }
        }
        if (!found) printf("No student matching \"%s\".\n", query);
    }
    else
    {
        printf("Invalid choice.\n");
    }
}

/* ═══════════════════════════════════════════════════════════════════
   DELETE
   ═══════════════════════════════════════════════════════════════════ */

void delete_student(Student *students, int *count)
{
    if (*count == 0) { printf("No records to delete.\n"); return; }

    int roll;
    printf("Enter roll number to delete: ");
    if (scanf("%d", &roll) != 1) { clear_input_buffer(); return; }
    clear_input_buffer();

    for (int i = 0; i < *count; i++)
    {
        if (students[i].roll_number != roll) continue;

        printf("Found: %s (Roll %d) — confirm delete? (y/n): ",
               students[i].name, students[i].roll_number);
        char ch;
        scanf(" %c", &ch);
        clear_input_buffer();

        if (tolower(ch) != 'y') { printf("Deletion cancelled.\n"); return; }

        for (int j = i; j < *count - 1; j++)
            students[j] = students[j + 1];

        (*count)--;
        g_is_dirty = 1;
        printf("Student record deleted successfully.\n");
        return;
    }

    printf("No student found with roll number %d.\n", roll);
}
