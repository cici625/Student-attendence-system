#ifndef MODULE_C_H
#define MODULE_C_H

/* --- LECTURER OPERATIONS --- */

//Get attendance status (P = Present, A = Absent)
static inline char get_attendance_status_input(const char *prompt) {
    char status_input[10];

    while (1) {
        printf("%s", prompt);
        fgets(status_input, sizeof(status_input), stdin);

        char s = status_input[0];
        if (s == 'P' || s == 'p') return 'P';
        if (s == 'A' || s == 'a') return 'A';

        printf("Invalid option. Please use P for Present or A for Absent.\n");
    }
}

//Let lecturer to choose 1 of their assigned subjects
static inline int lecturer_chosen_subject(const char *lecturer_id, char *output_subject_code) {
    char assigned_subjects[MAX_SUBJECTS][MAX_ID_LEN];
    char sub_name[MAX_NAME_LEN];
    int assigned_count = 0;

    //Find all subjects assigned to the lecturer
    for (int i = 0; i < g_teaching_count; i++) {
        if (strcmp(g_teachings[i].lecturer_id, lecturer_id) == 0) {
            safe_copy(assigned_subjects[assigned_count++], g_teachings[i].subject_code, MAX_ID_LEN);
        }
    }

    //If didn't find any subjects, stop
    if (assigned_count == 0) {
        print_error("You have no assigned subjects.");
        print_press_to_continue();
        return 0;
    }

    //Display the subject list
    printf("\nYour Assigned Subjects:\n");
    for (int i = 0; i < assigned_count; i++) {
        get_subject_name_by_id(assigned_subjects[i], sub_name);
        printf("  [%d] %s - %s\n", i + 1, assigned_subjects[i], sub_name);
    }

    int choice = -1;
    //Ask the lecturer to choose a subject
    do {
        printf("Select Subject (1-%d): ", assigned_count);
        choice = get_int_input();
        if (choice < 1 || choice > assigned_count) {
            printf("Invalid selection. Try again.\n");
        }
    } while (choice < 1 || choice > assigned_count);

    safe_copy(output_subject_code, assigned_subjects[choice - 1], MAX_ID_LEN);
    return 1;
}

//Register 1 or more students into a subject
static inline void register_student_to_subject_by_lecturer(const char *login_lecturer_id) {
    print_header("Register Student to Subject (Batch)");
    char input_subject[MAX_ID_LEN], input_student[MAX_ID_LEN];
    char sub_name[MAX_NAME_LEN], stu_name[MAX_NAME_LEN];

    //Let the lecturer choose a subject
    if (!lecturer_chosen_subject(login_lecturer_id, input_subject)) {
        return;
    }

    get_subject_name_by_id(input_subject, sub_name);
    printf("\nEnrolling into: %s (%s)\n", sub_name, input_subject);

    //Keep enrolling students until press "Enter"
    while (1) {
        printf("\nEnter Student ID to enroll (or press Enter to finish): ");
        fgets(input_student, sizeof(input_student), stdin);
        input_student[strcspn(input_student, "\r\n")] = '\0';

        //If no student ID enter, stop (Press "Enter")
        if (!input_student[0]) {
            break;
        }
        //Check if enrollment is full
        if (g_enrollment_count >= MAX_ENROLLMENTS) {
            print_error("Enrollment database full.");
            break;
        }
        //Check whether the student exists
        if (!student_exist(input_student)) {
            print_error("Student ID does not exist.");
            continue;
        }
        //Check student's already enrolled in this subject
        if (relation_exist(input_subject, input_student, 2)) {
            print_error("Already enrolled.");
            continue;
        }

        get_student_name_by_id(input_student, stu_name);
        safe_copy(g_enrollments[g_enrollment_count].subject_code, input_subject, MAX_ID_LEN);
        safe_copy(g_enrollments[g_enrollment_count].student_id, input_student, MAX_ID_LEN);
        g_enrollment_count++;

        printf("Success: Enrolled student %s (%s).\n", stu_name, input_student);
    }

    update_enrollments_file();
    print_success("Enrollment session closed.");
    print_press_to_continue();
}

//Record attendance for all students in a subject
static inline void record_daily_attendance(char *lecturer_id) {
    print_header("Record Daily Attendance");
    char target_subject[MAX_ID_LEN], subject_name[MAX_NAME_LEN], input_date[MAX_DATE_LEN];

    //Let the lecturer choose a subject
    if (!lecturer_chosen_subject(lecturer_id, target_subject)) {
        return;
    }

    get_subject_name_by_id(target_subject, subject_name);
    printf("\nRecording attendance for: %s (%s)\n", subject_name, target_subject);
    get_str_safe_input("Enter Attendance Date (YYYY-MM-DD): ", input_date, sizeof(input_date));

    int students_found = 0;
    //Go through all enrollment records
    for (int i = 0; i < g_enrollment_count; i++) {
        //Check if the student is enrolled in the selected subject
        if (strcmp(g_enrollments[i].subject_code, target_subject) == 0) {
            //If the attendance list full, stop
            if (g_attendance_count >= MAX_ATTENDANCE) {
                print_error("Attendance database full.");
                break;
            }

            char student_name[MAX_NAME_LEN], prompt[150];
            get_student_name_by_id(g_enrollments[i].student_id, student_name);
            students_found = 1;

            sprintf(prompt, "Student: %s (%s) -> Enter Status (P/A): ", student_name, g_enrollments[i].student_id);

            safe_copy(g_attendance_records[g_attendance_count].date, input_date, MAX_DATE_LEN);
            safe_copy(g_attendance_records[g_attendance_count].subject_code, target_subject, MAX_ID_LEN);
            safe_copy(g_attendance_records[g_attendance_count].student_id, g_enrollments[i].student_id, MAX_ID_LEN);
            g_attendance_records[g_attendance_count].status = get_attendance_status_input(prompt);
            g_attendance_count++;
        }
    }

    //If no student's enrolled, display a message
    if (!students_found) {
        printf("\nNo students registered under subject [%s] - %s.\n", target_subject, subject_name);
    } else {
        update_attendance_file();
        print_success("Attendance session recorded.");
    }
    print_press_to_continue();
}

