#include "Commands.h"

void handle_logout(Info *Current_User)
{
    if (!Current_User)
        return;
    if (Current_User->master_data && Current_User->master_data->check_loggedin())
    {
        Current_User->master_data->unsave_loggedin();
        cout << "Logged out of Master " << Current_User->master_data->get_LAST_NAME() << "'s account" << endl;
        Current_User->master_data = nullptr;
    }
    if (Current_User->student_data && Current_User->student_data->check_loggedin())
    {
        Current_User->student_data->unsave_loggedin();
        cout << "Logged out of Student " << Current_User->student_data->get_LAST_NAME() << "'s account" << endl;
        Current_User->student_data = nullptr;
    }
    cout << CHOOSE_NEXT_COMMAND << endl;
}

void handle_exit(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    AIinfo.saveToFile("academy_data.txt");
    handle_logout(Current_User);
    delete Current_User;
    cout << "Exiting program. Goodbye!" << endl;
    return;
}

bool check_already_logged_in(Info *Current_User)
{
    if (!Current_User)
        return false;
    if ((Current_User->master_data && Current_User->master_data->check_loggedin()) ||
        (Current_User->student_data && Current_User->student_data->check_loggedin()))
    {
        cout << "Another account is already logged in. Please logout first." << endl;
        return true;
    }
    return false;
}

void login_master(Academy_ILIA_Info &AIinfo, Info *Current_User, const string &tmp_id)
{
    cout << "==============*Master Login Panel*==============" << endl;
    Master *master = AIinfo.SEARCH_MASTER_ID(tmp_id);
    Current_User->master_data = master;
    cout << "ID verified as Master" << endl
         << "Please enter your password" << endl
         << "Your input: ";
    string mpw;
    getline(cin, mpw);
    if (mpw == "logout")
    {
        handle_logout(Current_User);
        return;
    }
    while (master->get_PASSWORD() != mpw)
    {
        cout << "Wrong Password, Please try again" << endl
             << "Your input: ";
        getline(cin, mpw);
        if (mpw == "logout")
        {
            handle_logout(Current_User);
            return;
        }
    }
    cout << "Account verification successfully completed as Master" << endl
         << "Welcome Mr/Ms " << master->get_LAST_NAME() << endl;
    Current_User->master_data->save_loggedin();
}

void login_student(Academy_ILIA_Info &AIinfo, Info *Current_User, const string &tmp_id)
{
    cout << "==============*Student Login Panel*==============" << endl;
    Student *student = AIinfo.SEARCH_STUDENT_ID(tmp_id);
    Current_User->student_data = student;
    cout << "ID verified as Student" << endl
         << "Please enter your password" << endl
         << "Your input: ";
    string spw;
    getline(cin, spw);
    if (spw == "logout")
    {
        handle_logout(Current_User);
        return;
    }
    while (student->get_PASSWORD() != spw)
    {
        cout << "Wrong Password, Please try again" << endl
             << "Your input: ";
        getline(cin, spw);
        if (spw == "logout")
        {
            handle_logout(Current_User);
            return;
        }
    }
    cout << "Account verification successfully completed as Student" << endl
         << "Welcome Mr/Ms " << student->get_LAST_NAME() << endl;
    Current_User->student_data->save_loggedin();
}

void handle_login(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    cout << "=================*Login Panel*=================" << endl;
    if (check_already_logged_in(Current_User))
        return;

    cout << "Please enter your ID (numeric characters only):" << endl
         << "Your input: ";
    string tmp_id;
    while (true)
    {
        getline(cin, tmp_id);
        if (tmp_id == "logout")
        {
            handle_logout(Current_User);
            break;
        }
        if (!isValidID(tmp_id))
        {
            cout << "Invalid ID. Please enter only numeric characters or 'logout':" << endl
                 << "Your input: ";
            continue;
        }
        Master *master = AIinfo.SEARCH_MASTER_ID(tmp_id);
        if (master)
        {
            login_master(AIinfo, Current_User, tmp_id);
            break;
        }
        Student *student = AIinfo.SEARCH_STUDENT_ID(tmp_id);
        if (student)
        {
            login_student(AIinfo, Current_User, tmp_id);
            break;
        }
        cout << "Wrong ID, Please try again" << endl
             << "Your input: ";
    }
}

string get_valid_id(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    string tmp_id;
    while (true)
    {
        getline(cin, tmp_id);
        if (tmp_id == "logout")
        {
            handle_logout(Current_User);
            return "logout";
        }
        if (!isValidID(tmp_id))
        {
            cout << "Invalid ID. Please enter only numeric characters or 'logout':" << endl
                 << "Your input: ";
            continue;
        }
        if (AIinfo.SEARCH_MASTER_ID(tmp_id) || AIinfo.SEARCH_STUDENT_ID(tmp_id))
        {
            cout << "ID already exists. Please use a unique ID." << endl
                 << "Your input: ";
            continue;
        }
        break;
    }
    return tmp_id;
}

void signup_master(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    cout << "=================*Master Signup Panel*=================" << endl;
    Master master;
    cout << "Degree saved as Master" << endl
         << "Now please enter your Name" << endl
         << "Your input: ";
    string tmp_name;
    getline(cin, tmp_name);
    if (tmp_name == "logout")
    {
        handle_logout(Current_User);
        return;
    }
    master.set_NAME(tmp_name);
    cout << "Name saved as " << tmp_name << endl
         << "Now please enter your Last Name" << endl
         << "Your input: ";
    string tmp_lastname;
    getline(cin, tmp_lastname);
    if (tmp_lastname == "logout")
    {
        handle_logout(Current_User);
        return;
    }
    master.set_LAST_NAME(tmp_lastname);
    cout << "Last Name saved as " << tmp_lastname << endl
         << "Now please enter your ID (numeric characters only)" << endl
         << "Your input: ";

    string tmp_id = get_valid_id(AIinfo, Current_User);
    if (tmp_id == "logout")
        return;
    master.set_ID(tmp_id);

    cout << "ID saved as " << tmp_id << endl
         << "Now please enter the number of course(s) you want to present" << endl
         << "Your input: ";
    string tmp_number;
    while (true)
    {
        getline(cin, tmp_number);
        if (tmp_number == "logout")
        {
            handle_logout(Current_User);
            return;
        }
        if (!isValidID(tmp_number))
        {
            cout << "Invalid input, Please input numeric characters only or input 'logout'" << endl;
            continue;
        }
        break;
    }
    int M = stoi(tmp_number);
    master.set_COURSE_COURSES_AMOUNT(M);
    cout << "Number of courses saved as " << M << endl;
    for (int j = 0; j < M; j++)
    {
        cout << "Enter course number " << j + 1 << ": ";
        string tmp_course;
        getline(cin, tmp_course);
        if (tmp_course == "logout")
        {
            handle_logout(Current_User);
            return;
        }
        master.set_course_number_i(tmp_course, j);
    }
    cout << "Course(s) saved" << endl
         << "Now please enter your password" << endl
         << "Your input: ";
    string tmp_password;
    getline(cin, tmp_password);
    if (tmp_password == "logout")
    {
        handle_logout(Current_User);
        return;
    }
    master.set_PASSWORD(tmp_password);
    AIinfo.STORE_MASTER(master);
    cout << "Password saved" << endl
         << "Welcome to our Academy, Mr/Ms " << tmp_lastname << endl;
    if (!check_already_logged_in(Current_User))
    {
        cout << "Now please enter your ID and password again to login to your account" << endl;
        handle_login(AIinfo, Current_User);
    }
}

