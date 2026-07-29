#ifndef MODULE_B_H
#define MODULE_B_H

/* ---------- Attendance Reporting ---------- */

// View attendance report by subject
static inline void view_report_by_subject() {
    print_header("View Attendance Report by Subject");
    char input_code[MAX_ID_LEN], sub_name[MAX_NAME_LEN], err_msg[MAX_MSG_LEN], header[MAX_MSG_LEN], stu_name[MAX_NAME_LEN];
    int total = 0, present = 0, absent = 0;

    // Get and validate the subject code entered by the user
    get_str_safe_input("Enter Subject Code: ", input_code, sizeof(input_code));
    if (!subject_exist(input_code)) {
        sprintf(err_msg, "Subject Code [%s] does not exist.", input_code);
        print_error(err_msg);
        print_press_to_continue();
        return;
    }

    // Display the selected subject information
    get_subject_name_by_id(input_code, sub_name);
    sprintf(header, " SUBJECT: %s (%s)", sub_name, input_code);
    print_header(header);

    Attendance filtered[MAX_ATTENDANCE];
    int filtered_count = 0;

    // Collect attendance records that belong to the selected subject
    for (int i = 0; i < g_attendance_count; i++) {
        if (strcmp(g_attendance_records[i].subject_code, input_code) == 0) {
            filtered[filtered_count++] = g_attendance_records[i];
        }
    }

    // Sort records by student ID for easier viewing
    sort_attendance(filtered, filtered_count, 2);

    // Show the attendance rate after all records of a student are displayed
    for (int i = 0; i < filtered_count; i++) {
        if (i == 0 || strcmp(filtered[i].student_id, filtered[i-1].student_id) != 0) {
            get_student_name_by_id(filtered[i].student_id, stu_name);
            printf("\nStudent : %s (%s)\n", stu_name, filtered[i].student_id);
            print_dotted_line();
        }

        printf("  Date: %-12s | Status: %c\n", filtered[i].date, filtered[i].status);

        total++;
        if (filtered[i].status == 'P' || filtered[i].status == 'p') present++;
        else absent++;

        if (i == filtered_count - 1 || strcmp(filtered[i].student_id, filtered[i+1].student_id) != 0) {
            print_dotted_line();
            printf(">> Student %s (%s) -> Attendance Rate: %.2f%%\n", stu_name, filtered[i].student_id, calculate_student_attendance_by_subject(filtered[i].student_id, input_code));
            print_dotted_line();

            if (i < filtered_count - 1) {
                printf("[ Press Enter to view next student's records... ]");
                getchar();
            }
        }
    }

    // Display the overall attendance summary for the subject
    calculate_and_print_att_summary("SUBJECT", input_code, sub_name, total, present, absent);
    print_press_to_continue();
}

