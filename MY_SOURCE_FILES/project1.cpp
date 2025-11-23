#include "Commands.h"

int main()
{
    Academy_ILIA_Info AIinfo;
    Info *Current_User = new Info();

    AIinfo.loadFromFile("academy_data.txt");
    introduction();
    string input;
    while (true)
    {
        getline(cin, input);

        if (input == "exit")
        {
            handle_exit(AIinfo, Current_User);
            break;
        }
        else if (input == "login")
        {
            handle_login(AIinfo, Current_User);
        }
        else if (input == "signup")
        {
            handle_sign_up(AIinfo, Current_User);
        }
        else if (input == "logout")
        {
            handle_logout(Current_User);
        }
        else if (Current_User->master_data && Current_User->master_data->check_loggedin())
        {
            if (input == "create exam")
            {
                handle_create_exam(AIinfo, Current_User);
            }
            else if (input == "get exam report")
            {
                handle_get_exam_report(AIinfo, Current_User);
            }
            else if (input == "view exam")
            {
                handle_view_exams(Current_User);
            }
            else
            {
                cout << "Invalid command!" << endl;
                show_master_options();
            }
        }
        else if (Current_User->student_data && Current_User->student_data->check_loggedin())
        {
            if (input == "add exam")
            {
                handle_AddExam(AIinfo, Current_User);
            }
            else if (input == "view exams added")
            {
                handle_viewExams_Added(Current_User);
            }
            else if (input == "participate in an exam")
            {
                handle_participate_exam(AIinfo, Current_User);
            }
            else if (input == "get exam report card")
            {
                handle_get_exam_report_card(AIinfo, Current_User);
            }
            else
            {
                cout << "Invalid command!" << endl;
                show_student_options();
            }
        }
        else
        {
           show_options();
        }

        if (Current_User->master_data && Current_User->master_data->check_loggedin())
        {
            cout << "===============*Main Menu*=================" << endl;
            show_master_options();
        }
        else if (Current_User->student_data && Current_User->student_data->check_loggedin())
        {
            cout << "===============*Main Menu*=================" << endl;
            show_student_options();
        }
    }

    return 0;
}