void signup_student(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    cout << "================*Student Signup Panel*================" << endl;
    Student student;
    cout << "Degree saved as Student" << endl
         << "Now please enter your Name" << endl
         << "Your input: ";
    string tmp_name;
    getline(cin, tmp_name);
    if (tmp_name == "logout")
    {
        handle_logout(Current_User);
        return;
    }
    student.set_NAME(tmp_name);
    cout << "Name saved as " << tmp_name << endl
         << "Now please enter your Last Name" << endl
         << "Your input: ";
    string tmp_lastname;
    getline(cin, tmp_lastname);
    if (tmp_lastname == "logout")
    {
        handle_logout(Current_User);
        return;
    }
    student.set_LAST_NAME(tmp_lastname);
    cout << "Last Name saved as " << tmp_lastname << endl
         << "Now please enter your ID (numeric characters only)" << endl
         << "Your input: ";

    string tmp_id = get_valid_id(AIinfo, Current_User);
    if (tmp_id == "logout")
        return;
    student.set_ID(tmp_id);

    cout << "ID saved as " << tmp_id << endl
         << "Now please enter your field of study" << endl
         << "Your input: ";
    string tmp_field;
    getline(cin, tmp_field);
    if (tmp_field == "logout")
    {
        handle_logout(Current_User);
        return;
    }
    student.set_FIELD_OF_STUDY(tmp_field);
    cout << "Field of study saved as " << tmp_field << endl
         << "Now please enter your password" << endl
         << "Your input: ";
    string tmp_password;
    getline(cin, tmp_password);
    if (tmp_password == "logout")
    {
        handle_logout(Current_User);
        return;
    }
    student.set_PASSWORD(tmp_password);
    AIinfo.STORE_STUDENT(student);
    cout << "Password saved" << endl
         << "Welcome to our Academy, Mr/Ms " << tmp_lastname << endl;
    if (!check_already_logged_in(Current_User))
    {
        cout << "Now please enter your ID and password again to login to your account" << endl;
        handle_login(AIinfo, Current_User);
    }
}

void handle_sign_up(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    cout << "==================*Signup Panel*==================" << endl;
    if (!Current_User)
        return;
    while (true)
    {
        cout << "Options:" << endl;
        cout << "|1-Enter 'Master' to sign up as a Master" << endl
             << "|2-Enter 'Student' to sign up as a Student" << endl
             << "|3-Enter 'logout' to return to the main page" << endl
             << "Your input: ";
        string tmp;
        getline(cin, tmp);
        if (tmp == "logout")
        {
            handle_logout(Current_User);
            break;
        }
        else if (tmp == "Master")
        {
            signup_master(AIinfo, Current_User);
            break;
        }
        else if (tmp == "Student")
        {
            signup_student(AIinfo, Current_User);
            break;
        }
        else
            cout << "Invalid choice. Please try again." << endl
                 << "Your input: ";
    }
}

bool check_master_privileges(Info *Current_User)
{
    if (!Current_User || !Current_User->master_data || !Current_User->master_data->check_loggedin())
    {
        cout << "Error: You must be logged in as a Master to create an exam" << endl;
        return false;
    }
    return true;
}

Master::Exam *initialize_exam(Info *Current_User)
{
    Master::Exam *NewE = Current_User->master_data->Create_Exam();
    if (!NewE)
    {
        cout << "Error: Failed to create exam" << endl;
        return nullptr;
    }
    cout << "Please enter the name or title of your exam" << endl
         << "Your input: ";
    string tmp_exam_name;
    getline(cin, tmp_exam_name);
    if (tmp_exam_name == "logout")
    {
        if (Current_User->master_data->exam_head == NewE)
        {
            Current_User->master_data->exam_head = NewE->next;
            if (!Current_User->master_data->exam_head)
            {
                Current_User->master_data->exam_tail = nullptr;
            }
        }
        delete NewE;
        handle_logout(Current_User);
        return nullptr;
    }
    NewE->setExamName(tmp_exam_name);
    NewE->GenerateExamCode();
    cout << "Exam created with the name: " << tmp_exam_name << endl;
    cout << "Exam code: " << NewE->Get_Exam_code() << endl;
    return NewE;
}