// View attendance report by lecturer
static inline void view_report_by_lecturer() {
    print_header("View Attendance Report by Lecturer");
     // Variables for storing lecturer information and attendance statistics
    char input_id[MAX_ID_LEN], lec_name[MAX_NAME_LEN], err_msg[MAX_MSG_LEN], header[MAX_MSG_LEN], sub_name[MAX_NAME_LEN];
    int total = 0, present = 0, absent = 0, sub_total = 0, sub_present = 0;

     // Get and validate the lecturer ID
    get_str_safe_input("Enter Lecturer ID: ", input_id, sizeof(input_id));
    if (!lecturer_exist(input_id)) {
        sprintf(err_msg, "Lecturer ID [%s] does not exist.", input_id);
        print_error(err_msg);
        print_press_to_continue();
        return;
    }

    // Display the selected lecturer information
    get_lecturer_name_by_id(input_id, lec_name);
    sprintf(header, " LECTURER: %s (%s)", lec_name, input_id);
    print_header(header);

    Attendance filtered[MAX_ATTENDANCE];
    int filtered_count = 0;

    // Collect attendance records for subjects taught by the lecturer
    for (int i = 0; i < g_attendance_count; i++) {
        for (int j = 0; j < g_teaching_count; j++) {
            if (strcmp(g_attendance_records[i].subject_code, g_teachings[j].subject_code) == 0 &&
                strcmp(g_teachings[j].lecturer_id, input_id) == 0) {
                filtered[filtered_count++] = g_attendance_records[i];
                break;
            }
        }
    }

    // Sort records by subject for easier viewing
    sort_attendance(filtered, filtered_count, 1);

     // Display attendance records and calculate attendance statistics
    for (int i = 0; i < filtered_count; i++) {
        if (i == 0 || strcmp(filtered[i].subject_code, filtered[i-1].subject_code) != 0) {
            get_subject_name_by_id(filtered[i].subject_code, sub_name);
            printf("\nSubject : %s (%s)\n", sub_name, filtered[i].subject_code);
            print_dotted_line();
            sub_total = sub_present = 0;
        }

        char stu_name[MAX_NAME_LEN];
        get_student_name_by_id(filtered[i].student_id, stu_name);
        printf("  Date: %-12s | Student Name: %-20s | Student ID: %-15s | Status: %c\n", filtered[i].date, stu_name, filtered[i].student_id, filtered[i].status);

        total++;
        sub_total++;
        if (filtered[i].status == 'P' || filtered[i].status == 'p') {
            present++;
            sub_present++;
        } else {
            absent++;
        }

        if (i == filtered_count - 1 || strcmp(filtered[i].subject_code, filtered[i+1].subject_code) != 0) {
            print_dotted_line();
            printf(">> Subject %s (%s) -> Attendance Rate: %.2f%%\n", sub_name, filtered[i].subject_code, sub_total > 0 ? ((float)sub_present / sub_total) * 100.0f : 0.0f);
            print_dotted_line();

            if (i < filtered_count - 1) {
                printf("[ Press Enter to view next subject's records... ]");
                getchar();
            }
        }
    }

    // Display the overall attendance summary for the lecturer
    calculate_and_print_att_summary("LECTURER", input_id, lec_name, total, present, absent);
    print_press_to_continue();
}
// Display attendance rates for all students
static inline void view_all_students_attendance_report() {
    print_header("All Students Attendance Rate Report");
    // Check whether there are any enrollment records
    if (g_enrollment_count == 0) {
        printf("No student enrollment records found in the system.\n");
        print_press_to_continue();
        return;
    }

    // Sort enrollment records by student ID
    sort_enrollment(g_enrollments, g_enrollment_count);
    // Variables for storing student information and attendance statistics
    char stu_name[MAX_NAME_LEN], sub_name[MAX_NAME_LEN];
    float total_rate_sum = 0.0f;
    float student_rate_sum = 0.0f;
    int student_subject_count = 0;

    // Display attendance rates for each enrolled subject
    for (int i = 0; i < g_enrollment_count; i++) {
        if (i == 0 || strcmp(g_enrollments[i].student_id, g_enrollments[i-1].student_id) != 0) {
            student_rate_sum = 0.0f;
            student_subject_count = 0;

            get_student_name_by_id(g_enrollments[i].student_id, stu_name);
            printf("\nStudent : %s (%s)\n", stu_name, g_enrollments[i].student_id);
            print_dotted_line();
        }

        get_subject_name_by_id(g_enrollments[i].subject_code, sub_name);
        float rate = calculate_student_attendance_by_subject(g_enrollments[i].student_id, g_enrollments[i].subject_code);
        total_rate_sum += rate;
        student_rate_sum += rate;
        student_subject_count++;

        printf("  Subject: %-15s | Subject Name: %-20s | Attendance Rate: %.2f%%\n", g_enrollments[i].subject_code, sub_name, rate);

        if (i == g_enrollment_count - 1 || strcmp(g_enrollments[i].student_id, g_enrollments[i+1].student_id) != 0) {
            print_dotted_line();
            printf(">> Student %s (%s) -> Total Enrollment Rate: %.2f%%\n",stu_name,g_enrollments[i].student_id,student_rate_sum / student_subject_count);
            print_dotted_line();

            if (i < g_enrollment_count - 1) {
                printf("[ Press Enter to view next student's records... ]");
                getchar();
            }
        }
    }

    // Display the overall attendance summary for all students
    printf("\nALL STUDENTS ATTENDANCE SUMMARY REPORT\n");
    print_dotted_line();
    printf("Total Enrollment Records Scanned : %d\n", g_enrollment_count);
    printf("Average Attendance Rate          : %.2f%%\n", total_rate_sum / g_enrollment_count);
    print_dotted_line();
    print_press_to_continue();
}
/* ---------- WARNINGS ---------- */

