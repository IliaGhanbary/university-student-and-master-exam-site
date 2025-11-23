#ifndef COMMANDS_H
#define COMMANDS_H
#include "Academy.h"

void handle_logout(Info *Current_User);

void handle_exit(Academy_ILIA_Info &AIinfo, Info *Current_User);

bool check_already_logged_in(Info *Current_User);

void login_master(Academy_ILIA_Info &AIinfo, Info *Current_User, const string &tmp_id);

void login_student(Academy_ILIA_Info &AIinfo, Info *Current_User, const string &tmp_id);

void handle_login(Academy_ILIA_Info &AIinfo, Info *Current_User);

string get_valid_id(Academy_ILIA_Info &AIinfo, Info *Current_User);

void signup_master(Academy_ILIA_Info &AIinfo, Info *Current_User);

void signup_student(Academy_ILIA_Info &AIinfo, Info *Current_User);

void handle_sign_up(Academy_ILIA_Info &AIinfo, Info *Current_User);

bool check_master_privileges(Info *Current_User);

Master::Exam *initialize_exam(Info *Current_User);

bool handle_four_option_question(Master::Exam::Question *newq, Info *Current_User, Master::Exam *NewE);

bool handle_short_answer_question(Master::Exam::Question *newq, Info *Current_User, Master::Exam *NewE);

bool handle_long_answer_question(Master::Exam::Question *newq, Info *Current_User, Master::Exam *NewE);

bool add_question(Master::Exam *NewE, Info *Current_User);

void remove_question(Master::Exam *NewE, Info *Current_User);

void manage_questions(Master::Exam *NewE, Info *Current_User, bool &examCompleted);

void handle_create_exam(Academy_ILIA_Info &AIinfo, Info *Current_User);

void display_exam_list(Master::Exam *exam_head);

void view_specific_exam(Master::Exam *exam_head, const string &exam_input, Info *Current_User);

void handle_view_exams(Info *Current_User);

void handle_AddExam(Academy_ILIA_Info &AIinfo, Info *Current_User);

void handle_viewExams_Added(Info *Current_User);

bool check_student_privileges(Info *Current_User);

Student::Exam_S *find_exam_to_participate(Academy_ILIA_Info &AIinfo, Info *Current_User);

bool confirm_exam_start(Student::Exam_S *exam);

void conduct_exam(Academy_ILIA_Info &AIinfo, Info *Current_User, Student::Exam_S *exam_s, const string &exam_code);

void handle_participate_exam(Academy_ILIA_Info &AIinfo, Info *Current_User);

void handle_check(Info *Current_User, Master::Exam *tmp_exam, Academy_ILIA_Info &AIinfo);

void handle_get_exam_report(Academy_ILIA_Info &AIinfo, Info *Current_User);

void handle_get_exam_report_card(Academy_ILIA_Info &AIinfo, Info *Current_User);

void introduction();

void show_master_options();

void show_student_options();

void show_options();

#endif
