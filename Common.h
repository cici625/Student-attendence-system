#ifndef COMMON_H
#define COMMON_H

/* --- DATABASE CAPACITY LIMITS --- */
#define MAX_LECTURERS 100
#define MAX_SUBJECTS 100
#define MAX_TEACHINGS 500
#define MAX_STUDENTS 500
#define MAX_ENROLLMENTS 1000
#define MAX_ATTENDANCE 2000
#define MAX_WARNINGS 100

/* --- STRING BUFFER LENGTH LIMITS --- */
#define MAX_ID_LEN 15
#define MAX_NAME_LEN 20
#define MAX_DATE_LEN 15
#define MAX_MSG_LEN 128
#define MAX_LINE_LEN 1024

/* --- DATA STRUCTURES --- */
typedef struct {
    char id[MAX_ID_LEN];
    char name[MAX_NAME_LEN];
} Lecturer;

typedef struct {
    char code[MAX_ID_LEN];
    char name[MAX_NAME_LEN];
} Subject;

typedef struct {
    char id[MAX_ID_LEN];
    char name[MAX_NAME_LEN];
} Student;

typedef struct {
    char subject_code[MAX_ID_LEN];
    char lecturer_id[MAX_ID_LEN];
} Teaching;

typedef struct {
    char subject_code[MAX_ID_LEN];
    char student_id[MAX_ID_LEN];
} Enrollment;

typedef struct {
    char date[MAX_DATE_LEN];
    char subject_code[MAX_ID_LEN];
    char student_id[MAX_ID_LEN];
    char status;
} Attendance;

typedef struct {
    char student_id[MAX_ID_LEN];
    char subject_code[MAX_ID_LEN];
    float percentage;
    char date_issued[MAX_DATE_LEN];
    char message[MAX_MSG_LEN];
} Warning;

/* --- GLOBAL ARRAYS --- */
static Lecturer g_lecturers[MAX_LECTURERS];
static int g_lecturer_count = 0;

static Subject g_subjects[MAX_SUBJECTS];
static int g_subject_count = 0;

static Student g_students[MAX_STUDENTS];
static int g_student_count = 0;

static Teaching g_teachings[MAX_TEACHINGS];
static int g_teaching_count = 0;

static Enrollment g_enrollments[MAX_ENROLLMENTS];
static int g_enrollment_count = 0;

static Attendance g_attendance_records[MAX_ATTENDANCE];
static int g_attendance_count = 0;

static Warning g_warnings[MAX_WARNINGS];
static int g_warning_count = 0;

/* --- UI FUNCTIONS --- */
// Print a formatted header with the given title
static inline void print_header(const char title[]) {
    printf("\033[H\033[2J");
    printf("\n====================================================================================================\n");
    printf("|  %-94s  |\n", title);
    printf("====================================================================================================\n");
}

// Print a menu option with a number and description
static inline void print_option(int num, const char optionText[]) {
    printf("|  [%d] %-90s  |\n", num, optionText);
}

// Print a dotted line for visual separation
static inline void print_dotted_line(){
    printf("----------------------------------------------------------------------------------------------------\n");
}

// Print a footer line for visual separation
static inline void print_footer(void) {
    printf("====================================================================================================\n");
}

// Print an error message with a formatted border
static inline void print_error(const char errorMessage[]) {
    printf("\n====================================================================================================\n"
           "ERROR: %-93s\n"
           "====================================================================================================\n", errorMessage);
}

// Print a success message with a formatted border
static inline void print_success(const char successMessage[]) {
    printf("\n====================================================================================================\n"
           "SUCCESS: %-91s\n"
           "====================================================================================================\n", successMessage);
}

// Print a prompt for the user to press Enter to continue
static inline void print_press_to_continue(void) {
    printf("\n%100s", "[ Press Enter to Continue ]");
    getchar();
}

/* --- SAFE USER INPUT AND COPY --- */
// Safe integer input with error handling
static inline int get_int_input(void) {
    int integer;
    if (scanf("%d", &integer) != 1) {
        integer = -1;
    }
    while (getchar() != '\n');
    return integer;
}

// Safe string input with length limit and validation
static inline void get_str_safe_input(const char *prompt, char *output, int max_len) {
    while (1) {
        printf("%s", prompt);
        fgets(output, max_len, stdin);
        output[strcspn(output, "\r\n")] = '\0';

        if (output[0] != '\0') {
            break;
        }
        print_error("Input cannot be empty. Please try again.");
    }
}

// Safe string copy with length limit
static inline void safe_copy(char *dest, const char *src, size_t max_len) {
    if (src) {
        strncpy(dest, src, max_len - 1);
        dest[max_len - 1] = '\0';
    }
}

/* --- GET NAME BY ID --- */
// Get lecturer name by lecturer ID
static inline void get_lecturer_name_by_id(const char *lecturer_id, char *output_name) {
    for (int i = 0; i < g_lecturer_count; i++) {
        if (strcmp(g_lecturers[i].id, lecturer_id) == 0) {
            safe_copy(output_name, g_lecturers[i].name, MAX_NAME_LEN);
            return;
        }
    }
    safe_copy(output_name, "Unknown Lecturer", MAX_NAME_LEN);
}

