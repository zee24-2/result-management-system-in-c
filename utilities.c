#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include "student.h"

Config g_cfg;
int    g_is_dirty = 0;

static const char *ADMIN_PASSWORD = "admin123";

/* ═══════════════════════════════════════════════════════════════════
   DISPLAY HELPERS
   ═══════════════════════════════════════════════════════════════════ */

void print_line(void)
{
    printf("============================================================\n");
}

void print_double_line(void)
{
    printf("############################################################\n");
}

/* ═══════════════════════════════════════════════════════════════════
   INPUT HELPERS
   ═══════════════════════════════════════════════════════════════════ */

void clear_input_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void read_full_name(char *name, int size)
{
    if (fgets(name, size, stdin) == NULL)
    {
        name[0] = '\0';
        return;
    }
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n')
        name[len - 1] = '\0';
}

/* ═══════════════════════════════════════════════════════════════════
   AUTHENTICATION
   ═══════════════════════════════════════════════════════════════════ */

int authenticate(void)
{
    char input[64];
    int attempts = 3;

    print_double_line();
    printf("%30s\n", "RESULT MANAGEMENT SYSTEM");
    printf("%30s\n", "Admin Login Required");
    print_double_line();

    while (attempts > 0)
    {
        printf("Password (%d attempt%s left): ", attempts, attempts == 1 ? "" : "s");

        /* hide input by reading without echo — simple fgets approach */
        if (fgets(input, sizeof(input), stdin) == NULL)
            return 0;

        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n')
            input[len - 1] = '\0';

        if (strcmp(input, ADMIN_PASSWORD) == 0)
        {
            printf("Login successful.\n\n");
            return 1;
        }

        printf("Incorrect password.\n");
        attempts--;
    }

    printf("Access denied. Exiting.\n");
    return 0;
}

/* ═══════════════════════════════════════════════════════════════════
   CONFIG
   ═══════════════════════════════════════════════════════════════════ */

void save_config(void)
{
    FILE *fp = fopen(CONFIG_FILE, "w");
    if (!fp) return;

    fprintf(fp, "%d\n", g_cfg.subject_count);
    for (int i = 0; i < g_cfg.subject_count; i++)
        fprintf(fp, "%s,%d\n", g_cfg.subject_names[i], g_cfg.max_marks[i]);

    fclose(fp);
}

void load_config(void)
{
    FILE *fp = fopen(CONFIG_FILE, "r");
    if (!fp) return;

    fscanf(fp, "%d\n", &g_cfg.subject_count);
    for (int i = 0; i < g_cfg.subject_count; i++)
    {
        char line[NAME_LENGTH + 8];
        if (fgets(line, sizeof(line), fp) == NULL) break;
        char *comma = strchr(line, ',');
        if (comma)
        {
            *comma = '\0';
            strncpy(g_cfg.subject_names[i], line, NAME_LENGTH - 1);
            g_cfg.max_marks[i] = atoi(comma + 1);
        }
    }
    fclose(fp);
}

void setup_config(void)
{
    /* Try loading saved config first */
    load_config();

    if (g_cfg.subject_count > 0)
    {
        printf("Loaded subject configuration:\n");
        for (int i = 0; i < g_cfg.subject_count; i++)
            printf("  %d. %s (Max: %d)\n", i+1,
                   g_cfg.subject_names[i], g_cfg.max_marks[i]);

        printf("Use existing config? (y/n): ");
        char ch;
        scanf(" %c", &ch);
        clear_input_buffer();
        if (tolower(ch) == 'y') return;
    }

    /* Manual setup */
    do {
        printf("Enter number of subjects (1-%d): ", MAX_SUBJECTS);
        if (scanf("%d", &g_cfg.subject_count) != 1)
        {
            clear_input_buffer();
            g_cfg.subject_count = 0;
        }
        else
            clear_input_buffer();
    } while (g_cfg.subject_count < 1 || g_cfg.subject_count > MAX_SUBJECTS);

    for (int i = 0; i < g_cfg.subject_count; i++)
    {
        printf("Subject %d name: ", i + 1);
        read_full_name(g_cfg.subject_names[i], NAME_LENGTH);

        do {
            printf("Max marks for %s: ", g_cfg.subject_names[i]);
            if (scanf("%d", &g_cfg.max_marks[i]) != 1)
            {
                clear_input_buffer();
                g_cfg.max_marks[i] = 0;
            }
        } while (g_cfg.max_marks[i] < 1);

        clear_input_buffer();
    }

    save_config();
    printf("Subject configuration saved.\n\n");
}

