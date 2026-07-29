#ifndef MODULE_A_H
#define MODULE_A_H

/*  file data loading part */

// Load all data from files into global arrays
static inline FILE* open_file_for_reading(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp) {
        char header_buffer[MAX_LINE_LEN];
        if (fgets(header_buffer, sizeof(header_buffer), fp)) { }
    }
    return fp;
}

static inline int prepare_line(char *line) {
    line[strcspn(line, "\r\n")] = '\0';
    return line[0] != '\0';
}

static inline FILE* open_file_for_writing(const char *filename, const char *header) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        print_error("Cannot write file");
        print_press_to_continue();
        return NULL;
    }
    fprintf(fp, "%s\n", header);
    return fp;
}

static inline void load_all_files_to_memory() {
    FILE *fp;
    char line[MAX_LINE_LEN];

    // Load lecturers
    if ((fp = open_file_for_reading("lecturers.txt"))) {
        while (fgets(line, sizeof(line), fp) && g_lecturer_count < MAX_LECTURERS) {
            if (!prepare_line(line)) continue;
            safe_copy(g_lecturers[g_lecturer_count].id, strtok(line, ","), MAX_ID_LEN);
            safe_copy(g_lecturers[g_lecturer_count].name, strtok(NULL, ","), MAX_NAME_LEN);
            g_lecturer_count++;
        }
        fclose(fp);
    }

    // Load subjects
    if ((fp = open_file_for_reading("subjects.txt"))) {
        while (fgets(line, sizeof(line), fp) && g_subject_count < MAX_SUBJECTS) {
            if (!prepare_line(line)) continue;
            safe_copy(g_subjects[g_subject_count].code, strtok(line, ","), MAX_ID_LEN);
            safe_copy(g_subjects[g_subject_count].name, strtok(NULL, ","), MAX_NAME_LEN);
            g_subject_count++;
        }
        fclose(fp);
    }

    // Load teaching assignments
    if ((fp = open_file_for_reading("teaching.txt"))) {
        while (fgets(line, sizeof(line), fp) && g_teaching_count < MAX_TEACHINGS) {
            if (!prepare_line(line)) continue;
            safe_copy(g_teachings[g_teaching_count].subject_code, strtok(line, ","), MAX_ID_LEN);
            safe_copy(g_teachings[g_teaching_count].lecturer_id, strtok(NULL, ","), MAX_ID_LEN);
            g_teaching_count++;
        }
        fclose(fp);
    }

    // Load students
    if ((fp = open_file_for_reading("students.txt"))) {
        while (fgets(line, sizeof(line), fp) && g_student_count < MAX_STUDENTS) {
            if (!prepare_line(line)) continue;
            safe_copy(g_students[g_student_count].id, strtok(line, ","), MAX_ID_LEN);
            safe_copy(g_students[g_student_count].name, strtok(NULL, ","), MAX_NAME_LEN);
            g_student_count++;
        }
        fclose(fp);
    }

    // Load enrollments
    if ((fp = open_file_for_reading("enrollments.txt"))) {
        while (fgets(line, sizeof(line), fp) && g_enrollment_count < MAX_ENROLLMENTS) {
            if (!prepare_line(line)) continue;
            safe_copy(g_enrollments[g_enrollment_count].subject_code, strtok(line, ","), MAX_ID_LEN);
            safe_copy(g_enrollments[g_enrollment_count].student_id, strtok(NULL, ","), MAX_ID_LEN);
            g_enrollment_count++;
        }
        fclose(fp);
    }

    // Load attendance records
    if ((fp = open_file_for_reading("attendance.txt"))) {
        while (fgets(line, sizeof(line), fp) && g_attendance_count < MAX_ATTENDANCE) {
            if (!prepare_line(line)) continue;
            safe_copy(g_attendance_records[g_attendance_count].date, strtok(line, ","), MAX_DATE_LEN);
            safe_copy(g_attendance_records[g_attendance_count].subject_code, strtok(NULL, ","), MAX_ID_LEN);
            safe_copy(g_attendance_records[g_attendance_count].student_id, strtok(NULL, ","), MAX_ID_LEN);
            char *status = strtok(NULL, ",");
            if (status) {
                g_attendance_records[g_attendance_count].status = status[0];
            }
            g_attendance_count++;
        }
        fclose(fp);
    }

    // Load warning logs
    if ((fp = open_file_for_reading("warnings.txt"))) {
        while (fgets(line, sizeof(line), fp) && g_warning_count < MAX_WARNINGS) {
            if (!prepare_line(line)) continue;
            safe_copy(g_warnings[g_warning_count].student_id, strtok(line, ","), MAX_ID_LEN);
            safe_copy(g_warnings[g_warning_count].subject_code, strtok(NULL, ","), MAX_ID_LEN);
            char *pct = strtok(NULL, ",");
            if (pct) {
                g_warnings[g_warning_count].percentage = (float)atof(pct);
            }
            safe_copy(g_warnings[g_warning_count].date_issued, strtok(NULL, ","), MAX_DATE_LEN);
            safe_copy(g_warnings[g_warning_count].message, strtok(NULL, ","), MAX_MSG_LEN);
            g_warning_count++;
        }
        fclose(fp);
    }
}

