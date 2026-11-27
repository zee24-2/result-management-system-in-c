#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

void subject_wise_topper(Student *students, int count)
{
    if (count == 0) { printf("No records available.\n"); return; }

    print_line();
    printf("%30s\n", "SUBJECT-WISE TOPPERS");
    print_line();

    for (int s = 0; s < g_cfg.subject_count; s++)
    {
        int top = 0;
        for (int i = 1; i < count; i++)
            if (students[i].marks[s] > students[top].marks[s])
                top = i;

        printf("%-20s => Roll %-4d | %-20s | %.2f / %d\n",
               g_cfg.subject_names[s],
               students[top].roll_number,
               students[top].name,
               students[top].marks[s],
               g_cfg.max_marks[s]);
    }
    print_line();
}

void overall_topper(Student *students, int count)
{
    if (count == 0) { printf("No records available.\n"); return; }

    int top = 0;
    for (int i = 1; i < count; i++)
        if (students[i].percentage > students[top].percentage)
            top = i;

    print_line();
    printf("%30s\n", "OVERALL TOPPER");
    print_line();
    printf("Name       : %s\n", students[top].name);
    printf("Roll       : %d\n", students[top].roll_number);
    printf("Percentage : %.2f%%\n", students[top].percentage);
    printf("Grade      : %c\n", students[top].grade);
    printf("Rank       : %d\n", students[top].rank);
    print_line();
}

void bottom_n_students(Student *students, int count)
{
    if (count == 0) { printf("No records available.\n"); return; }

    int n;
    printf("Show bottom how many students? ");
    if (scanf("%d", &n) != 1) { clear_input_buffer(); return; }
    clear_input_buffer();

    if (n <= 0 || n > count) n = count;

    /* Sort a temp index array by percentage ascending */
    int *idx = malloc(count * sizeof(int));
    if (!idx) return;
    for (int i = 0; i < count; i++) idx[i] = i;

    for (int i = 0; i < count - 1; i++)
        for (int j = i + 1; j < count; j++)
            if (students[idx[j]].percentage < students[idx[i]].percentage)
            {
                int t = idx[i]; idx[i] = idx[j]; idx[j] = t;
            }

    print_line();
    printf("BOTTOM %d STUDENTS\n", n);
    print_line();
    printf("%-5s %-20s %-12s %-6s\n", "Roll", "Name", "Percentage", "Grade");
    print_line();

    for (int i = 0; i < n; i++)
    {
        Student *s = &students[idx[i]];
        printf("%-5d %-20s %-12.2f %-6c\n",
               s->roll_number, s->name, s->percentage, s->grade);
    }
    print_line();
    free(idx);
}

void distinction_students(Student *students, int count)
{
    int found = 0;
    print_line();
    printf("DISTINCTION STUDENTS (>= %.0f%%)\n", DISTINCTION_MARK);
    print_line();

    for (int i = 0; i < count; i++)
    {
        if (students[i].percentage >= DISTINCTION_MARK)
        {
            printf("Roll %-4d | %-20s | %.2f%% | Grade %c | Rank %d\n",
                   students[i].roll_number,
                   students[i].name,
                   students[i].percentage,
                   students[i].grade,
                   students[i].rank);
            found = 1;
        }
    }

    if (!found) printf("No students with distinction.\n");
    print_line();
}

void failed_students(Student *students, int count)
{
    int found = 0;
    print_line();
    printf("FAILED STUDENTS (any subject < %.0f)\n", (float)PASS_MARK);
    print_line();

    for (int i = 0; i < count; i++)
    {
        if (!students[i].overall_pass)
        {
            printf("Roll %-4d | %-20s | %.2f%%\n",
                   students[i].roll_number,
                   students[i].name,
                   students[i].percentage);

            printf("  Failed in: ");
            int any = 0;
            for (int j = 0; j < g_cfg.subject_count; j++)
                if (!students[i].subject_pass[j])
                {
                    if (any) printf(", ");
                    printf("%s (%.0f)", g_cfg.subject_names[j], students[i].marks[j]);
                    any = 1;
                }
            printf("\n");
            found = 1;
        }
    }

    if (!found) printf("No failed students. Well done!\n");
    print_line();
}