// Check and issue warnings for students with low attendance
static inline void check_and_issue_warnings() {
    print_header("Scan and Issue Low Attendance Warnings (< 80%)");
    int alert_count = 0;
    int approved_warnings = 0;
    char choice[10], current_date[MAX_DATE_LEN], stu_name[MAX_NAME_LEN], sub_name[MAX_NAME_LEN];
    // Get today's date for the warning record
    get_str_safe_input("Enter Today's Date (YYYY-MM-DD): ", current_date, sizeof(current_date));

    for (int i = 0; i < g_enrollment_count; i++) {
        float rate = calculate_student_attendance_by_subject(g_enrollments[i].student_id, g_enrollments[i].subject_code);
        if (rate < 80.0f) {
            if (relation_exist(g_enrollments[i].student_id, g_enrollments[i].subject_code, 3)) continue;
            if (g_warning_count >= MAX_WARNINGS) {
                print_error("Warning database full.");
                break;
            }

            alert_count++;
            get_student_name_by_id(g_enrollments[i].student_id, stu_name);
            get_subject_name_by_id(g_enrollments[i].subject_code, sub_name);

            printf("\n-------------------------------------- ATTENDANCE ALERT %d ------------------------------------------\n", alert_count);
            printf("Student ID   : %s\n", g_enrollments[i].student_id);
            printf("Student Name : %s\n", stu_name);
            printf("Subject Code : %s\n", g_enrollments[i].subject_code);
            printf("Subject Name : %s\n", sub_name);
            printf("Attendance   : %.2f%%\n", rate);
            print_dotted_line();
            printf("Issue an official warning notice? (Y/N): ");
            fgets(choice, sizeof(choice), stdin);

            // Save the warning if approved by the lecturer
            if (choice[0] == 'Y' || choice[0] == 'y') {
                safe_copy(g_warnings[g_warning_count].student_id, g_enrollments[i].student_id, MAX_ID_LEN);
                safe_copy(g_warnings[g_warning_count].subject_code, g_enrollments[i].subject_code, MAX_ID_LEN);
                g_warnings[g_warning_count].percentage = rate;
                safe_copy(g_warnings[g_warning_count].date_issued, current_date, MAX_DATE_LEN);

                sprintf(g_warnings[g_warning_count].message,
                        "WARNING!! Attendance is %.2f%% in %s (%s), below 80%% requirement.",
                        rate, sub_name, g_enrollments[i].subject_code);
                g_warning_count++;
                approved_warnings++;
                print_success("Warning recorded in system memory.");
            }
        }
    }

    // Display the warning summary and save new warning records
    if (alert_count == 0) {
        printf("\nNo new low-attendance triggers discovered.\n");
    }
    else {
        if (approved_warnings > 0){
            update_warnings_file();
            print_success("All new warnings written to file successfully.");
        }
        print_dotted_line();
        printf("WARNING SUMMARY REPORT\n");
        printf("Total Official Warnings Issued : %d\n", approved_warnings);
        printf("Total Low Attendance Triggers Found : %d\n", alert_count);
        print_dotted_line();
    }

    print_press_to_continue();
}

// View all warning history
static inline void view_all_warning_history() {
    print_header("All Warning / Reminder History");
    if (g_warning_count == 0) {
        printf("No warning history found in the system.\n");
        print_press_to_continue();
        return;
    }

    char stu_name[MAX_NAME_LEN], sub_name[MAX_NAME_LEN];

    // Loop through all warning records stored in the system
    for (int i = 0; i < g_warning_count; i++) {
        get_student_name_by_id(g_warnings[i].student_id, stu_name);
        get_subject_name_by_id(g_warnings[i].subject_code, sub_name);

        // Display warning record information
        printf("RECORD #%d\n", i + 1);
        printf("Date         : %s\n", g_warnings[i].date_issued);
        printf("Student      : %s(%s)\n", stu_name, g_warnings[i].student_id);
        printf("Subject      : %s(%s)\n", sub_name, g_warnings[i].subject_code);
        printf("Attendance   : %.1f%%\n", g_warnings[i].percentage);
        printf("Message      : %s\n", g_warnings[i].message);
        print_dotted_line();

        // Pause after every three records to avoid displaying too much information at once
        if ((i + 1) % 3 == 0 && (i + 1) < g_warning_count) {
            printf("\n--- Press Enter to view next page ---");
            getchar();
            print_header("All Warning / Reminder History (Continued)");
        }
    }

     // Wait for user input before returning to the previous menu
    print_press_to_continue();
}

#endif

// ACC2409054 Yu Jie