bool handle_four_option_question(Master::Exam::Question *newq, Info *Current_User, Master::Exam *NewE)
{
    newq->set_type_4option();
    cout << "Please enter the question text" << endl
         << "Your input: ";
    string tmp_q;
    getline(cin, tmp_q);
    if (tmp_q == "logout")
    {
        NewE->Remove_Question(newq->Question_number);
        Current_User->logoutRequested = true;
        return false;
    }
    newq->setQuestion_text_and_answer(tmp_q, 0);

    for (int i = 1; i <= 4; i++)
    {
        cout << "Enter option " << i << ": ";
        string tmp_option;
        getline(cin, tmp_option);
        if (tmp_option == "logout")
        {
            NewE->Remove_Question(newq->Question_number);
            Current_User->logoutRequested = true;
            return false;
        }
        if (tmp_option.empty())
        {
            cout << "Option cannot be empty. Using default 'Option " << i << "'" << endl;
            tmp_option = "Option " + to_string(i);
        }
        newq->set_option_number_x(tmp_option, i);
    }

    int correct_idx = 0;
    while (true)
    {
        cout << "Which option is correct? (1-4): ";
        string correct_option;
        getline(cin, correct_option);
        if (correct_option == "logout")
        {
            NewE->Remove_Question(newq->Question_number);
            Current_User->logoutRequested = true;
            return false;
        }
        try
        {
            correct_idx = stoi(correct_option);
            if (correct_idx < 1 || correct_idx > 4)
            {
                cout << "Please enter a number between 1 and 4" << endl;
                continue;
            }
            break;
        }
        catch (...)
        {
            cout << "Invalid input. Please enter a number (1-4)." << endl;
        }
    }
    newq->set_4option_answer(newq->get_option_num_x(correct_idx));

    float pos_grade = 0, neg_grade = 0;
    while (true)
    {
        cout << "Enter positive grade (with exactly 2 decimal places more would not be considered): ";
        string pos_grade_str;
        getline(cin, pos_grade_str);
        if (pos_grade_str == "logout")
        {
            NewE->Remove_Question(newq->Question_number);
            Current_User->logoutRequested = true;
            return false;
        }
        try
        {
            float grade = stof(pos_grade_str);
            grade = round(grade * 100) / 100;
            if (grade < 0)
            {
                cout << "Grade cannot be negative. Please try again." << endl;
                continue;
            }
            newq->set_positive_grade(grade);
            break;
        }
        catch (...)
        {
            cout << "Invalid input. Please enter a valid number with 2 decimal places (e.g., 3.50)." << endl;
        }
    }

    while (true)
    {
        cout << "Enter negative grade (with exactly 2 decimal places more would not be considered): ";
        string neg_grade_str;
        getline(cin, neg_grade_str);
        if (neg_grade_str == "logout")
        {
            NewE->Remove_Question(newq->Question_number);
            Current_User->logoutRequested = true;
            return false;
        }
        try
        {
            float grade = stof(neg_grade_str);
            grade = round(grade * 100) / 100;
            newq->set_negative_grade(grade);
            break;
        }
        catch (...)
        {
            cout << "Invalid input. Please enter a valid number with 2 decimal places (e.g., 0.50)." << endl;
        }
    }
    return true;
}

bool handle_short_answer_question(Master::Exam::Question *newq, Info *Current_User, Master::Exam *NewE)
{
    newq->set_type_short();
    cout << "Please enter the question text" << endl
         << "Your input: ";
    string tmp_q;
    getline(cin, tmp_q);
    if (tmp_q == "logout")
    {
        NewE->Remove_Question(newq->Question_number);
        Current_User->logoutRequested = true;
        return false;
    }
    newq->setQuestion_text_and_answer(tmp_q, 0);

    string tmp_answer;
    while (true)
    {
        cout << "Enter the correct answer (float number OR single word, no spaces): ";
        getline(cin, tmp_answer);
        if (tmp_answer == "logout")
        {
            NewE->Remove_Question(newq->Question_number);
            Current_User->logoutRequested = true;
            return false;
        }
        if (tmp_answer.empty())
        {
            cout << "Answer cannot be empty. Please try again." << endl;
            continue;
        }
        if (isValidFloat(tmp_answer) || isSingleWord(tmp_answer))
        {
            break;
        }
        cout << "Invalid answer. Enter a float (e.g., 3.14) or a single word (e.g., yes), no spaces: ";
    }
    newq->set_short_answer(tmp_answer);

    float pos_grade = 0, neg_grade = 0;
    while (true)
    {
        cout << "Enter positive grade (with exactly 2 decimal places more would not be considered): ";
        string pos_grade_str;
        getline(cin, pos_grade_str);
        if (pos_grade_str == "logout")
        {
            NewE->Remove_Question(newq->Question_number);
            Current_User->logoutRequested = true;
            return false;
        }
        try
        {
            float grade = stof(pos_grade_str);
            grade = round(grade * 100) / 100;
            if (grade < 0)
            {
                cout << "Grade cannot be negative. Please try again." << endl;
                continue;
            }
            newq->set_positive_grade(grade);
            break;
        }
        catch (...)
        {
            cout << "Invalid input. Please enter a valid number with 2 decimal places (e.g., 2.00)." << endl;
        }
    }

    while (true)
    {
        cout << "Enter negative grade (with exactly 2 decimal places more would not be considered): ";
        string neg_grade_str;
        getline(cin, neg_grade_str);
        if (neg_grade_str == "logout")
        {
            NewE->Remove_Question(newq->Question_number);
            Current_User->logoutRequested = true;
            return false;
        }
        try
        {
            float grade = stof(neg_grade_str);
            grade = round(grade * 100) / 100;
            newq->set_negative_grade(grade);
            break;
        }
        catch (...)
        {
            cout << "Invalid input. Please enter a valid number with 2 decimal places (e.g., 0.25)." << endl;
        }
    }
    return true;
}