void generate_report_card(Student *students, int count)
{
    if (count == 0) { printf("No records available.\n"); return; }

    int roll;
    printf("Enter roll number: ");
    if (scanf("%d", &roll) != 1) { clear_input_buffer(); return; }
    clear_input_buffer();

    for (int i = 0; i < count; i++)
    {
        if (students[i].roll_number != roll) continue;

        Student *s = &students[i];

        printf("\n");
        print_double_line();
        printf("%-30s %30s\n", "      PERFORMANCE REPORT CARD", "");
        print_double_line();
        printf("  Name       : %-30s\n", s->name);
        printf("  Roll No.   : %-5d\n",  s->roll_number);
        printf("  Attendance : %.1f%%\n", s->attendance);
        if (s->attendance < 75.0f)
            printf("  *** WARNING: Attendance below 75%% ***\n");
        print_line();
        printf("  %-20s %-10s %-6s %-6s\n",
               "Subject", "Marks", "Max", "Status");
        print_line();

        int total_max = 0;
        for (int j = 0; j < g_cfg.subject_count; j++)
        {
            printf("  %-20s %-10.2f %-6d %s\n",
                   g_cfg.subject_names[j],
                   s->marks[j],
                   g_cfg.max_marks[j],
                   s->subject_pass[j] ? "PASS" : "FAIL ✗");
            total_max += g_cfg.max_marks[j];
        }

        print_line();
        printf("  Total      : %.2f / %d\n", s->total, total_max);
        printf("  Percentage : %.2f%%\n", s->percentage);
        printf("  Grade      : %c\n",     s->grade);
        printf("  Class Rank : %d\n",     s->rank);
        printf("  Result     : %s\n",     s->overall_pass ? "*** PASS ***" : "*** FAIL ***");
        print_double_line();
        printf("\n");
        return;
    }

    printf("No student found with roll number %d.\n", roll);
}

void class_analytics_dashboard(Student *students, int count)
{
    if (count == 0) { printf("No records available.\n"); return; }

    float total_pct = 0.0f;
    float highest   = students[0].percentage;
    float lowest    = students[0].percentage;
    int   pass_count = 0;
    int   gradeA = 0, gradeB = 0, gradeC = 0, gradeD = 0, gradeF = 0;

    for (int i = 0; i < count; i++)
    {
        total_pct += students[i].percentage;
        if (students[i].percentage > highest) highest = students[i].percentage;
        if (students[i].percentage < lowest)  lowest  = students[i].percentage;
        if (students[i].overall_pass)         pass_count++;

        switch (students[i].grade)
        {
            case 'A': gradeA++; break;
            case 'B': gradeB++; break;
            case 'C': gradeC++; break;
            case 'D': gradeD++; break;
            default:  gradeF++; break;
        }
    }

    float avg     = total_pct / count;
    float median  = stats_median(students, count);
    float stddev  = stats_stddev(students, count);
    float pass_pct = ((float)pass_count / count) * 100.0f;

    print_double_line();
    printf("%30s\n", "CLASS ANALYTICS DASHBOARD");
    print_double_line();
    printf("Total Students      : %d\n", count);
    printf("Class Average       : %.2f%%\n", avg);
    printf("Median Percentage   : %.2f%%\n", median);
    printf("Std Deviation       : %.2f%%\n", stddev);
    printf("Highest Percentage  : %.2f%%\n", highest);
    printf("Lowest Percentage   : %.2f%%\n", lowest);
    printf("Pass Count          : %d / %d  (%.1f%%)\n", pass_count, count, pass_pct);
    printf("Fail Count          : %d / %d\n", count - pass_count, count);

    print_line();
    printf("GRADE DISTRIBUTION\n");
    print_line();

    /* Visual bar chart */
    int grades[5] = { gradeA, gradeB, gradeC, gradeD, gradeF };
    char labels[5] = { 'A', 'B', 'C', 'D', 'F' };

    for (int g = 0; g < 5; g++)
    {
        printf("  Grade %c [%3d] |", labels[g], grades[g]);
        int bars = (count > 0) ? (grades[g] * 30 / count) : 0;
        for (int b = 0; b < bars; b++) printf("||");
        printf("\n");
    }

    print_line();
    printf("SUBJECT-WISE AVERAGES\n");
    print_line();

    for (int s = 0; s < g_cfg.subject_count; s++)
    {
        float sum = 0.0f;
        float subhigh = students[0].marks[s];
        float sublow  = students[0].marks[s];
        int   sub_pass = 0;

        for (int i = 0; i < count; i++)
        {
            sum += students[i].marks[s];
            if (students[i].marks[s] > subhigh) subhigh = students[i].marks[s];
            if (students[i].marks[s] < sublow)  sublow  = students[i].marks[s];
            if (students[i].subject_pass[s])     sub_pass++;
        }

        printf("  %-20s Avg: %5.2f | High: %5.2f | Low: %5.2f | Pass: %d/%d\n",
               g_cfg.subject_names[s],
               sum / count,
               subhigh, sublow,
               sub_pass, count);
    }

    print_double_line();
}