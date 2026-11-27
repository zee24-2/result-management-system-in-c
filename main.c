#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

void student_menu(Student **students, int *count, int *capacity)
{
    int choice;
    do
    {
        print_line();
        printf("%32s\n", "STUDENT RECORD MANAGEMENT");
        print_line();
        printf("| %-3s | %-45s |\n", "1",  "Add New Student");
        printf("| %-3s | %-45s |\n", "2",  "Bulk Input Students");
        printf("| %-3s | %-45s |\n", "3",  "Update Student Record");
        printf("| %-3s | %-45s |\n", "4",  "Delete Student Record");
        printf("| %-3s | %-45s |\n", "5",  "Search Student");
        printf("| %-3s | %-45s |\n", "6",  "Display All Students");
        printf("| %-3s | %-45s |\n", "7",  "Recalculate & Re-rank All");
        printf("| %-3s | %-45s |\n", "8",  "Back to Main Menu");
        print_line();
        printf("Enter choice: ");
        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice)
        {
            case 1: add_student(students, count, capacity); break;
            case 2:
            {
                if (*count > 0)
                {
                    printf("Warning: this will overwrite existing %d record(s). Continue? (y/n): ", *count);
                    char ch;
                    scanf(" %c", &ch);
                    clear_input_buffer();
                    if (ch != 'y' && ch != 'Y') break;
                    *count = 0;
                }
                int n;
                do {
                    printf("How many students to enter: ");
                    if (scanf("%d", &n) != 1) { clear_input_buffer(); n = 0; }
                } while (n <= 0);
                clear_input_buffer();

                while (*capacity < n)
                {
                    if (!ensure_capacity(students, *capacity, capacity))
                        return;
                }

                input_students(*students, n);
                *count = n;
                calculate_results(*students, *count);
                printf("Bulk input complete. Results calculated.\n");
                break;
            }
            case 3: update_student(*students, *count); break;
            case 4: delete_student(*students, count);  break;
            case 5: search_student(*students, *count); break;
            case 6: display_students(*students, *count); break;
            case 7:
                calculate_results(*students, *count);
                assign_ranks(*students, *count);
                printf("Results recalculated and ranks updated.\n");
                break;
            case 8: break;
            default: printf("Invalid option.\n");
        }
    } while (choice != 8);
}

void file_menu(Student **students, int *count, int *capacity)
{
    int choice;
    do
    {
        print_line();
        printf("%34s\n", "FILE OPERATIONS");
        print_line();
        printf("| %-3s | %-45s |\n", "1", "Save Records to CSV");
        printf("| %-3s | %-45s |\n", "2", "Load Records from CSV");
        printf("| %-3s | %-45s |\n", "3", "Export Sorted CSV");
        printf("| %-3s | %-45s |\n", "4", "Save Records to Binary File");
        printf("| %-3s | %-45s |\n", "5", "Load Records from Binary File");
        printf("| %-3s | %-45s |\n", "6", "Back to Main Menu");
        print_line();
        printf("Enter choice: ");
        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice)
        {
            case 1: save_to_csv(*students, *count);              break;
            case 2: load_from_csv(students, count, capacity);    break;
            case 3: save_sorted_csv(*students, *count);          break;
            case 4: save_binary(*students, *count);              break;
            case 5: load_binary(students, count, capacity);      break;
            case 6: break;
            default: printf("Invalid option.\n");
        }
    } while (choice != 6);
}

void insights_menu(Student *students, int count)
{
    int choice;
    do
    {
        print_line();
        printf("%34s\n", "ACADEMIC INSIGHTS");
        print_line();
        printf("| %-3s | %-45s |\n", "1", "Subject-Wise Topper");
        printf("| %-3s | %-45s |\n", "2", "Overall Topper");
        printf("| %-3s | %-45s |\n", "3", "Bottom N Students");
        printf("| %-3s | %-45s |\n", "4", "Distinction Students (>= 75%)");
        printf("| %-3s | %-45s |\n", "5", "Failed Students");
        printf("| %-3s | %-45s |\n", "6", "Back to Main Menu");
        print_line();
        printf("Enter choice: ");
        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice)
        {
            case 1: subject_wise_topper(students, count);  break;
            case 2: overall_topper(students, count);       break;
            case 3: bottom_n_students(students, count);    break;
            case 4: distinction_students(students, count); break;
            case 5: failed_students(students, count);      break;
            case 6: break;
            default: printf("Invalid option.\n");
        }
    } while (choice != 6);
}

void reports_menu(Student *students, int count)
{
    int choice;
    do
    {
        print_line();
        printf("%34s\n", "REPORTS & ANALYTICS");
        print_line();
        printf("| %-3s | %-45s |\n", "1", "Generate Individual Report Card");
        printf("| %-3s | %-45s |\n", "2", "Class Performance Dashboard");
        printf("| %-3s | %-45s |\n", "3", "Back to Main Menu");
        print_line();
        printf("Enter choice: ");
        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice)
        {
            case 1: generate_report_card(students, count);      break;
            case 2: class_analytics_dashboard(students, count); break;
            case 3: break;
            default: printf("Invalid option.\n");
        }
    } while (choice != 3);
}

void main_menu(Student **students, int *count, int *capacity)
{
    int choice;
    do
    {
        print_double_line();
        printf("%30s\n", "RESULT MANAGEMENT SYSTEM");
        printf("%28s\n", "v2.0  —  Main Menu");
        print_double_line();
        printf("| %-3s | %-45s |\n", "1", "Student Record Management");
        printf("| %-3s | %-45s |\n", "2", "File Operations");
        printf("| %-3s | %-45s |\n", "3", "Academic Insights");
        printf("| %-3s | %-45s |\n", "4", "Reports & Analytics");
        printf("| %-3s | %-45s |\n", "5", "Exit");
        print_double_line();
        printf("Students in memory: %d\n", *count);
        printf("Enter choice: ");
        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice)
        {
            case 1: student_menu(students, count, capacity); break;
            case 2: file_menu(students, count, capacity);    break;
            case 3: insights_menu(*students, *count);        break;
            case 4: reports_menu(*students, *count);         break;
            case 5:
                if (g_is_dirty && *count > 0)
                {
                    printf("You have unsaved changes. Save to CSV before exiting? (y/n): ");
                    char ch;
                    scanf(" %c", &ch);
                    clear_input_buffer();
                    if (ch == 'y' || ch == 'Y')
                        save_to_csv(*students, *count);
                }
                printf("Goodbye!\n");
                break;
            default: printf("Invalid option.\n");
        }
    } while (choice != 5);
}


int main(void)
{
    /* Step 1: Authenticate */
    if (!authenticate())
        return EXIT_FAILURE;

    /* Step 2: Configure subjects */
    setup_config();

    /* Step 3: Allocate initial dynamic array */
    int capacity = 8;
    int count    = 0;
    Student *students = malloc(capacity * sizeof(Student));
    if (!students)
    {
        printf("Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    /* Step 4: Run */
    main_menu(&students, &count, &capacity);

    free(students);
    return EXIT_SUCCESS;
}