bool handle_long_answer_question(Master::Exam::Question *newq, Info *Current_User, Master::Exam *NewE)
{
    newq->set_type_long();
    cout << "Please enter the question text" << endl
         << "Your input: ";
    string tmp_q;
    getline(cin, tmp_q);
    if (tmp_q == "logout")
    {
        NewE->Remove_Question(newq->Question_number);
        Current_User->logoutRequested = true;
        return false;
    }
    newq->setQuestion_text_and_answer(tmp_q, 0);

    cout << "Enter the correct answer" << endl
         << "Your input: ";
    string tmp_answer;
    getline(cin, tmp_answer);
    if (tmp_answer == "logout")
    {
        NewE->Remove_Question(newq->Question_number);
        Current_User->logoutRequested = true;
        return false;
    }
    if (tmp_answer.empty())
    {
        cout << "Answer cannot be empty. Using default 'Sample Answer'" << endl;
        tmp_answer = "Sample Answer";
    }
    newq->set_long_answer(tmp_answer);

    float pos_grade = 0;
    while (true)
    {
        cout << "Enter positive grade (with exactly 2 decimal places more would not be considered): ";
        string pos_grade_str;
        getline(cin, pos_grade_str);
        if (pos_grade_str == "logout")
        {
            NewE->Remove_Question(newq->Question_number);
            Current_User->logoutRequested = true;
            return false;
        }
        try
        {
            float grade = stof(pos_grade_str);
            grade = round(grade * 100) / 100;
            if (grade < 0)
            {
                cout << "Grade cannot be negative. Please try again." << endl;
                continue;
            }
            newq->set_positive_grade(grade);
            break;
        }
        catch (...)
        {
            cout << "Invalid input. Please enter a valid number with 2 decimal places (e.g., 5.00)." << endl;
        }
    }
    return true;
}
bool add_question(Master::Exam *NewE, Info *Current_User)
{
    Master::Exam::Question *newq = NewE->AddQuestion();
    if (!newq)
    {
        cout << "Failed to add question due to internal error" << endl;
        return false;
    }

    cout << "Please enter the question type:" << endl
         << "|1-four option" << endl
         << "|2-short answer'" << endl
         << "|3-long answer'" << endl
         << "Your input: ";
    string type_input;
    getline(cin, type_input);

    if (type_input == "logout")
    {
        NewE->Remove_Question(newq->Question_number);
        Current_User->logoutRequested = true;
        return false;
    }
    else if (type_input == "four option")
    {
        if (!handle_four_option_question(newq, Current_User, NewE))
        {
            return false;
        }
    }
    else if (type_input == "short answer")
    {
        if (!handle_short_answer_question(newq, Current_User, NewE))
        {
            return false;
        }
    }
    else if (type_input == "long answer")
    {
        if (!handle_long_answer_question(newq, Current_User, NewE))
        {
            return false;
        }
    }
    else
    {
        cout << "Invalid question type. Question not added." << endl;
        NewE->Remove_Question(newq->Question_number);
        return false;
    }

    Master::Exam::Question *tmp = NewE->q_head->next;
    while (tmp != NewE->q_tail)
    {
        if (tmp == newq)
        {
            cout << "Question added successfully, the question number is " << newq->Question_number << endl;
            return true;
        }
        tmp = tmp->next;
    }
    return false;
}

void remove_question(Master::Exam *NewE, Info *Current_User)
{
    cout << "Please choose the number of the question to remove (or 'logout'):" << endl;
    Master::Exam::Question *currentq = NewE->q_head->next;
    if (currentq == NewE->q_tail)
    {
        cout << "No questions to remove" << endl;
        return;
    }
    while (currentq != NewE->q_tail)
    {
        cout << currentq->Question_number << endl;
        currentq = currentq->next;
    }

    string remove_tmp;
    getline(cin, remove_tmp);
    if (remove_tmp == "logout")
    {
        handle_logout(Current_User);
        return;
    }

    try
    {
        int removetmp = stoi(remove_tmp);
        if (NewE->Remove_Question(removetmp))
        {
            cout << "Question removed successfully" << endl;
        }
    }
    catch (...)
    {
        cout << "Invalid input. No question removed." << endl;
    }
}

void manage_questions(Master::Exam *NewE, Info *Current_User, bool &examCompleted)
{
    while (true)
    {
        cout << "Options:" << endl;
        cout << "|1-Enter 'add' to add a question" << endl
             << "|2-Enter 'remove' to remove a question" << endl
             << "|3-Enter 'Finish exam creation' to finish" << endl
             << "Your input: ";
        string q_input;
        getline(cin, q_input);

        if (q_input == "logout")
        {
            examCompleted = false;
            Current_User->logoutRequested = true;
            return;
        }
        else if (q_input == "add")
        {
            if (!add_question(NewE, Current_User))
            {
                if (Current_User->logoutRequested)
                {
                    examCompleted = false;
                    return;
                }
            }
        }
        else if (q_input == "remove")
        {
            remove_question(NewE, Current_User);
            if (Current_User->logoutRequested)
            {
                examCompleted = false;
                return;
            }
        }
        else if (q_input == "Finish exam creation")
        {
            if (NewE->q_head->next == NewE->q_tail)
            {
                cout << "Exam must have at least one question to be completed." << endl;
            }
            else
            {
                examCompleted = true;
                return;
            }
        }
        else
        {
            cout << "Invalid input. Please enter 'add', 'remove', 'Finish exam creation', or 'logout'" << endl;
        }
    }
}

void handle_create_exam(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    cout << "=================*Exam Creation Panel*=================" << endl;
    if (!check_master_privileges(Current_User))
        return;

    Master::Exam *NewE = initialize_exam(Current_User);
    if (!NewE)
        return;

    bool examCompleted = false;
    manage_questions(NewE, Current_User, examCompleted);

    if (Current_User->logoutRequested)
    {
        if (Current_User->master_data)
        {
            if (Current_User->master_data->exam_head == NewE)
            {
                Current_User->master_data->exam_head = NewE->next;
                if (!Current_User->master_data->exam_head)
                {
                    Current_User->master_data->exam_tail = nullptr;
                }
            }
            else
            {
                Master::Exam *prev = Current_User->master_data->exam_head;
                while (prev && prev->next != NewE)
                {
                    prev = prev->next;
                }
                if (prev)
                {
                    prev->next = NewE->next;
                    if (NewE == Current_User->master_data->exam_tail)
                    {
                        Current_User->master_data->exam_tail = prev;
                    }
                }
            }
        }
        delete NewE;
        handle_logout(Current_User);
        Current_User->logoutRequested = false;
        return;
    }
    else if (examCompleted && NewE->q_head->next != NewE->q_tail)
    {
        AIinfo.saveToFile("academy_data.txt");
        cout << "Exam saved successfully!" << endl;
    }
    else
    {
        if (Current_User->master_data)
        {
            if (Current_User->master_data->exam_head == NewE)
            {
                Current_User->master_data->exam_head = NewE->next;
                if (!Current_User->master_data->exam_head)
                {
                    Current_User->master_data->exam_tail = nullptr;
                }
            }
            else
            {
                Master::Exam *prev = Current_User->master_data->exam_head;
                while (prev && prev->next != NewE)
                {
                    prev = prev->next;
                }
                if (prev)
                {
                    prev->next = NewE->next;
                    if (NewE == Current_User->master_data->exam_tail)
                    {
                        Current_User->master_data->exam_tail = prev;
                    }
                }
            }
        }
        delete NewE;
        cout << "Exam creation cancelled or incomplete." << endl;
    }
    cout << CHOOSE_NEXT_COMMAND << endl;
}