//Update a student's attendance record
static inline void update_attendance_record(char *lecturer_id) {
    print_header("Modify Attendance Record");
    char input_date[MAX_DATE_LEN], input_student_id[MAX_ID_LEN];
    char stu_name[MAX_NAME_LEN], sub_name[MAX_NAME_LEN];

    get_str_safe_input("Enter Target Date (YYYY-MM-DD): ", input_date, sizeof(input_date));
    get_str_safe_input("Enter Student ID: ", input_student_id, sizeof(input_student_id));
    get_student_name_by_id(input_student_id, stu_name);

    int matched_indices[MAX_ATTENDANCE];
    int matched_count = 0;

    //Search all attendance records
    for (int i = 0; i < g_attendance_count; i++) {
        //Check if the date and student ID match
        if (strcmp(g_attendance_records[i].date, input_date) == 0 &&
            strcmp(g_attendance_records[i].student_id, input_student_id) == 0) {

            //Check if this lecturer teaches the subject
            if (relation_exist(g_attendance_records[i].subject_code, lecturer_id, 1)) {
                matched_indices[matched_count++] = i;
                //If the array is full, stop
                if (matched_count >= MAX_ATTENDANCE) {
                    break;
                }
            }
        }
    }

    //Not matching record found
    if (matched_count == 0) {
        print_error("No match found or unauthorized to modify this student's records on this date.");
        print_press_to_continue();
        return;
    }

    int target_idx = matched_indices[0];
    //If more than 1 records found
    if (matched_count > 1) {
        printf("\nMultiple records discovered for student %s (%s) on %s:\n", stu_name, input_student_id, input_date);
        //Display all matching records
        for (int i = 0; i < matched_count; i++) {
            int idx = matched_indices[i];
            get_subject_name_by_id(g_attendance_records[idx].subject_code, sub_name);
            printf("  [%d] Subject: %s (%s) | Status: [%c]\n",
                   i + 1, sub_name, g_attendance_records[idx].subject_code, g_attendance_records[idx].status);
        }

        int choice = -1;
        //Ask the lecturer to choose which record update
        while (choice < 1 || choice > matched_count) {
            printf("\nSelect which subject record to modify (1-%d): ", matched_count);
            choice = get_int_input();
        }
        target_idx = matched_indices[choice - 1];
    } else {
        //1 record found
        get_subject_name_by_id(g_attendance_records[target_idx].subject_code, sub_name);
        printf("\nMatched Record -> Student: %s | Subject: %s (%s) | Status: [%c]\n",
               stu_name, sub_name, g_attendance_records[target_idx].subject_code, g_attendance_records[target_idx].status);
    }

    g_attendance_records[target_idx].status = get_attendance_status_input("Enter New Status (P/A): ");

    update_attendance_file();
    print_success("Attendance update applied and synced to storage layout.");
    print_press_to_continue();
}

// View the detailed student attendance for a specific course by lecturer
static inline void view_attendance_list_for_lecturer(const char *lecturer_id) {
    print_header("View Attendance List For Your Subject");
    char target_subject[MAX_ID_LEN], subject_name[MAX_NAME_LEN], stu_name[MAX_NAME_LEN];

    //Let the lecturer choose a subject
    if (!lecturer_chosen_subject(lecturer_id, target_subject)) {
        return;
    }

    get_subject_name_by_id(target_subject, subject_name);
    printf("\nAttendance Records for Subject [%s] - %s:\n", target_subject, subject_name);
    print_header("");

    Attendance filtered[MAX_ATTENDANCE];
    int filtered_count = 0;
    int present_count = 0;

    //Copy attendance records of the selected subject
    for (int i = 0; i < g_attendance_count; i++) {
        if (strcmp(g_attendance_records[i].subject_code, target_subject) == 0) {
            filtered[filtered_count++] = g_attendance_records[i];
        }
    }

    sort_attendance(filtered, filtered_count, 2);

    //Display each attendance record
    for (int i = 0; i < filtered_count; i++) {
        //If new student, display student's information
        if (i == 0 || strcmp(filtered[i].student_id, filtered[i-1].student_id) != 0) {
            get_student_name_by_id(filtered[i].student_id, stu_name);
            printf("\nStudent : %s (%s)\n", stu_name, filtered[i].student_id);
            print_dotted_line();
        }

        printf("  Date: %-12s | Status: %c\n", filtered[i].date, filtered[i].status);
        //Count how many present
        if (filtered[i].status == 'P' || filtered[i].status == 'p') {
            present_count++;
        }

        //When the last record of student reached
        if (i == filtered_count - 1 || strcmp(filtered[i].student_id, filtered[i+1].student_id) != 0) {
            float rate = calculate_student_attendance_by_subject(filtered[i].student_id, target_subject);
            print_dotted_line();
            printf(">> Student %s (%s) -> Attendance Rate: %.2f%%\n", stu_name, filtered[i].student_id, rate);
            print_dotted_line();

            //Pause before showing next student's record
            if (i < filtered_count - 1) {
                printf("[ Press Enter to view next student's records... ]");
                getchar();
            }
        }
    }

    int absent_count = filtered_count - present_count;
    calculate_and_print_att_summary("SUBJECT", target_subject, subject_name, filtered_count, present_count, absent_count);
    print_press_to_continue();
}

#endif

//PANG SHI PEY (AIT2602010)
