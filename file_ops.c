#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

void save_to_csv(Student *students, int count)
{
    if (count == 0) { printf("No records to save.\n"); return; }

    /* Backup existing file */
    FILE *old = fopen(CSV_FILE, "r");
    if (old)
    {
        fclose(old);
        /* rename old → backup */
        remove(CSV_BACKUP);
        rename(CSV_FILE, CSV_BACKUP);
        printf("Previous file backed up as '%s'.\n", CSV_BACKUP);
    }

    FILE *fp = fopen(CSV_FILE, "w");
    if (!fp) { printf("Error opening file for writing.\n"); return; }

    /* Header */
    fprintf(fp, "Roll,Name");
    for (int i = 0; i < g_cfg.subject_count; i++)
        fprintf(fp, ",%s", g_cfg.subject_names[i]);
    fprintf(fp, ",Total,Percentage,Grade,Rank,Attendance,Status\n");

    /* Rows */
    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%d,\"%s\"", students[i].roll_number, students[i].name);
        for (int j = 0; j < g_cfg.subject_count; j++)
            fprintf(fp, ",%.2f", students[i].marks[j]);
        fprintf(fp, ",%.2f,%.2f,%c,%d,%.1f,%s\n",
                students[i].total,
                students[i].percentage,
                students[i].grade,
                students[i].rank,
                students[i].attendance,
                students[i].overall_pass ? "PASS" : "FAIL");
    }

    fclose(fp);
    g_is_dirty = 0;
    printf("Records saved to '%s' successfully.\n", CSV_FILE);
}

/* ═══════════════════════════════════════════════════════════════════
   LOAD FROM CSV
   ═══════════════════════════════════════════════════════════════════ */

void load_from_csv(Student **students, int *count, int *capacity)
{
    FILE *fp = fopen(CSV_FILE, "r");
    if (!fp) { printf("CSV file '%s' not found.\n", CSV_FILE); return; }

    char line[1024];
    /* Skip header */
    if (fgets(line, sizeof(line), fp) == NULL) { fclose(fp); return; }

    *count = 0;
    int total_max = 0;
    for (int j = 0; j < g_cfg.subject_count; j++)
        total_max += g_cfg.max_marks[j];

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        if (!ensure_capacity(students, *count, capacity))
            break;

        Student *s = &(*students)[*count];
        memset(s, 0, sizeof(Student));

        /* Parse: Roll,"Name",m0,m1,...,Total,Percentage,Grade,Rank,Attendance,Status */
        char *tok = strtok(line, ",");
        if (!tok) continue;
        s->roll_number = atoi(tok);

        /* Name may be quoted */
        tok = strtok(NULL, ",");
        if (!tok) continue;
        char *name = tok;
        if (name[0] == '"')
        {
            name++;
            /* find closing quote — may need next token */
            char *end = strchr(name, '"');
            if (!end)
            {
                char *next = strtok(NULL, "\"");
                if (next)
                {
                    strncpy(s->name, name, NAME_LENGTH - 1);
                    s->name[NAME_LENGTH - 1] = '\0';
                    size_t cur_len = strlen(s->name);
                    if (cur_len + 1 < NAME_LENGTH)
                    {
                        strncat(s->name, ",", NAME_LENGTH - 1 - cur_len);
                        cur_len = strlen(s->name);
                        strncat(s->name, next, NAME_LENGTH - 1 - cur_len);
                    }
                }
            }
            else
            {
                *end = '\0';
                strncpy(s->name, name, NAME_LENGTH - 1);
            }
        }
        else
        {
            strncpy(s->name, name, NAME_LENGTH - 1);
        }

        /* Marks */
        float sum = 0.0f;
        s->overall_pass = 1;
        for (int j = 0; j < g_cfg.subject_count; j++)
        {
            tok = strtok(NULL, ",");
            if (!tok) break;
            s->marks[j] = atof(tok);
            s->subject_pass[j] = (s->marks[j] >= PASS_MARK) ? 1 : 0;
            if (!s->subject_pass[j]) s->overall_pass = 0;
            sum += s->marks[j];
        }

        /* Total */
        tok = strtok(NULL, ",");
        if (tok) s->total = atof(tok);

        /* Percentage */
        tok = strtok(NULL, ",");
        if (tok) s->percentage = atof(tok);

        /* Grade */
        tok = strtok(NULL, ",");
        if (tok) s->grade = tok[0];

        /* Rank */
        tok = strtok(NULL, ",");
        if (tok) s->rank = atoi(tok);

        /* Attendance */
        tok = strtok(NULL, ",");
        if (tok) s->attendance = atof(tok);

        /* Status (skip — derived) */

        (*count)++;
    }

    fclose(fp);
    g_is_dirty = 0;
    printf("Loaded %d records from '%s'.\n", *count, CSV_FILE);
}