void display_exam_list(Master::Exam *exam_head)
{
    cout << "Please enter the code of the exam you want to view from the list below" << endl;
    Master::Exam *tmp_exam = exam_head;
    while (tmp_exam)
    {
        cout << "----------------" << endl;
        cout << "Exam code: ";
        cout << tmp_exam->Get_Exam_code();
        cout << endl;
        tmp_exam = tmp_exam->next;
    }
}

void view_specific_exam(Master::Exam *exam_head, const string &exam_input, Info *Current_User)
{
    Master::Exam *tmp_exam = exam_head;
    while (tmp_exam)
    {
        if (exam_input == tmp_exam->Get_Exam_code())
        {
            cout << "=========================" << endl;
            cout << "Exam name: ";
            tmp_exam->view_Exam_Name();
            cout << endl;
            cout << "Exam code: " << tmp_exam->Get_Exam_code() << endl;
            tmp_exam->view_Exam_Questions();
            cout << "Please enter an exam name or 'logout' or 'Finish viewing exams'" << endl;
            return;
        }
        tmp_exam = tmp_exam->next;
    }
    cout << "Invalid input, Please enter the correct exam name or 'logout' or 'Finish viewing exams'" << endl;
}

void handle_view_exams(Info *Current_User)
{
    cout << "=================*Exam View Panel*===================" << endl;
    if (!check_master_privileges(Current_User))
        return;
    if (!Current_User->master_data->exam_head)
    {
        cout << "Error, You have not created any exam" << endl;
        return;
    }
    display_exam_list(Current_User->master_data->exam_head);
    while (true)
    {
        string exam_input;
        getline(cin, exam_input);
        if (exam_input == "logout")
        {
            handle_logout(Current_User);
            return;
        }
        if (exam_input == "Finish viewing exams")
        {
            cout << "Please choose your next command:" << endl
                 << "|1-'create exam'" << endl
                 << "|2-'view exam'" << endl
                 << "|3-'logout'" << endl
                 << "Your input: ";
            return;
        }
        view_specific_exam(Current_User->master_data->exam_head, exam_input, Current_User);
    }
}

void handle_AddExam(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    cout << "==================*Add Exam Panel*===================" << endl;
    if (!Current_User || !Current_User->student_data || !Current_User->student_data->check_loggedin())
    {
        cout << "Error, You must be logged in as a student to add an exam" << endl;
        return;
    }
    cout << "Please enter the code of the exam you want to add" << endl
         << "Enter 'back' to exit this section" << endl;
    string add_examcode_tmp;
    while (true)
    {
        getline(cin, add_examcode_tmp);
        if (add_examcode_tmp == "logout")
        {
            handle_logout(Current_User);
            return;
        }
        if (add_examcode_tmp == "back")
        {
            cout << CHOOSE_NEXT_COMMAND << endl;
            return;
        }
        Student::Exam_S *tmp_exam_student = Current_User->student_data->exam_s_head;
        bool alreadyAdded = false;
        while (tmp_exam_student)
        {
            if (add_examcode_tmp == tmp_exam_student->Get_Exam_S_code())
            {
                alreadyAdded = true;
                break;
            }
            tmp_exam_student = tmp_exam_student->next;
        }
        if (alreadyAdded)
        {
            cout << "Exam is already added" << endl
                 << CHOOSE_NEXT_COMMAND << endl;
            return;
        }
        Master::Exam *tmp_exam = AIinfo.SEARCH_MASTER_Exam_Code(add_examcode_tmp);
        if (!tmp_exam)
        {
            cout << "Error, No exam exists with the code given..." << endl
                 << "Please input a valid exam code" << endl;
            continue;
        }
        Student::Exam_S *tmp_exam_s = new Student::Exam_S();
        if (!tmp_exam_s)
        {
            cout << "Error: Failed to create exam" << endl;
            return;
        }
        tmp_exam_s->set_Exam_S_Name(tmp_exam->get_Exam_Name());
        tmp_exam_s->set_Exam_S_code(tmp_exam->Get_Exam_code());
        tmp_exam_s->next = Current_User->student_data->exam_s_head;
        Current_User->student_data->exam_s_head = tmp_exam_s;

        AIinfo.saveToFile("academy_data.txt");
        cout << "Exam added successfully" << endl
             << CHOOSE_NEXT_COMMAND << endl;
        return;
    }
}
void handle_viewExams_Added(Info *Current_User)
{
    cout << "==================*View Added Exams Panel*===================" << endl;
    if (!Current_User || !Current_User->student_data || !Current_User->student_data->check_loggedin())
    {
        cout << "Error, You must be logged in as a student to view exams" << endl;
        return;
    }
    Current_User->student_data->view_Exams();
}

bool check_student_privileges(Info *Current_User)
{
    if (!Current_User || !Current_User->student_data || !Current_User->student_data->check_loggedin())
    {
        cout << "Error, You must be logged in as a student to participate in an exam" << endl;
        return false;
    }
    return true;
}

Student::Exam_S *find_exam_to_participate(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    cout << "Please enter the code of the exam to participate in" << endl
         << "Enter 'back' to exit this section" << endl;
    string participate_examcode_tmp;
    while (true)
    {
        getline(cin, participate_examcode_tmp);
        if (participate_examcode_tmp == "logout")
        {
            handle_logout(Current_User);
            return nullptr;
        }
        if (participate_examcode_tmp == "back")
        {
            cout << CHOOSE_NEXT_COMMAND << endl;
            return nullptr;
        }
        Student::Exam_S *tmp_exam_s_participate = Current_User->student_data->exam_s_head;
        while (tmp_exam_s_participate)
        {
            if (tmp_exam_s_participate->Get_Exam_S_code() == participate_examcode_tmp)
                return tmp_exam_s_participate;
            tmp_exam_s_participate = tmp_exam_s_participate->next;
        }
        cout << "No exams are added with the entered code, Please try again" << endl;
    }
}

bool confirm_exam_start(Student::Exam_S *exam)
{
    cout << "Exam found" << endl
         << "Exam name: " << exam->Get_Exam_S_Name() << endl
         << "Begin exam? ('Yes' or 'No')" << endl;
    string exam_begin;
    while (true)
    {
        getline(cin, exam_begin);
        if (exam_begin == "logout")
            return false;
        if (exam_begin == "No")
        {
            cout << CHOOSE_NEXT_COMMAND << endl;
            return false;
        }
        if (exam_begin == "Yes")
            return true;
        cout << "Invalid input, Please try again (Yes/No)" << endl;
    }
}