/* file data warning part */

// Rewrite lecturer list back to text file
static inline void update_lecturers_file() {
    FILE *fp = open_file_for_writing("lecturers.txt", "lecturer_id,lecturer_name");
    if (!fp) return;
    for (int i = 0; i < g_lecturer_count; i++) {
        fprintf(fp, "%s,%s\n", g_lecturers[i].id, g_lecturers[i].name);
    }
    fclose(fp);
}

// Rewrite subject list back to text file
static inline void update_subjects_file() {
    FILE *fp = open_file_for_writing("subjects.txt", "subject_id,subject_name");
    if (!fp) return;
    for (int i = 0; i < g_subject_count; i++) {
        fprintf(fp, "%s,%s\n", g_subjects[i].code, g_subjects[i].name);
    }
    fclose(fp);
}

// Rewrite teaching relations back to text file
static inline void update_teaching_file() {
    FILE *fp = open_file_for_writing("teaching.txt", "subject_code,lecturer_id");
    if (!fp) return;
    for (int i = 0; i < g_teaching_count; i++) {
        fprintf(fp, "%s,%s\n", g_teachings[i].subject_code, g_teachings[i].lecturer_id);
    }
    fclose(fp);
}

// Rewrite student list back to text file
static inline void update_students_file() {
    FILE *fp = open_file_for_writing("students.txt", "student_id,student_name");
    if (!fp) return;
    for (int i = 0; i < g_student_count; i++) {
        fprintf(fp, "%s,%s\n", g_students[i].id, g_students[i].name);
    }
    fclose(fp);
}

// Rewrite enrollment relations back to text file
static inline void update_enrollments_file() {
    FILE *fp = open_file_for_writing("enrollments.txt", "subject_id,student_id");
    if (!fp) return;
    for (int i = 0; i < g_enrollment_count; i++) {
        fprintf(fp, "%s,%s\n", g_enrollments[i].subject_code, g_enrollments[i].student_id);
    }
    fclose(fp);
}

// Rewrite attendance logs back to text file
static inline void update_attendance_file() {
    FILE *fp = open_file_for_writing("attendance.txt", "date,subject_id,student_id,attendance_status");
    if (!fp) return;
    for (int i = 0; i < g_attendance_count; i++) {
        fprintf(fp, "%s,%s,%s,%c\n",g_attendance_records[i].date,g_attendance_records[i].subject_code,g_attendance_records[i].student_id,g_attendance_records[i].status);
    }
    fclose(fp);
}

// Rewrite warning records back to text file
static inline void update_warnings_file() {
    FILE *fp = open_file_for_writing("warnings.txt", "student_id,subject_id,attendance_rate,warning_date,warning_message");
    if (!fp) return;
    for (int i = 0; i < g_warning_count; i++) {
        fprintf(fp, "%s,%s,%.1f,%s,%s\n",g_warnings[i].student_id,g_warnings[i].subject_code,g_warnings[i].percentage,g_warnings[i].date_issued,g_warnings[i].message);
    }
    fclose(fp);
}

