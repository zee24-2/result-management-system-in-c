#ifndef STUDENT_H
#define STUDENT_H

#define MAX_SUBJECTS     10
#define NAME_LENGTH      64
#define PASS_MARK        40.0f
#define DISTINCTION_MARK 75.0f
#define BINARY_FILE      "students.dat"
#define CSV_FILE         "students.csv"
#define CSV_BACKUP       "students_backup.csv"
#define CSV_SORTED       "students_sorted.csv"
#define CONFIG_FILE      "subjects.cfg"

typedef struct
{
    int   roll_number;
    char  name[NAME_LENGTH];
    float marks[MAX_SUBJECTS];
    float attendance;          /* percentage 0-100 */
    float total;
    float percentage;
    char  grade;
    int   rank;
    int   subject_pass[MAX_SUBJECTS]; /* 1=pass, 0=fail per subject */
    int   overall_pass;               /* 1=pass, 0=fail overall     */
} Student;

typedef struct
{
    int  subject_count;
    char subject_names[MAX_SUBJECTS][NAME_LENGTH];
    int  max_marks[MAX_SUBJECTS];     /* max marks per subject */
} Config;

/* ── Global config & state (defined in utilities.c) ────────────── */
extern Config g_cfg;
extern int    g_is_dirty;

/* ── Menus ─────────────────────────────────────────────────────── */
void main_menu    (Student **students, int *count, int *capacity);
void student_menu (Student **students, int *count, int *capacity);
void file_menu    (Student **students, int *count, int *capacity);
void insights_menu(Student  *students, int  count);
void reports_menu (Student  *students, int  count);

/* ── Student CRUD ──────────────────────────────────────────────── */
void add_student    (Student **students, int *count, int *capacity);
void input_students (Student  *students, int  count);
void calculate_results(Student *students, int count);
void display_students (Student *students, int count);
void update_student   (Student *students, int count);
void search_student   (Student *students, int count);
void delete_student   (Student *students, int *count);

/* ── File I/O ──────────────────────────────────────────────────── */
void save_to_csv        (Student *students, int count);
void load_from_csv      (Student **students, int *count, int *capacity);
void save_sorted_csv    (Student *students, int count);
void save_binary        (Student *students, int count);
void load_binary        (Student **students, int *count, int *capacity);

/* ── Insights ──────────────────────────────────────────────────── */
void subject_wise_topper  (Student *students, int count);
void overall_topper        (Student *students, int count);
void bottom_n_students     (Student *students, int count);
void distinction_students  (Student *students, int count);
void failed_students       (Student *students, int count);

/* ── Reports ───────────────────────────────────────────────────── */
void generate_report_card      (Student *students, int count);
void class_analytics_dashboard (Student *students, int count);

/* ── Config / Setup ────────────────────────────────────────────── */
void load_config (void);
void save_config (void);
void setup_config(void);

/* ── Comparators ───────────────────────────────────────────────── */
int roll_compare      (const void *a, const void *b);
int percentage_compare(const void *a, const void *b);
int name_compare      (const void *a, const void *b);
int rank_compare      (const void *a, const void *b);

/* ── Utilities ─────────────────────────────────────────────────── */
int  roll_exists      (Student *students, int count, int roll, int ignore_index);
int  ensure_capacity  (Student **students, int count, int *capacity);
char calculate_grade  (float percentage, int overall_pass);
void assign_ranks     (Student *students, int count);
void print_line       (void);
void print_double_line(void);
void clear_input_buffer(void);
void read_full_name   (char *name, int size);
int  authenticate     (void);
float stats_median    (Student *students, int count);
float stats_stddev    (Student *students, int count);

#endif /* STUDENT_H */