/* ═══════════════════════════════════════════════════════════════════
   SAVE SORTED CSV
   ═══════════════════════════════════════════════════════════════════ */

void save_sorted_csv(Student *students, int count)
{
    if (count == 0) { printf("No records to export.\n"); return; }

    printf("\nSort by:\n");
    printf("1. Roll Number (Ascending)\n");
    printf("2. Percentage (Highest First)\n");
    printf("3. Name (Alphabetical)\n");
    printf("4. Rank\n");
    printf("Enter choice: ");

    int option;
    if (scanf("%d", &option) != 1) { clear_input_buffer(); return; }
    clear_input_buffer();

    Student *temp = malloc(count * sizeof(Student));
    if (!temp) { printf("Memory allocation failed.\n"); return; }
    memcpy(temp, students, count * sizeof(Student));

    switch (option)
    {
        case 1: qsort(temp, count, sizeof(Student), roll_compare);       break;
        case 2: qsort(temp, count, sizeof(Student), percentage_compare); break;
        case 3: qsort(temp, count, sizeof(Student), name_compare);       break;
        case 4: qsort(temp, count, sizeof(Student), rank_compare);       break;
        default: printf("Invalid option.\n"); free(temp); return;
    }

    FILE *fp = fopen(CSV_SORTED, "w");
    if (!fp) { printf("Error opening file.\n"); free(temp); return; }

    fprintf(fp, "Roll,Name");
    for (int i = 0; i < g_cfg.subject_count; i++)
        fprintf(fp, ",%s", g_cfg.subject_names[i]);
    fprintf(fp, ",Total,Percentage,Grade,Rank,Attendance,Status\n");

    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%d,\"%s\"", temp[i].roll_number, temp[i].name);
        for (int j = 0; j < g_cfg.subject_count; j++)
            fprintf(fp, ",%.2f", temp[i].marks[j]);
        fprintf(fp, ",%.2f,%.2f,%c,%d,%.1f,%s\n",
                temp[i].total,
                temp[i].percentage,
                temp[i].grade,
                temp[i].rank,
                temp[i].attendance,
                temp[i].overall_pass ? "PASS" : "FAIL");
    }

    fclose(fp);
    free(temp);
    printf("Sorted CSV exported to '%s'.\n", CSV_SORTED);
}

/* ═══════════════════════════════════════════════════════════════════
   BINARY SAVE
   ═══════════════════════════════════════════════════════════════════ */

void save_binary(Student *students, int count)
{
    if (count == 0) { printf("No records to save.\n"); return; }

    FILE *fp = fopen(BINARY_FILE, "wb");
    if (!fp) { printf("Error opening binary file.\n"); return; }

    /* Write subject config so load knows structure */
    if (fwrite(&g_cfg, sizeof(Config), 1, fp) != 1 ||
        fwrite(&count, sizeof(int), 1, fp) != 1 ||
        fwrite(students, sizeof(Student), count, fp) != (size_t)count)
    {
        printf("Error writing to binary file.\n");
        fclose(fp);
        return;
    }

    fclose(fp);
    g_is_dirty = 0;
    printf("Records saved to binary file '%s'.\n", BINARY_FILE);
}

/* ═══════════════════════════════════════════════════════════════════
   BINARY LOAD
   ═══════════════════════════════════════════════════════════════════ */

void load_binary(Student **students, int *count, int *capacity)
{
    FILE *fp = fopen(BINARY_FILE, "rb");
    if (!fp) { printf("Binary file '%s' not found.\n", BINARY_FILE); return; }

    Config file_cfg;
    if (fread(&file_cfg, sizeof(Config), 1, fp) != 1)
    {
        printf("Error reading config from binary file.\n");
        fclose(fp);
        return;
    }

    /* Validate config matches current */
    if (file_cfg.subject_count != g_cfg.subject_count)
    {
        printf("Warning: binary file has %d subjects, current config has %d. Load aborted.\n",
               file_cfg.subject_count, g_cfg.subject_count);
        fclose(fp);
        return;
    }

    int n;
    if (fread(&n, sizeof(int), 1, fp) != 1 || n < 0)
    {
        printf("Error reading record count from binary file.\n");
        fclose(fp);
        return;
    }

    /* Expand capacity if needed */
    while (*capacity < n)
        if (!ensure_capacity(students, *capacity, capacity))
        {
            fclose(fp);
            return;
        }

    if (fread(*students, sizeof(Student), n, fp) != (size_t)n)
    {
        printf("Error reading student records from binary file.\n");
        fclose(fp);
        return;
    }
    *count = n;
    g_is_dirty = 0;

    fclose(fp);
    printf("Loaded %d records from binary file '%s'.\n", n, BINARY_FILE);
}