void conduct_exam(Academy_ILIA_Info &AIinfo, Info *Current_User, Student::Exam_S *exam_s, const string &exam_code)
{
    cout << fixed << setprecision(2);
    Master::Exam *tmp_exam_begin = AIinfo.SEARCH_MASTER_Exam_Code(exam_code);
    if (!tmp_exam_begin)
    {
        cout << "Error: Exam not found" << endl;
        return;
    }

    int question_numbers = 0;
    float max_grade = 0;
    Master::Exam::Question *q_tmp = tmp_exam_begin->q_head->next;
    while (q_tmp != tmp_exam_begin->q_tail)
    {
        question_numbers++;
        max_grade += q_tmp->get_positive_grade();
        q_tmp = q_tmp->next;
    }

    string *temp_answers = new string[question_numbers]();
    float current_grade = 0;
    q_tmp = tmp_exam_begin->q_head->next;
    int current_q_idx = 0;

    cout << "Exam ends when you enter 'finish'" << endl
         << "Exam " << exam_s->Get_Exam_S_Name() << " starts..." << endl;

    while (q_tmp != tmp_exam_begin->q_tail)
    {
        cout << "\nQuestion " << q_tmp->Question_number << " of " << question_numbers << ": ";
        q_tmp->view_Question_text();
        cout << "?" << endl;
        bool longs = false;
        string student_answer;
        if (q_tmp->get_type_4option())
        {
            q_tmp->view_4option();
            cout << "Enter the correct answer or 'next', 'back', 'logout', or 'finish': ";
        }
        else if (q_tmp->get_type_short())
        {
            cout << "Answer (float number OR single word, no spaces, or 'next', 'back', 'logout', 'finish'): ";
        }
        else
        {
            cout << "Answer ('next', 'back', 'logout', or answer or 'finish'): ";
            longs = true;
            cout << "You can see this questions,s grade when the exam is marked" << endl;
        }
        getline(cin, student_answer);

        if (student_answer == "logout" || student_answer == "finish")
        {
            for (int i = 0; i < question_numbers; i++)
            {
                Master::Exam::Question *q = tmp_exam_begin->q_head->next;
                for (int j = 0; j < i; j++)
                    q = q->next;
                if (!temp_answers[i].empty())
                {
                    if (q->get_type_4option())
                    {
                        try
                        {
                            if (temp_answers[i] == q->get_4option_answer())
                            {
                                current_grade += q->get_positive_grade();
                                exam_s->add_q_to_the_list(q, 1);
                            }
                            else
                            {
                                current_grade -= q->get_negative_grade();
                                exam_s->add_q_to_the_list(q, 0);
                            }
                        }
                        catch (...)
                        {
                        }
                    }
                    else if (q->get_type_short())
                    {
                        if (temp_answers[i] == q->get_short_answer())
                        {
                            current_grade += q->get_positive_grade();
                            exam_s->add_q_to_the_list(q, 1);
                        }
                        else
                        {
                            current_grade -= q->get_negative_grade();
                            exam_s->add_q_to_the_list(q, 0);
                        }
                    }
                    else if (q->get_type_long())
                    {

                        exam_s->add_q_to_the_list(q, 3);
                    }
                }
            }
            float final_grade = (max_grade > 0) ? (current_grade) : 0;
            exam_s->set_Exam_S_grade(final_grade);
            AIinfo.saveToFile("academy_data.txt");
            tmp_exam_begin->save_sorted_report_grade(final_grade, Current_User->student_data->get_LAST_NAME());
            cout << fixed << setprecision(2);
            cout << "You got the grade: " << exam_s->Get_Exam_S_grade() << endl;
            if (longs == true)
            {
                cout << "You can see your final grade when the exam is marked" << endl;
            }
            if (student_answer == "logout")
            {
                delete[] temp_answers;
                handle_logout(Current_User);
                return;
            }
            cout << CHOOSE_NEXT_COMMAND << endl;
            delete[] temp_answers;
            return;
        }

        if (student_answer == "next" && q_tmp->next != tmp_exam_begin->q_tail)
        {
            q_tmp = q_tmp->next;
            current_q_idx++;
            continue;
        }
        if (student_answer == "back" && q_tmp->prev != tmp_exam_begin->q_head)
        {
            q_tmp = q_tmp->prev;
            current_q_idx--;
            continue;
        }
        if (student_answer == "next" || student_answer == "back")
        {
            cout << (student_answer == "next" ? "This is the last question" : "This is the first question") << endl;
            continue;
        }

        if (q_tmp->get_type_4option())
        {
            temp_answers[current_q_idx] = student_answer;
            q_tmp->addStudentAnswer(
                Current_User->student_data->get_ID(),
                student_answer,
                Current_User->student_data->get_LAST_NAME());
        }
        else if (q_tmp->get_type_short())
        {
            if (!isValidFloat(student_answer) && !isSingleWord(student_answer))
            {
                cout << "Invalid answer. Enter a float (e.g., 3.14) or a single word (e.g., yes), no spaces: ";
                continue;
            }
            temp_answers[current_q_idx] = student_answer;
            q_tmp->addStudentAnswer(
                Current_User->student_data->get_ID(),
                student_answer,
                Current_User->student_data->get_LAST_NAME());
        }
        else if (q_tmp->get_type_long())
        {
            temp_answers[current_q_idx] = student_answer;
            q_tmp->addStudentAnswer(
                Current_User->student_data->get_ID(),
                student_answer,
                Current_User->student_data->get_LAST_NAME());
        }

        cout << "\nAnswers saved so far:" << endl;
        Master::Exam::Question *display_q = tmp_exam_begin->q_head->next;
        for (int i = 0; i < question_numbers && display_q != tmp_exam_begin->q_tail; i++)
        {
            cout << "Question " << display_q->Question_number << ": ";
            if (!temp_answers[i].empty())
            {
                if (display_q->get_type_4option())
                {

                    cout << temp_answers[i];
                }
                else if (display_q->get_type_long())
                {
                    string preview = temp_answers[i].substr(0, 30);
                    if (temp_answers[i].length() > 30)
                        preview += "...";
                    cout << preview;
                }
                else
                {
                    cout << temp_answers[i];
                }
            }
            else
            {
                cout << "Not answered yet";
            }
            cout << endl;
            display_q = display_q->next;
        }

        if (q_tmp->next != tmp_exam_begin->q_tail)
        {
            q_tmp = q_tmp->next;
            current_q_idx++;
        }
    }
    for (int i = 0; i < question_numbers; i++)
    {
        Master::Exam::Question *q = tmp_exam_begin->q_head->next;
        for (int j = 0; j < i; j++)
            q = q->next;
        if (!temp_answers[i].empty())
        {
            if (q->get_type_4option())
            {
                try
                {
                    int ans = stoi(temp_answers[i]);
                    if (q->get_option_num_x(ans) == q->get_4option_answer())
                        current_grade += q->get_positive_grade();
                    else
                        current_grade -= q->get_negative_grade();
                }
                catch (...)
                {
                }
            }
            else if (q->get_type_short())
            {
                if (temp_answers[i] == q->get_short_answer())
                    current_grade += q->get_positive_grade();
                else
                    current_grade -= q->get_negative_grade();
            }
            else if (q->get_type_long())
            {
                cout << "This question will be marked by the teacher" << endl;
                q->addStudentAnswer(
                    Current_User->student_data->get_ID(),
                    temp_answers[current_q_idx],
                    Current_User->student_data->get_LAST_NAME());
                exam_s->add_q_to_the_list(q_tmp, 3);
            }
        }
    }

    float final_grade = (max_grade > 0) ? (current_grade) : 0;
    exam_s->set_Exam_S_grade(final_grade);
    cout << "Exam completed. You got the grade: " << exam_s->Get_Exam_S_grade() << endl;
    cout << CHOOSE_NEXT_COMMAND << endl;
    delete[] temp_answers;
}