/* ═══════════════════════════════════════════════════════════════════
   GRADE & RANKING
   ═══════════════════════════════════════════════════════════════════ */

char calculate_grade(float percentage, int overall_pass)
{
    if (!overall_pass) return 'F';
    if (percentage >= DISTINCTION_MARK) return 'A';
    if (percentage >= 60.0f) return 'B';
    if (percentage >= 50.0f) return 'C';
    if (percentage >= 40.0f) return 'D';
    return 'F';
}

void assign_ranks(Student *students, int count)
{
    /* Sort a temp index array by percentage descending */
    int *idx = malloc(count * sizeof(int));
    if (!idx) return;

    for (int i = 0; i < count; i++) idx[i] = i;

    /* Bubble sort index by percentage (small n, fine) */
    for (int i = 0; i < count - 1; i++)
        for (int j = i + 1; j < count; j++)
            if (students[idx[j]].percentage > students[idx[i]].percentage)
            {
                int tmp = idx[i]; idx[i] = idx[j]; idx[j] = tmp;
            }

    int rank = 1;
    for (int i = 0; i < count; i++)
    {
        /* Handle ties */
        if (i > 0 && students[idx[i]].percentage == students[idx[i-1]].percentage)
            students[idx[i]].rank = students[idx[i-1]].rank;
        else
            students[idx[i]].rank = rank;
        rank++;
    }

    free(idx);
}

/* ═══════════════════════════════════════════════════════════════════
   STATISTICS
   ═══════════════════════════════════════════════════════════════════ */

float stats_median(Student *students, int count)
{
    if (count == 0) return 0.0f;

    float *arr = malloc(count * sizeof(float));
    if (!arr) return 0.0f;

    for (int i = 0; i < count; i++) arr[i] = students[i].percentage;

    /* Bubble sort */
    for (int i = 0; i < count - 1; i++)
        for (int j = i + 1; j < count; j++)
            if (arr[j] < arr[i]) { float t = arr[i]; arr[i] = arr[j]; arr[j] = t; }

    float median = (count % 2 == 0)
        ? (arr[count/2 - 1] + arr[count/2]) / 2.0f
        : arr[count/2];

    free(arr);
    return median;
}

float stats_stddev(Student *students, int count)
{
    if (count == 0) return 0.0f;

    float sum = 0.0f;
    for (int i = 0; i < count; i++) sum += students[i].percentage;
    float mean = sum / count;

    float sq_diff = 0.0f;
    for (int i = 0; i < count; i++)
    {
        float d = students[i].percentage - mean;
        sq_diff += d * d;
    }

    return sqrtf(sq_diff / count);
}

/* ═══════════════════════════════════════════════════════════════════
   MEMORY MANAGEMENT
   ═══════════════════════════════════════════════════════════════════ */

int ensure_capacity(Student **students, int count, int *capacity)
{
    if (count < *capacity) return 1;

    int new_cap = (*capacity == 0) ? 4 : (*capacity) * 2;
    Student *tmp = realloc(*students, new_cap * sizeof(Student));
    if (!tmp)
    {
        printf("Memory reallocation failed.\n");
        return 0;
    }
    *students = tmp;
    *capacity = new_cap;
    return 1;
}

/* ═══════════════════════════════════════════════════════════════════
   COMPARATORS
   ═══════════════════════════════════════════════════════════════════ */

int roll_compare(const void *a, const void *b)
{
    int ra = ((const Student*)a)->roll_number;
    int rb = ((const Student*)b)->roll_number;
    return (ra > rb) - (ra < rb);
}

int percentage_compare(const void *a, const void *b)
{
    float diff = ((Student*)b)->percentage - ((Student*)a)->percentage;
    return (diff > 0) ? 1 : (diff < 0) ? -1 : 0;
}

int name_compare(const void *a, const void *b)
{
    return strcmp(((Student*)a)->name, ((Student*)b)->name);
}

int rank_compare(const void *a, const void *b)
{
    return ((Student*)a)->rank - ((Student*)b)->rank;
}

/* ═══════════════════════════════════════════════════════════════════
   DUPLICATE CHECK
   ═══════════════════════════════════════════════════════════════════ */

int roll_exists(Student *students, int count, int roll, int ignore_index)
{
    for (int i = 0; i < count; i++)
    {
        if (i == ignore_index) continue;
        if (students[i].roll_number == roll) return 1;
    }
    return 0;
}