// Get student name by student ID
static inline void get_student_name_by_id(const char *student_id, char *output_name) {
    for (int i = 0; i < g_student_count; i++) {
        if (strcmp(g_students[i].id, student_id) == 0) {
            safe_copy(output_name, g_students[i].name, MAX_NAME_LEN);
            return;
        }
    }
    safe_copy(output_name, "Unknown Student", MAX_NAME_LEN);
}

// Get subject name by subject code
static inline void get_subject_name_by_id(const char *subject_code, char *output_name) {
    for (int i = 0; i < g_subject_count; i++) {
        if (strcmp(g_subjects[i].code, subject_code) == 0) {
            safe_copy(output_name, g_subjects[i].name, MAX_NAME_LEN);
            return;
        }
    }
    safe_copy(output_name, "Unknown Subject", MAX_NAME_LEN);
}

/* --- EXISTENTIAL VERIFICATION --- */
//check if a lecturer already exists
static inline int lecturer_exist(const char *lecturer_id) {
    for (int i = 0; i < g_lecturer_count; i++) {
        if (strcmp(g_lecturers[i].id, lecturer_id) == 0) {
            return 1;
        }
    }
    return 0;
}

//check if a student already exists
static inline int student_exist(const char *student_id) {
    for (int i = 0; i < g_student_count; i++) {
        if (strcmp(g_students[i].id, student_id) == 0) {
            return 1;
        }
    }
    return 0;
}

//check if a subject already exists
static inline int subject_exist(const char *subject_code) {
    for (int i = 0; i < g_subject_count; i++) {
        if (strcmp(g_subjects[i].code, subject_code) == 0) {
            return 1;
        }
    }
    return 0;
}

// Check if a relation exists between two fields based on type
// Type 1: Teaching relation (subject_code, lecturer_id)
// Type 2: Enrollment relation (subject_code, student_id)
// Type 3: Warning relation (student_id, subject_code)
static inline int relation_exist(const char *field1, const char *field2, int type) {
    if (type == 1) {
        for (int i = 0; i < g_teaching_count; i++) {
            if (strcmp(g_teachings[i].subject_code, field1) == 0 &&
                strcmp(g_teachings[i].lecturer_id, field2) == 0) {
                return 1;
            }
        }
    } else if (type == 2) {
        for (int i = 0; i < g_enrollment_count; i++) {
            if (strcmp(g_enrollments[i].subject_code, field1) == 0 &&
                strcmp(g_enrollments[i].student_id, field2) == 0) {
                return 1;
            }
        }
    } else if (type == 3) {
        for (int i = 0; i < g_warning_count; i++) {
            if (strcmp(g_warnings[i].student_id, field1) == 0 &&
                strcmp(g_warnings[i].subject_code, field2) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* --- ATTENDANCE CALCULATION AND FORMATTED REPORT --- */
//calculate attendance percentage of specific student by subject
static inline float calculate_student_attendance_by_subject(char *student_id, char *subject_id) {
    int total_sessions = 0;
    int present_sessions = 0;

    for (int i = 0; i < g_attendance_count; i++) {
        if (strcmp(g_attendance_records[i].student_id, student_id) == 0 &&
            strcmp(g_attendance_records[i].subject_code, subject_id) == 0) {
            total_sessions++;
            if (g_attendance_records[i].status == 'P' || g_attendance_records[i].status == 'p') {
                present_sessions++;
            }
        }
    }

    if (total_sessions == 0) return 100.0f;
    return ((float)present_sessions / total_sessions) * 100.0f;
}

// calculate attendance percentage and print formatted report
static void calculate_and_print_att_summary(const char *label, const char *id, const char *name, int total, int present, int absent) {
    if (total == 0) {
        printf("No attendance records found.\n");
    } else {
        print_dotted_line();
        printf("SUMMARY REPORT FOR %s: %s - %s\n", label, id, name);
        printf("Total Records    : %d\n", total);
        printf("Absent Sessions  : %d\n", absent);
        printf("Present Sessions : %d\n", present);
        printf("Overall Attendance Rate: %.2f%%\n", ((float)present / total) * 100.0f);
        print_dotted_line();
    }
}


/* --- SORTING FUNCTION --- */
// Sort attendance records based on type
// Type = 1: Sort by subject code
// Type = 2: Sort by student ID
static inline void sort_attendance(Attendance arr[], int max_records, int type) {
    for (int i = 0; i < max_records - 1; i++) {
        for (int j = i + 1; j < max_records; j++) {
            int should_swap = 0;

            if (type == 1) {
                if (strcmp(arr[i].subject_code, arr[j].subject_code) > 0) {
                    should_swap = 1;
                }
            } else if (type == 2) {
                if (strcmp(arr[i].student_id, arr[j].student_id) > 0) {
                    should_swap = 1;
                }
            }

            if (should_swap) {
                Attendance temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

//sort enrollment records by student ID
static inline void sort_enrollment(Enrollment arr[], int max_records) {
    for (int i = 0; i < max_records - 1; i++) {
        for (int j = i + 1; j < max_records; j++) {
            if (strcmp(arr[i].student_id, arr[j].student_id) > 0) {
                Enrollment temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}
#endif

//KONG LE XIN (AIT2602009)