void handle_participate_exam(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    cout << "==================*Exam Participation Panel*===================" << endl;
    if (!check_student_privileges(Current_User))
        return;

    Student::Exam_S *exam_s = find_exam_to_participate(AIinfo, Current_User);
    if (!exam_s)
        return;

    if (exam_s->Get_Exam_S_grade() != -1)
    {
        cout << "You have already participated in this exam. Your grade is: " << exam_s->Get_Exam_S_grade() << endl;
        cout << CHOOSE_NEXT_COMMAND << endl;
        return;
    }

    if (!confirm_exam_start(exam_s))
        return;

    conduct_exam(AIinfo, Current_User, exam_s, exam_s->Get_Exam_S_code());
}
void handle_check(Info *Current_User, Master::Exam *tmp_exam, Academy_ILIA_Info &AIinfo)
{
    cout << fixed << setprecision(2);

    Master::Exam::Question *current_q = tmp_exam->q_head->next;
    while (current_q && current_q != tmp_exam->q_tail)
    {
        if (current_q->get_type_long())
        {
            cout << "\n=== Grading Long Answer Question ===" << endl;
            cout << "Question: " << current_q->get_question_text() << endl;
            cout << "Model answer: " << current_q->get_long_answer() << endl;
            cout << "Maximum grade: " << current_q->get_positive_grade() << endl;

            auto &answers = current_q->getStudentAnswers();
            if (answers.empty())
            {
                cout << "No students have answered this question yet." << endl;
                current_q = current_q->next;
                continue;
            }

            while (true)
            {
                cout << "\nStudent Answers:" << endl;
                for (size_t i = 0; i < answers.size(); i++)
                {
                    answers[i].grade = round(answers[i].grade  * 100) / 100;
                    cout << "[" << i + 1 << "] Student: " << answers[i].studentName
                         << " (ID: " << answers[i].studentId << ")" << endl;
                    cout << "Answer: " << answers[i].answer << endl;
                    cout << "Current Grade: " << (answers[i].graded ? to_string(answers[i].grade) : "Not graded") << endl;
                    cout << "---------------------" << endl;
                }

                cout << "\nOptions:" << endl;
                cout << "1. Enter student number to grade (1-" << answers.size() << ")" << endl;
                cout << "2. Enter 'next' for next question" << endl;
                cout << "3. Enter 'return' to go back" << endl;
                cout << "Your choice: ";

                string input;
                getline(cin, input);

                if (input == "return")
                {
                    return;
                }
                else if (input == "next")
                {
                    break;
                }
                else if (input == "logout")
                {
                    handle_logout(Current_User);
                    return;
                }

                try
                {
                    size_t answerNum = stoul(input);
                    if (answerNum < 1 || answerNum > answers.size())
                    {
                        cout << "Invalid number. Please enter between 1 and " << answers.size() << endl;
                        continue;
                    }

                    cout << fixed << setprecision(2);
                    auto &answer = answers[answerNum - 1];
                    answer.grade = round(answer.grade  * 100) / 100;
                    cout << "\nGrading answer for: " << answer.studentName << endl;
                    cout << "Answer: " << answer.answer << endl;
                    cout << "Current grade: " << (answer.graded ? to_string(answer.grade) : "Not graded") << endl;
                    cout << "Enter new grade (0-" << current_q->get_positive_grade() << "): ";

                    string gradeInput;
                    getline(cin, gradeInput);

                    try
                    {
                        float new_grade = stof(gradeInput);
                        if (new_grade < 0 || new_grade > current_q->get_positive_grade())
                        {
                            cout << "Grade must be between 0 and " << current_q->get_positive_grade() << endl;
                            continue;
                        }
                        current_q->gradeStudentAnswer(answer.studentId, new_grade);
                        float total_grade = 0;
                        float max_grade = 0;

                        Master::Exam::Question *q = tmp_exam->q_head->next;
                        while (q != tmp_exam->q_tail)
                        {
                            max_grade += q->get_positive_grade();
                            auto &sa = q->getStudentAnswers();
                            for (auto &a : sa)
                            {
                                if (a.studentId == answer.studentId)
                                {
                                    if (a.graded)
                                    {
                                        total_grade += a.grade;
                                    }
                                    else if (q->get_type_4option())
                                    {
                                        if (a.answer == q->get_4option_answer())
                                        {
                                            total_grade += q->get_positive_grade();
                                        }
                                        else
                                        {
                                            total_grade -= q->get_negative_grade();
                                        }
                                    }
                                    else if (q->get_type_short())
                                    {
                                        if (a.answer == q->get_short_answer())
                                        {
                                            total_grade += q->get_positive_grade();
                                        }
                                        else
                                        {
                                            total_grade -= q->get_negative_grade();
                                        }
                                    }
                                }
                            }
                            q = q->next;
                        }
                        Student *student = AIinfo.SEARCH_STUDENT_ID(answer.studentId);
                        if (student)
                        {
                            Student::Exam_S *studentExam = student->exam_s_head;
                            while (studentExam && studentExam->Get_Exam_S_code() != tmp_exam->Get_Exam_code())
                            {
                                studentExam = studentExam->next;
                            }

                            if (studentExam)
                            {
                                studentExam->set_Exam_S_grade(total_grade);
                                bool found = false;
                                for (size_t i = 0; i < tmp_exam->get_report_name_size(); i++)
                                {
                                    if (tmp_exam->get_report_name_at(i) == answer.studentName)
                                    {
                                        tmp_exam->set_report_grade_at(i, total_grade);
                                        found = true;
                                        break;
                                    }
                                }
                                if (!found)
                                {
                                    tmp_exam->save_sorted_report_grade(total_grade, answer.studentName);
                                }
                            }
                        }

                        AIinfo.saveToFile("academy_data.txt");
                        cout << "Grade updated successfully to " << new_grade << endl;
                    }
                    catch (...)
                    {
                        cout << "Invalid grade input. Please enter a valid number." << endl;
                    }
                }
                catch (...)
                {
                    cout << "Invalid input. Please enter a number, 'next', or 'return'" << endl;
                }
            }
        }
        current_q = current_q->next;
    }
    cout << "No more long answer questions to grade." << endl;
}

