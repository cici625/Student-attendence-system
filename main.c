#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Common.h"
#include "ModuleA.h"
#include "ModuleB.h"
#include "ModuleC.h"

/* --- STUDENT FUNCTIONS --- */
// Display attendance percentage for a specific student
void view_my_attendance(char *student_id) {
    print_header("My Attendance Report");
    int enrolled_any = 0;
    char sub_name[MAX_NAME_LEN];

    for (int i = 0; i < g_enrollment_count; i++) {
        if (strcmp(g_enrollments[i].student_id, student_id) == 0) {
            enrolled_any = 1;
            float rate = calculate_student_attendance_by_subject(student_id, g_enrollments[i].subject_code);
            get_subject_name_by_id(g_enrollments[i].subject_code, sub_name);

            printf("Subject Code    : %s\n", g_enrollments[i].subject_code);
            printf("Subject Name    : %s\n", sub_name);
            printf("Attendance Rate : %.2f%%\n", rate);
            print_dotted_line();
        }
    }

    if (!enrolled_any) {
        printf("You are not enrolled in any subjects currently.\n");
    }
    print_press_to_continue();
}

// Check and display low attendance warning notices for student
void view_my_warnings(const char *login_student_id) {
    int has_warning = 0;
    char sub_name[MAX_NAME_LEN];

    for (int i = 0; i < g_warning_count; i++) {
        if (strcmp(g_warnings[i].student_id, login_student_id) == 0) {
            if (!has_warning) {
                print_header("!!! SYSTEM WARNING NOTICES !!!");
                has_warning = 1;
            }
            get_subject_name_by_id(g_warnings[i].subject_code, sub_name);

            printf("Date            : %s\n", g_warnings[i].date_issued);
            printf("Subject Code    : %s\n", g_warnings[i].subject_code);
            printf("Subject Name    : %s\n", sub_name);
            printf("Attendance Rate : %.2f%%\n", g_warnings[i].percentage);
            printf("Message         : %s\n", g_warnings[i].message);
            print_dotted_line();
        }
    }

    if (has_warning) {
        print_press_to_continue();
    } else {
        print_success("Congratulations! You have maintained an excellent attendance record.");
        print_press_to_continue();
    }
}

/* --- SYSTEM MENUS & MENUS LOGIN --- */
// Main menu for administrator operations
void admin_menu() {
    int admin_choice;
    do {
        print_header("School Administrator Main Menu");
        print_option(1, "Register New Lecturer");
        print_option(2, "Register New Subject");
        print_option(3, "Register New Student");
        print_option(4, "Assign Lecturer to Subject");
        print_option(5, "View Attendance Report by Subject");
        print_option(6, "View Attendance Report by Lecturer");
        print_option(7, "View All Students Attendance Report");
        print_option(8, "Scan and Issue Low Attendance Warnings");
        print_option(9, "View All Warning History");
        print_option(0, "Back to Role Selection");
        print_footer();

        printf("Enter choice: ");
        admin_choice = get_int_input();

        switch (admin_choice) {
            case 0: break;
            case 1: execute_registration(1); break;
            case 2: execute_registration(2); break;
            case 3: execute_registration(3); break;
            case 4: assign_lecturer_to_subject(); break;
            case 5: view_report_by_subject(); break;
            case 6: view_report_by_lecturer(); break;
            case 7: view_all_students_attendance_report(); break;
            case 8: check_and_issue_warnings(); break;
            case 9: view_all_warning_history(); break;
            default:
                print_error("Invalid choice. Please try again.");
                print_press_to_continue();
                break;
        }
    } while (admin_choice != 0);
}

// Lecturer login and menu handling
void lecturer_login() {
    char login_lecturer_id[MAX_ID_LEN];
    char lecturer_name[MAX_NAME_LEN];
    print_header("Lecturer Authentication");

    get_str_safe_input("Enter Lecturer ID to log in: ", login_lecturer_id, sizeof(login_lecturer_id));

    if (!lecturer_exist(login_lecturer_id)) {
        print_error("Invalid Lecturer ID.");
        print_press_to_continue();
        return;
    }

    get_lecturer_name_by_id(login_lecturer_id, lecturer_name);
    char welcome_msg[MAX_MSG_LEN];
    sprintf(welcome_msg, "Login successful. Welcome, %s (%s)!", lecturer_name, login_lecturer_id);
    print_success(welcome_msg);
    print_press_to_continue();

    int lec_choice;
    do {
        print_header("Lecturer Main Menu");
        print_option(1, "Register Student to Subject (Batch)");
        print_option(2, "Start Daily Attendance Roll Call");
        print_option(3, "Modify Past Attendance Record");
        print_option(4, "View Attendance List For My Subject");
        print_option(0, "Logout");
        print_footer();

        printf("Enter choice: ");
        lec_choice = get_int_input();

        switch (lec_choice) {
            case 0:
                print_success("Logged out successfully.");
                print_press_to_continue();
                break;
            case 1: register_student_to_subject_by_lecturer(login_lecturer_id); break;
            case 2: record_daily_attendance(login_lecturer_id); break;
            case 3: update_attendance_record(login_lecturer_id); break;
            case 4: view_attendance_list_for_lecturer(login_lecturer_id); break;
            default:
                print_error("Invalid choice. Please try again.");
                print_press_to_continue();
                break;
        }
    } while (lec_choice != 0);
}

// Student login and menu handling
void student_login() {
    char login_student_id[MAX_ID_LEN];
    char student_name[MAX_NAME_LEN];
    print_header("Student Authentication");

    get_str_safe_input("Enter Student ID to log in: ", login_student_id, sizeof(login_student_id));

    if (!student_exist(login_student_id)) {
        print_error("Invalid Student ID.");
        print_press_to_continue();
        return;
    }

    get_student_name_by_id(login_student_id, student_name);
    char welcome_msg[MAX_MSG_LEN];
    sprintf(welcome_msg, "Login successful. Welcome, %s (%s)!", student_name, login_student_id);
    print_success(welcome_msg);
    print_press_to_continue();

    int stu_choice;
    do {
        print_header("Student Main Menu");
        print_option(1, "View My Attendance");
        print_option(2, "View My Warning");
        print_option(0, "Logout");
        print_footer();

        printf("Enter choice: ");
        stu_choice = get_int_input();

        switch (stu_choice) {
            case 0:
                print_success("Logged out successfully.");
                print_press_to_continue();
                break;
            case 1: view_my_attendance(login_student_id); break;
            case 2: view_my_warnings(login_student_id); break;
            default:
                print_error("Invalid choice. Please try again.");
                print_press_to_continue();
                break;
        }
    } while (stu_choice != 0);
}

/* --- MAIN MENU FOR ROLE SELECTION --- */
int main() {
    // Initialization
    load_all_files_to_memory();

    int role_choice;
    do {
        print_header("Attendance Management System");
        print_option(1, "School Administrator");
        print_option(2, "Lecturer");
        print_option(3, "Student");
        print_option(0, "Exit System");
        print_footer();

        printf("Select Role: ");
        role_choice = get_int_input();

        switch (role_choice) {
            case 0:
                print_success("System exited successfully. All data has been safely saved.");
                break;
            case 1: admin_menu(); break;
            case 2: lecturer_login(); break;
            case 3: student_login(); break;
            default:
                print_error("Invalid Role Selection. Please try again.");
                print_press_to_continue();
                break;
        }
    } while (role_choice != 0);

    return 0;
}

//KONG LE XIN (AIT2602009)