/*  ENTITY REGISTRATION  */
//Handles the common registration logic for Students, Lecturers, and Subjects.
//type: 1 = Lecturer, 2 = Subject, 3 = Student
static void execute_registration(int type) {
    char entity_type[10], id_label[5], in_id[MAX_ID_LEN], in_name[MAX_NAME_LEN];
    int is_full = 0, is_exists = 0;

    if (type == 1) {
        strcpy(entity_type, "Lecturer");
        strcpy(id_label, "ID");
        if (g_lecturer_count >= MAX_LECTURERS) is_full = 1;
    } else if (type == 2) {
        strcpy(entity_type, "Subject");
        strcpy(id_label, "Code");
        if (g_subject_count >= MAX_SUBJECTS) is_full = 1;
    } else {
        strcpy(entity_type, "Student");
        strcpy(id_label, "ID");
        if (g_student_count >= MAX_STUDENTS) is_full = 1;
    }

    if (is_full) {
        char err_msg[MAX_MSG_LEN];
        sprintf(err_msg, "%s database is full.", entity_type);
        print_error(err_msg);
        print_press_to_continue();
        return;
    }

    char header[MAX_MSG_LEN], prompt[MAX_MSG_LEN];
    sprintf(header, "Register New %s", entity_type);
    sprintf(prompt, "Enter %s %s: ", entity_type, id_label);
    print_header(header);
    get_str_safe_input(prompt, in_id, sizeof(in_id));

    if (type == 1) is_exists = lecturer_exist(in_id);
    else if (type == 2) is_exists = subject_exist(in_id);
    else is_exists = student_exist(in_id);

    if (is_exists) {
        char err_msg[MAX_MSG_LEN];
        sprintf(err_msg, "%s %s already exists.", entity_type, id_label);
        print_error(err_msg);
        print_press_to_continue();
        return;
    }

    sprintf(prompt, "Enter %s Name: ", entity_type);
    get_str_safe_input(prompt, in_name, sizeof(in_name));

    if (type == 1) {
        safe_copy(g_lecturers[g_lecturer_count].id, in_id, MAX_ID_LEN);
        safe_copy(g_lecturers[g_lecturer_count].name, in_name, MAX_NAME_LEN);
        g_lecturer_count++;
        update_lecturers_file();
    } else if (type == 2) {
        safe_copy(g_subjects[g_subject_count].code, in_id, MAX_ID_LEN);
        safe_copy(g_subjects[g_subject_count].name, in_name, MAX_NAME_LEN);
        g_subject_count++;
        update_subjects_file();
    } else {
        safe_copy(g_students[g_student_count].id, in_id, MAX_ID_LEN);
        safe_copy(g_students[g_student_count].name, in_name, MAX_NAME_LEN);
        g_student_count++;
        update_students_file();
    }

    char suc_msg[MAX_MSG_LEN];
    sprintf(suc_msg,"%s registered successfully.", entity_type);
    print_success(suc_msg);
    print_press_to_continue();
}

// Link a registered lecturer to a registered subject
static inline void assign_lecturer_to_subject() {
    if (g_teaching_count >= MAX_TEACHINGS) {
        print_error("Teaching database full.");
        print_press_to_continue();
        return;
    }
    print_header("Assign Lecturer to Subject");

    char input_subject[MAX_ID_LEN], subject_name[MAX_NAME_LEN];
    get_str_safe_input("Enter Subject Code: ", input_subject, sizeof(input_subject));
    if (!subject_exist(input_subject)) {
        print_error("Subject Code does not exist.");
        print_press_to_continue();
        return;
    }
    get_subject_name_by_id(input_subject,subject_name);

    char input_lecturer[MAX_ID_LEN], lecturer_name[MAX_NAME_LEN];
    get_str_safe_input("Enter Lecturer ID: ", input_lecturer, sizeof(input_lecturer));
    if (!lecturer_exist(input_lecturer)) {
        print_error("Lecturer ID does not exist.");
        print_press_to_continue();
        return;
    }
    get_lecturer_name_by_id(input_lecturer,lecturer_name);

    if (relation_exist(input_subject, input_lecturer, 1)) {
        print_error("This lecturer is already assigned to this subject.");
        print_press_to_continue();
        return;
    }

    safe_copy(g_teachings[g_teaching_count].subject_code, input_subject, MAX_ID_LEN);
    safe_copy(g_teachings[g_teaching_count].lecturer_id, input_lecturer, MAX_ID_LEN);
    g_teaching_count++;

    update_teaching_file();

    char suc_msg[MAX_MSG_LEN];
    sprintf(suc_msg, "Assigned Lecturer %s (%s) to Subject %s (%s) successfully.",
            lecturer_name,input_lecturer, subject_name, input_subject);

    print_success(suc_msg);
    print_press_to_continue();
}
#endif

//CME2509025 Zhang Yi Xuan