void handle_get_exam_report(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    cout << "==================*Exam Report Panel*===================" << endl;
    if (!Current_User || !Current_User->master_data || !Current_User->master_data->check_loggedin())
    {
        cout << "Error: You must be logged in as a Master to view exam reports" << endl;
        cout << CHOOSE_NEXT_COMMAND << endl;
        return;
    }

    cout << "Please enter the exam code, or enter 'return' to go back" << endl;
    string tmp_exam_code;
    while (getline(cin, tmp_exam_code))
    {
        if (tmp_exam_code == "return")
        {
            cout << CHOOSE_NEXT_COMMAND << endl;
            return;
        }
        else if (tmp_exam_code == "logout")
        {
            handle_logout(Current_User);
            return;
        }

        Master::Exam *tmp_exam = AIinfo.SEARCH_MASTER_Exam_Code(tmp_exam_code);
        if (tmp_exam == nullptr)
        {
            cout << "Invalid exam code. Please try again." << endl;
            continue;
        }

        cout << "If you want to check the students answers on long answer questions enter 'check' and if you want to get the report enter 'report'" << endl;
        string check_or_report;
        getline(cin, check_or_report);
        bool check = false;
        while (1)
        {
            if (check_or_report == "check")
            {
                check = true;
                handle_check(Current_User, tmp_exam, AIinfo);
                break;
            }
            else if (check_or_report == "report")
            {
                break;
            }
            else if (check_or_report == "logout")
            {
                handle_logout(Current_User);
                return;
            }
            else
            {
                cout << "Invalid input,Please try again" << endl;
            }
            getline(cin, check_or_report);
        }

        if (check == true)
        {
            return;
        }

        if (tmp_exam)
        {
            tmp_exam->show_report();
            cout << "\nIf you want to get more exam reports, enter their code, or enter 'return'" << endl;
        }
    }
}

void handle_get_exam_report_card(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    cout << "==================*Exam Report Card Panel*===================" << endl;
    if (!Current_User || !Current_User->student_data || !Current_User->student_data->check_loggedin())
    {
        cout << "Error: You must be logged in as a Student to view exam report cards" << endl;
        cout << CHOOSE_NEXT_COMMAND << endl;
        return;
    }

    cout << "Please enter the exam code, or enter 'return' to go back" << endl;
    string tmp_exam_code;
    while (getline(cin, tmp_exam_code))
    {
        if (tmp_exam_code == "return")
        {
            cout << CHOOSE_NEXT_COMMAND << endl;
            return;
        }
        else if (tmp_exam_code == "logout")
        {
            handle_logout(Current_User);
            return;
        }

        Student::Exam_S *tmp_exam_s = Current_User->student_data->exam_s_head;
        while (tmp_exam_s && tmp_exam_s->Get_Exam_S_code() != tmp_exam_code)
        {
            tmp_exam_s = tmp_exam_s->next;
        }

        if (tmp_exam_s)
        {
            string exam_code = tmp_exam_s->Get_Exam_S_code();
            Master::Exam *tmp_exam = AIinfo.SEARCH_MASTER_Exam_Code(exam_code);
            if (tmp_exam)
            {
                string name = Current_User->student_data->get_LAST_NAME();
                tmp_exam->give_min_max_rank(name);
                cout << "\nIf you want to get more exam report cards, enter their code, or enter 'return'" << endl;
            }
            else
            {
                cout << "Error: Corresponding master exam not found." << endl;
            }
        }
        else
        {
            cout << "Invalid exam code or exam not added. Please try again." << endl;
        }
    }
}
void introduction()
{
    cout << "===============*Main Menu*=================" << endl;
    cout << "|         Welcome to Academy ILIA         |" << endl
         << "===========================================" << endl
         << endl
         << "Please choose one of the commands below" << endl
         << "|1-Enter 'login' to login to your account" << endl
         << "|2-Enter 'signup' to create a new account" << endl
         << "|3-Enter 'exit' to exit the program      " << endl
         << "Your input: ";
}
void show_student_options()
{

    cout << "Student Options:" << endl
         << "|1-add exam" << endl
         << "|2-view exams added" << endl
         << "|3-participate in an exam" << endl
         << "|4-get exam report card" << endl
         << "Your input: ";
}

void show_master_options()
{
    cout << "Master Options:" << endl
         << "|1-create exam" << "|2-view exam" << "|3-logout" << endl
         << "|4-get exam report" << endl
         << "Your input: ";
}

void show_options()
{

    cout << "Invalid command!" << endl
         << "Options:" << endl
         << "|1-login" << endl
         << "|2-signup" << endl
         << "|3-exit" << endl
         << "Your input: ";
}
