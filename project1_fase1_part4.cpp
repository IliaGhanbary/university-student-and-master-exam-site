#include <iostream>
#include <string>
using namespace std;

#define CHOOSE_NEXT_COMMAND "Please choose your next command"
// isvalid function for cheking the validation of the inputs
int isValidID(string &input)
{
    if (input == "logout")
        return 1;
    for (char ch : input)
        if (ch < '0' || ch > '9')
            return 0;
    return 1;
}
// abstract university class for detemining the principles for child classes(master and student)
class University
{
protected:
    string NAME;
    string LAST_NAME;
    string ID;
    string PASSWORD;

public:
    virtual ~University() {}
    virtual void set_NAME(string N) = 0;
    virtual void set_LAST_NAME(string LN) = 0;
    virtual void set_ID(string id) = 0;
    virtual void set_PASSWORD(string PW) = 0;
    virtual string get_NAME() = 0;
    virtual string get_LAST_NAME() = 0;
    virtual string get_ID() = 0;
    virtual string get_PASSWORD() = 0;
};
// master,object class and it's nested classes(exam and question)
class Master : public University
{
private:
    int loggedin;
    string *COURSE_COURSES;
    int course_count;

public:
    Master();
    Master(Master &other);
    Master &operator=(Master &other);
    ~Master();
    void set_COURSE_COURSES_AMOUNT(int i);
    void set_course_number_i(string Ci, int number_i);
    int get_course_count();
    string get_course(int i);
    int check_loggedin();
    void save_loggedin();
    void unsave_loggedin();
    void set_NAME(string N);
    void set_LAST_NAME(string LN);
    void set_ID(string id);
    void set_PASSWORD(string PW);
    string get_NAME();
    string get_LAST_NAME();
    string get_ID();
    string get_PASSWORD();

    class Exam
    {
    private:
        string exam_name;
        string exam_code;
        static int exam_counter;
        Master *parent;

    public:
        class Question
        {
        private:
            string Question_text;
            float Answer;

        public:
            Question *next;
            Question *prev;
            int Question_number;
            void setQuestion_text_and_answer(string QT, float A);
            float Get_Question_Answer();
            void view_Question_text();
            void view_Question_Answer();
            Question();
            ~Question();
        };
        Question *q_head;
        Question *q_tail;

        Exam(Master *p);
        ~Exam();
        Exam *next;
        string get_Exam_Name();
        void view_Exam_Name();
        void view_Exam_Questions();
        void setExamName(string EN);
        void GenerateExamCode();
        string Get_Exam_code();
        Question *AddQuestion();
        void Remove_Question(int idx);
    };
    Exam *exam_head;
    Exam *exam_tail;
    Exam *Create_Exam();
};
// master class methods implementations
int Master::Exam::exam_counter = 0;

Master::Master() : COURSE_COURSES(nullptr), course_count(0), exam_head(nullptr), exam_tail(nullptr), loggedin(0) {}

Master::Master(Master &other) : University(), loggedin(other.loggedin), course_count(other.course_count),
                                exam_head(nullptr), exam_tail(nullptr), COURSE_COURSES(nullptr)
{
    NAME = other.NAME;
    LAST_NAME = other.LAST_NAME;
    ID = other.ID;
    PASSWORD = other.PASSWORD;
    if (course_count > 0)
    {
        COURSE_COURSES = new string[course_count];
        for (int i = 0; i < course_count; i++)
        {
            COURSE_COURSES[i] = other.COURSE_COURSES[i];
        }
    }
}

Master &Master::operator=(Master &other)
{
    if (this != &other)
    {
        delete[] COURSE_COURSES;
        Exam *current = exam_head;
        while (current)
        {
            Exam *next = current->next;
            delete current;
            current = next;
        }
        NAME = other.NAME;
        LAST_NAME = other.LAST_NAME;
        ID = other.ID;
        PASSWORD = other.PASSWORD;
        loggedin = other.loggedin;
        course_count = other.course_count;
        COURSE_COURSES = nullptr;
        exam_head = nullptr;
        exam_tail = nullptr;
        if (course_count > 0)
        {
            COURSE_COURSES = new string[course_count];
            for (int i = 0; i < course_count; i++)
            {
                COURSE_COURSES[i] = other.COURSE_COURSES[i];
            }
        }
    }
    return *this;
}

Master::~Master()
{
    delete[] COURSE_COURSES;
    Exam *current = exam_head;
    while (current)
    {
        Exam *next = current->next;
        delete current;
        current = next;
    }
}

void Master::set_COURSE_COURSES_AMOUNT(int i)
{
    if (i >= 0)
    {
        delete[] COURSE_COURSES;
        COURSE_COURSES = new string[i];
        course_count = i;
    }
}

void Master::set_course_number_i(string Ci, int number_i)
{
    if (number_i >= 0 && number_i < course_count)
        COURSE_COURSES[number_i] = Ci;
}

int Master::get_course_count() { return course_count; }
string Master::get_course(int i)
{
    if (i >= 0 && i < course_count)
        return COURSE_COURSES[i];
    return "";
}
// inline format for optimizing while having small functions
inline void Master::set_NAME(string N) { NAME = N; }
inline void Master::set_LAST_NAME(string LN) { LAST_NAME = LN; }
inline void Master::set_ID(string id) { ID = id; }
inline void Master::set_PASSWORD(string PW) { PASSWORD = PW; }
inline string Master::get_NAME() { return NAME; }
inline string Master::get_LAST_NAME() { return LAST_NAME; }
inline string Master::get_ID() { return ID; }
inline string Master::get_PASSWORD() { return PASSWORD; }
inline int Master::check_loggedin() { return loggedin; }
inline void Master::save_loggedin() { loggedin = 1; }
inline void Master::unsave_loggedin() { loggedin = 0; }

inline void Master::Exam::setExamName(string EN) { exam_name = EN; }
void Master::Exam::GenerateExamCode()
{
    exam_counter++;
    exam_code = "EXAM-" + parent->get_ID() + "-" + to_string(exam_counter);
}

inline Master::Exam::Question::Question() : next(nullptr), prev(nullptr), Question_number(0), Answer(0.0) {}
inline Master::Exam::Question::~Question() {}

Master::Exam::Exam(Master *p) : next(nullptr), q_head(nullptr), q_tail(nullptr), parent(p)
{
    q_head = new Question();
    q_tail = new Question();
    q_head->next = q_tail;
    q_tail->prev = q_head;
}

Master::Exam::~Exam()
{
    Question *current = q_head;
    while (current)
    {
        Question *next = current->next;
        delete current;
        current = next;
    }
}

inline string Master::Exam::Get_Exam_code()
{
    return exam_code;
}

inline string Master::Exam::get_Exam_Name()
{
    return exam_name;
}

inline void Master::Exam::view_Exam_Name()
{
    cout << exam_name;
}

Master::Exam::Question *Master::Exam::AddQuestion()
{
    Question *new_q = new Question();
    if (!new_q)
        return nullptr;
    new_q->next = q_tail;
    new_q->prev = q_tail->prev;
    q_tail->prev->next = new_q;
    q_tail->prev = new_q;
    new_q->Question_number = new_q->prev->Question_number + 1;
    return new_q;
}

void Master::Exam::Remove_Question(int idx)
{
    Question *tmp = q_head->next;
    while (tmp != q_tail && tmp->Question_number != idx)
    {
        tmp = tmp->next;
    }
    if (tmp == q_tail)
        return;
    tmp->prev->next = tmp->next;
    tmp->next->prev = tmp->prev;
    delete tmp;

    tmp = q_head->next;
    int num = 1;
    while (tmp != q_tail)
    {
        tmp->Question_number = num++;
        tmp = tmp->next;
    }
}

inline void Master::Exam::Question::setQuestion_text_and_answer(string QT, float A)
{
    Question_text = QT;
    Answer = A;
}

Master::Exam *Master::Create_Exam()
{
    Exam *new_exam = new Exam(this);
    if (!new_exam)
        return nullptr;
    new_exam->next = exam_head;
    exam_head = new_exam;
    if (!exam_tail)
        exam_tail = new_exam;
    return new_exam;
}

inline void Master::Exam::Question::view_Question_text()
{
    cout << Question_text;
}

inline void Master::Exam::Question::view_Question_Answer()
{
    cout << Answer;
}

void Master::Exam::view_Exam_Questions()
{
    Master::Exam::Question *tmp_q = q_head->next;
    while (tmp_q != q_tail)
    {
        cout << "Question number " << tmp_q->Question_number << ":";
        tmp_q->view_Question_text();
        cout << "?" << endl
             << "Answer:";
        tmp_q->view_Question_Answer();
        cout << endl
             << endl;
        tmp_q = tmp_q->next;
    }
}

inline float Master::Exam::Question::Get_Question_Answer()
{
    return Answer;
}
// student,object class and it's nested class(exam_s)
class Student : public University
{
private:
    string FIELD_OF_STUDY;
    int loggedin;

public:
    class Exam_S
    {
    private:
        string exam_s_name;
        string exam_s_code;
        float exam_grade;

    public:
        Exam_S();
        ~Exam_S();
        string Get_Exam_S_code();
        void set_Exam_S_code(string ESC);
        void set_Exam_S_grade(float ESG);
        float Get_Exam_S_grade();
        void set_Exam_S_Name(string EN);
        string Get_Exam_S_Name();
        Exam_S *next;
    };
    Exam_S *exam_s_head;
    void Store_Exam(Exam_S *this_exam);
    void view_Exams();

    Student();
    Student(Student &other);
    Student &operator=(Student &other);
    ~Student();
    void set_FIELD_OF_STUDY(string FOS);
    string get_FIELD_OF_STUDY();
    void set_NAME(string N);
    void set_LAST_NAME(string LN);
    void set_ID(string id);
    void set_PASSWORD(string PW);
    string get_NAME();
    string get_LAST_NAME();
    string get_ID();
    string get_PASSWORD();
    int check_loggedin();
    void save_loggedin();
    void unsave_loggedin();
};
// class methods implementations and inline format for optimizing while having small functions
inline Student::Student() : loggedin(0), exam_s_head(nullptr) {}

Student::Student(Student &other) : University(),
                                   FIELD_OF_STUDY(other.FIELD_OF_STUDY),
                                   loggedin(other.loggedin),
                                   exam_s_head(nullptr)
{
    NAME = other.NAME;
    LAST_NAME = other.LAST_NAME;
    ID = other.ID;
    PASSWORD = other.PASSWORD;
}

Student &Student::operator=(Student &other)
{
    if (this != &other)
    {
        Exam_S *current = exam_s_head;
        while (current)
        {
            Exam_S *next = current->next;
            delete current;
            current = next;
        }
        NAME = other.NAME;
        LAST_NAME = other.LAST_NAME;
        ID = other.ID;
        PASSWORD = other.PASSWORD;
        FIELD_OF_STUDY = other.FIELD_OF_STUDY;
        loggedin = other.loggedin;
        exam_s_head = nullptr;
    }
    return *this;
}

Student::~Student()
{
    Exam_S *current = exam_s_head;
    while (current)
    {
        Exam_S *next = current->next;
        delete current;
        current = next;
    }
}

inline void Student::set_FIELD_OF_STUDY(string FOS) { FIELD_OF_STUDY = FOS; }
inline string Student::get_FIELD_OF_STUDY() { return FIELD_OF_STUDY; }
inline void Student::set_NAME(string N) { NAME = N; }
inline void Student::set_LAST_NAME(string LN) { LAST_NAME = LN; }
inline void Student::set_ID(string id) { ID = id; }
inline void Student::set_PASSWORD(string PW) { PASSWORD = PW; }
inline string Student::get_NAME() { return NAME; }
inline string Student::get_LAST_NAME() { return LAST_NAME; }
inline string Student::get_ID() { return ID; }
inline string Student::get_PASSWORD() { return PASSWORD; }
inline int Student::check_loggedin() { return loggedin; }
inline void Student::save_loggedin() { loggedin = 1; }
inline void Student::unsave_loggedin() { loggedin = 0; }

inline Student::Exam_S::Exam_S() : next(nullptr), exam_grade(-1) {}
inline Student::Exam_S::~Exam_S() {}

inline string Student::Exam_S::Get_Exam_S_code()
{
    return exam_s_code;
}

inline void Student::Exam_S::set_Exam_S_code(string ESC)
{
    exam_s_code = ESC;
}

inline void Student::Exam_S::set_Exam_S_grade(float ESG)
{
    exam_grade = ESG;
}

inline float Student::Exam_S::Get_Exam_S_grade()
{
    return exam_grade;
}

inline void Student::Exam_S::set_Exam_S_Name(string EN)
{
    exam_s_name = EN;
}

inline string Student::Exam_S::Get_Exam_S_Name()
{
    return exam_s_name;
}

void Student::Store_Exam(Exam_S *this_exam)
{
    if (this_exam)
    {
        this_exam->next = exam_s_head;
        exam_s_head = this_exam;
    }
}

void Student::view_Exams()
{
    Exam_S *tmp_exam_s = exam_s_head;
    if (tmp_exam_s == nullptr)
    {
        cout << "You have not added any exams..." << endl
             << CHOOSE_NEXT_COMMAND << endl;
        return;
    }
    while (tmp_exam_s)
    {
        cout << "Exam name: " << tmp_exam_s->Get_Exam_S_Name() << endl;
        cout << "Exam code: " << tmp_exam_s->Get_Exam_S_code() << endl;
        cout << "Your grade : ";
        if (tmp_exam_s->Get_Exam_S_grade() == -1)
        {
            cout << "No grades" << endl;
        }
        else
        {
            cout << tmp_exam_s->Get_Exam_S_grade() << endl;
        }
        tmp_exam_s = tmp_exam_s->next;
    }
    cout << CHOOSE_NEXT_COMMAND << endl;
}
// info class for moving accross the list of user datas
class Info
{
public:
    Master *master_data;
    Student *student_data;
    Info *next;
    Info();
    ~Info();
    void clear();
};
// Info class methods implementations and inline format for optimizing small functions
inline Info::Info() : master_data(nullptr), student_data(nullptr), next(nullptr) {}
inline Info::~Info() {}
inline void Info::clear()
{
    master_data = nullptr;
    student_data = nullptr;
}
// Academy ilia class fo saving the users data
class Academy_ILIA_Info
{
private:
    Info *master_head;
    Info *student_head;

public:
    Academy_ILIA_Info();
    ~Academy_ILIA_Info();
    void STORE_MASTER(Master &master);
    void STORE_STUDENT(Student &student);
    Master *SEARCH_MASTER_ID(string &input_id);
    Student *SEARCH_STUDENT_ID(string &input_id);
    Master::Exam *SEARCH_MASTER_Exam_Code(string &input_id);
};
// Info class mathods implementations and inline format for optimizing small functions
inline Academy_ILIA_Info::Academy_ILIA_Info() : master_head(nullptr), student_head(nullptr) {}
Academy_ILIA_Info::~Academy_ILIA_Info()
{
    Info *temp;
    while (master_head)
    {
        temp = master_head;
        master_head = master_head->next;
        delete temp->master_data;
        delete temp;
    }
    while (student_head)
    {
        temp = student_head;
        student_head = student_head->next;
        delete temp->student_data;
        delete temp;
    }
}

void Academy_ILIA_Info::STORE_MASTER(Master &master)
{
    Info *newNode = new Info();
    if (newNode)
    {
        newNode->master_data = new Master(master);
        newNode->next = master_head;
        master_head = newNode;
    }
}

void Academy_ILIA_Info::STORE_STUDENT(Student &student)
{
    Info *newNode = new Info();
    if (newNode)
    {
        newNode->student_data = new Student(student);
        newNode->next = student_head;
        student_head = newNode;
    }
}

Master *Academy_ILIA_Info::SEARCH_MASTER_ID(string &input_id)
{
    Info *current = master_head;
    while (current)
    {
        if (current->master_data && current->master_data->get_ID() == input_id)
        {
            return current->master_data;
        }
        current = current->next;
    }
    return nullptr;
}

Master::Exam *Academy_ILIA_Info::SEARCH_MASTER_Exam_Code(string &input_id)
{
    Info *current = master_head;
    while (current)
    {
        if (current->master_data)
        {
            Master::Exam *current_exam = current->master_data->exam_head;
            while (current_exam)
            {
                if (current_exam->Get_Exam_code() == input_id)
                {
                    return current_exam;
                }
                current_exam = current_exam->next;
            }
        }
        current = current->next;
    }
    return nullptr;
}

Student *Academy_ILIA_Info::SEARCH_STUDENT_ID(string &input_id)
{
    Info *current = student_head;
    while (current)
    {
        if (current->student_data && current->student_data->get_ID() == input_id)
        {
            return current->student_data;
        }
        current = current->next;
    }
    return nullptr;
}
// function for loging out of the current user's account whether they are master or student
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
// function for loging in to the user's account whether they are master or student
void handle_login(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    if (!Current_User)
        return;

    if ((Current_User->master_data && Current_User->master_data->check_loggedin()) ||
        (Current_User->student_data && Current_User->student_data->check_loggedin()))
    {
        cout << "Another user is already logged in. Please logout first." << endl;
        return;
    }

    cout << "Please enter your ID (numeric characters only):" << endl;
    string tmp_id;
    while (1)
    {
        getline(cin, tmp_id);
        if (tmp_id == "logout")
        {
            handle_logout(Current_User);
            break;
        }
        if (!isValidID(tmp_id))
        {
            cout << "Invalid ID. Please enter only numeric characters or 'logout':" << endl;
            continue;
        }
        Master *master = AIinfo.SEARCH_MASTER_ID(tmp_id);
        if (master)
        {
            Current_User->master_data = master;
            cout << "ID verified as Master" << endl
                 << "Please enter your password" << endl;
            string mpw;
            getline(cin, mpw);
            if (mpw == "logout")
            {
                handle_logout(Current_User);
                break;
            }
            while (1)
            {
                if (master->get_PASSWORD() == mpw)
                {
                    cout << "Account verification successfully completed as Master" << endl
                         << "Welcome Mr/Ms " << master->get_LAST_NAME() << endl
                         << "Since ou are logged in as a master you have the options below" << endl
                         << "creating exams(by entering 'create exam') and viewing the exams you have created ('view exam')" << endl
                         << CHOOSE_NEXT_COMMAND << endl;

                    Current_User->master_data->save_loggedin();
                    break;
                }
                else
                {
                    cout << "Wrong Password, Please try again" << endl;
                    getline(cin, mpw);
                }
            }
            break;
        }
        else
        {
            Student *student = AIinfo.SEARCH_STUDENT_ID(tmp_id);
            if (student)
            {
                Current_User->student_data = student;
                cout << "ID verified as Student" << endl
                     << "Please enter your password" << endl;
                string spw;
                getline(cin, spw);
                if (spw == "logout")
                {
                    handle_logout(Current_User);
                    break;
                }
                while (1)
                {
                    if (student->get_PASSWORD() == spw)
                    {
                        cout << "Account verification successfully completed as Student" << endl
                             << "Welcome Mr/Ms " << student->get_LAST_NAME() << endl;
                        cout << "Since you are logged in as a student you have the options below" << endl
                             << "adding exams to your exam list(by entering 'add exam') and viewing the exams you have added ('view exams added') and attending an exam('participate in an exam')" << endl
                             << CHOOSE_NEXT_COMMAND << endl;
                        Current_User->student_data->save_loggedin();
                        break;
                    }
                    else
                    {
                        cout << "Wrong Password, Please try again" << endl;
                        getline(cin, spw);
                    }
                }
                break;
            }
            else
            {
                cout << "Wrong ID, Please try again" << endl;
            }
        }
    }
}
// function for creating user's account whether they are master or student
void handle_sign_up(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    if (!Current_User)
        return;

    while (1)
    {
        cout << "If you want to attend as Master, enter 'Master'" << endl
             << "Or if you're a student, enter 'Student'" << endl
             << "To return to the main page, enter 'logout'" << endl;
        string tmp;
        getline(cin, tmp);
        if (tmp == "logout")
        {
            handle_logout(Current_User);
            break;
        }
        else if (tmp == "Master" || tmp == "Student")
        {
            if (tmp == "Master")
            {
                Master master;
                cout << "Degree saved as Master" << endl
                     << "Now please enter your Name" << endl;
                string tmp_name;
                getline(cin, tmp_name);
                if (tmp_name == "logout")
                {
                    handle_logout(Current_User);
                    break;
                }
                master.set_NAME(tmp_name);
                cout << "Name saved as " << tmp_name << endl
                     << "Now please enter your Last Name" << endl;
                string tmp_lastname;
                getline(cin, tmp_lastname);
                if (tmp_lastname == "logout")
                {
                    handle_logout(Current_User);
                    break;
                }
                master.set_LAST_NAME(tmp_lastname);
                cout << "Last Name saved as " << tmp_lastname << endl
                     << "Now please enter your ID (numeric characters only):" << endl;
                string tmp_id;
                while (1)
                {
                    getline(cin, tmp_id);
                    if (tmp_id == "logout")
                    {
                        handle_logout(Current_User);
                        break;
                    }
                    if (!isValidID(tmp_id))
                    {
                        cout << "Invalid ID. Please enter only numeric characters or 'logout':" << endl;
                        continue;
                    }
                    Master *existing_master = AIinfo.SEARCH_MASTER_ID(tmp_id);
                    Student *existing_student = AIinfo.SEARCH_STUDENT_ID(tmp_id);
                    if (existing_master || existing_student)
                    {
                        cout << "ID already exists. Please use a unique ID." << endl;
                        continue;
                    }
                    break;
                }
                if (tmp_id == "logout")
                {
                    break;
                }
                master.set_ID(tmp_id);
                cout << "ID saved as " << tmp_id << endl
                     << "Now please enter the number of course(s) you want to present" << endl;
                string tmp_number;
                while (1)
                {
                    getline(cin, tmp_number);
                    if (tmp_number == "logout")
                    {
                        handle_logout(Current_User);
                        break;
                    }
                    int check_number = 1;
                    for (char ch : tmp_number)
                    {
                        if (!(ch >= '0' && ch <= '9'))
                        {
                            check_number = 0;
                            break;
                        }
                    }
                    if (check_number == 1)
                    {
                        break;
                    }
                    else
                    {
                        cout << "Invalid input,Please input numeric charecters only or input 'logout" << endl;
                        continue;
                    }
                }
                if (tmp_number == "logout")
                {
                    break;
                }
                int M = stoi(tmp_number);
                master.set_COURSE_COURSES_AMOUNT(M);
                cout << "Number of courses saved as " << M << endl;
                int a = 1;
                for (int j = 0; j < M; j++)
                {
                    int J = j + 1;
                    cout << "Enter course number " << J << ": ";
                    string tmp_course;
                    getline(cin, tmp_course);
                    if (tmp_course == "logout")
                    {
                        a = 0;
                        break;
                    }
                    master.set_course_number_i(tmp_course, j);
                }
                if (a == 0)
                {
                    handle_logout(Current_User);
                    break;
                }
                cout << "Course(s) saved" << endl
                     << "Now please enter your password" << endl;
                string tmp_password;
                getline(cin, tmp_password);
                if (tmp_password == "logout")
                {
                    handle_logout(Current_User);
                    break;
                }
                master.set_PASSWORD(tmp_password);
                AIinfo.STORE_MASTER(master);
                cout << "Password saved" << endl
                     << "Welcome to our Academy, Mr/Ms " << tmp_lastname << endl;
                if ((Current_User->master_data && Current_User->master_data->check_loggedin()) ||
                    (Current_User->student_data && Current_User->student_data->check_loggedin()))
                {
                    cout << "Another user is already logged in.To log in to this account please logout from the previous account first." << endl;
                    return;
                }
                cout << "Now please enter your ID and password aggain to login to your account" << endl;
                handle_login(AIinfo, Current_User);
                break;
            }
            else if (tmp == "Student")
            {
                Student student;
                cout << "Degree saved as Student" << endl
                     << "Now please enter your Name" << endl;
                string tmp_name;
                getline(cin, tmp_name);
                if (tmp_name == "logout")
                {
                    handle_logout(Current_User);
                    break;
                }
                student.set_NAME(tmp_name);
                cout << "Name saved as " << tmp_name << endl
                     << "Now please enter your Last Name" << endl;
                string tmp_lastname;
                getline(cin, tmp_lastname);
                if (tmp_lastname == "logout")
                {
                    handle_logout(Current_User);
                    break;
                }
                student.set_LAST_NAME(tmp_lastname);
                cout << "Last Name saved as " << tmp_lastname << endl
                     << "Now please enter your ID (numeric characters only):" << endl;
                string tmp_id;
                while (1)
                {
                    getline(cin, tmp_id);
                    if (tmp_id == "logout")
                    {
                        handle_logout(Current_User);
                        break;
                    }
                    if (!isValidID(tmp_id))
                    {
                        cout << "Invalid ID. Please enter only numeric characters or 'logout':" << endl;
                        continue;
                    }
                    Master *existing_master = AIinfo.SEARCH_MASTER_ID(tmp_id);
                    Student *existing_student = AIinfo.SEARCH_STUDENT_ID(tmp_id);
                    if (existing_master || existing_student)
                    {
                        cout << "ID already exists. Please use a unique ID." << endl;
                        continue;
                    }
                    break;
                }
                if (tmp_id == "logout")
                {
                    break;
                }
                student.set_ID(tmp_id);
                cout << "ID saved as " << tmp_id << endl
                     << "Now please enter your field of study" << endl;
                string tmp_field;
                getline(cin, tmp_field);
                if (tmp_field == "logout")
                {
                    handle_logout(Current_User);
                    break;
                }
                student.set_FIELD_OF_STUDY(tmp_field);
                cout << "Field of study saved as " << tmp_field << endl
                     << "Now please enter your password" << endl;
                string tmp_password;
                getline(cin, tmp_password);
                if (tmp_password == "logout")
                {
                    handle_logout(Current_User);
                    break;
                }
                student.set_PASSWORD(tmp_password);
                AIinfo.STORE_STUDENT(student);
                cout << "Password saved" << endl
                     << "Welcome to our Academy, Mr/Ms " << tmp_lastname << endl;
                if ((Current_User->master_data && Current_User->master_data->check_loggedin()) ||
                    (Current_User->student_data && Current_User->student_data->check_loggedin()))
                {
                    cout << "Another user is already logged in.To log in to this account please logout from the previous account first." << endl;
                    return;
                }
                cout << "Now please enter your ID and password aggain to login to your account" << endl;
                handle_login(AIinfo, Current_User);
                break;
            }
        }
        else
        {
            cout << "Invalid choice. Please try again." << endl;
        }
    }
}
// function for creating exams for the master account

void handle_create_exam(Info *Current_User)
{
    if (!Current_User || !Current_User->master_data || !Current_User->master_data->check_loggedin())
    {
        cout << "Error,You can not create an exam because you are not loggedin as a master" << endl;
        return;
    }

    Master::Exam *NewE = Current_User->master_data->Create_Exam();
    if (!NewE)
    {
        cout << "Error: Failed to create exam" << endl;
        return;
    }

    cout << "Please enter the name or title of your exam" << endl;
    string tmp_exam_name;
    getline(cin, tmp_exam_name);

    if (tmp_exam_name == "logout")
    {
        if (Current_User->master_data->exam_head == NewE)
        {
            Current_User->master_data->exam_head = NewE->next;
            if (Current_User->master_data->exam_tail == NewE)
                Current_User->master_data->exam_tail = nullptr;
        }
        delete NewE;
        handle_logout(Current_User);
        return;
    }

    NewE->setExamName(tmp_exam_name);
    NewE->GenerateExamCode();
    cout << "Exam created with the name : " << tmp_exam_name << endl;

    while (1)
    {
        cout << "If you want to add a question to your exam enter 'add'" << endl;
        cout << "And if you want to remove a question enter 'remove'" << endl;
        cout << "To finish exam creation, enter 'Finish exam creation'" << endl;
        string q_input;
        getline(cin, q_input);

        if (q_input == "logout")
        {
            if (Current_User->master_data->exam_head == NewE)
            {
                Current_User->master_data->exam_head = NewE->next;
                if (Current_User->master_data->exam_tail == NewE)
                    Current_User->master_data->exam_tail = nullptr;
            }
            delete NewE;
            handle_logout(Current_User);
            return;
        }
        else if (q_input == "add")
        {
            Master::Exam::Question *newq = NewE->AddQuestion();
            if (!newq)
            {
                cout << "Error: Failed to create question" << endl;
                continue;
            }
            cout << "Please enter the question text" << endl;
            string tmpqt;
            getline(cin, tmpqt);
            if (tmpqt == "logout")
            {
                NewE->Remove_Question(newq->Question_number);
                if (Current_User->master_data->exam_head == NewE)
                {
                    Current_User->master_data->exam_head = NewE->next;
                    if (Current_User->master_data->exam_tail == NewE)
                        Current_User->master_data->exam_tail = nullptr;
                }
                delete NewE;
                handle_logout(Current_User);
                return;
            }

            cout << "Now please input the question's answer(numeric characters and '.' is allowed or 'logout')" << endl;
            string tmp_answer;
            int valid_answer = 0;
            while (!valid_answer)
            {
                getline(cin, tmp_answer);
                if (tmp_answer == "logout")
                {
                    NewE->Remove_Question(newq->Question_number);
                    if (Current_User->master_data->exam_head == NewE)
                    {
                        Current_User->master_data->exam_head = NewE->next;
                        if (Current_User->master_data->exam_tail == NewE)
                            Current_User->master_data->exam_tail = nullptr;
                    }
                    delete NewE;
                    handle_logout(Current_User);
                    return;
                }

                valid_answer = 1;
                int has_decimal = 0;
                for (char Ch : tmp_answer)
                {
                    if (Ch == '.')
                    {
                        if (has_decimal || tmp_answer[0] == '.')
                        {
                            valid_answer = 0;
                            break;
                        }
                        has_decimal = 1;
                    }
                    else if (Ch < '0' || Ch > '9')
                    {
                        valid_answer = 0;
                        break;
                    }
                }
                if (!valid_answer)
                {
                    cout << "Invalid input, numeric characters and one '.' allowed (not as first character)" << endl;
                    continue;
                }

                float valid_answer_float = 0.0f;
                int decimal_pos = -1;
                for (int i = 0; i < tmp_answer.length(); i++)
                {
                    if (tmp_answer[i] == '.')
                    {
                        decimal_pos = i;
                        continue;
                    }
                    int digit = tmp_answer[i] - '0';
                    if (decimal_pos == -1)
                    {
                        valid_answer_float = valid_answer_float * 10 + digit;
                    }
                    else
                    {
                        float fraction = digit;
                        for (int j = 0; j < i - decimal_pos; j++)
                            fraction /= 10;
                        valid_answer_float += fraction;
                    }
                }
                newq->setQuestion_text_and_answer(tmpqt, valid_answer_float);
            }
            cout << "Question added successfully, the question number is " << newq->Question_number << endl;
            cout << "Please choose your next command" << endl;
        }
        else if (q_input == "remove")
        {
            cout << "Please choose the number of the question that you want to remove" << endl;
            Master::Exam::Question *currentq = NewE->q_head->next;
            if (currentq == NewE->q_tail)
            {
                cout << "No questions to remove" << endl;
                continue;
            }
            while (currentq != NewE->q_tail)
            {
                cout << currentq->Question_number << "     " << endl;
                currentq = currentq->next;
            }
            string remove_tmp;
            getline(cin, remove_tmp);
            if (remove_tmp == "logout")
            {
                if (Current_User->master_data->exam_head == NewE)
                {
                    Current_User->master_data->exam_head = NewE->next;
                    if (Current_User->master_data->exam_tail == NewE)
                        Current_User->master_data->exam_tail = nullptr;
                }
                delete NewE;
                handle_logout(Current_User);
                return;
            }
            int removetmp = 0;
            int valid_num = 1;
            for (char Ch : remove_tmp)
            {
                if (Ch >= '0' && Ch <= '9')
                {
                    removetmp = removetmp * 10 + (Ch - '0');
                }
                else
                {
                    valid_num = 0;
                    break;
                }
            }
            if (!valid_num)
            {
                cout << "Invalid input, please enter a number" << endl;
                continue;
            }
            int remove_valid = 0;
            currentq = NewE->q_head->next;
            while (currentq != NewE->q_tail)
            {
                if (currentq->Question_number == removetmp)
                {
                    remove_valid = 1;
                    break;
                }
                currentq = currentq->next;
            }
            if (remove_valid == 0)
            {
                cout << "Invalid question number, Please try again" << endl;
            }
            else
            {
                NewE->Remove_Question(removetmp);
                cout << "Question removed successfully" << endl;
            }
        }
        else if (q_input == "Finish exam creation")
        {
            cout << CHOOSE_NEXT_COMMAND << endl;
            break;
        }
        else
        {
            cout << "Invalid input, Please enter 'add', 'remove', 'Finish exam creation', or 'logout'" << endl;
        }
    }
}

// function for viewing the list of exams created by the current master account
void handle_view_exams(Info *Current_User)
{
    if (!Current_User || !Current_User->master_data || !Current_User->master_data->check_loggedin())
    {
        cout << "Error,You can not view an exam because you are not logged in as a master" << endl;
        return;
    }

    if (Current_User->master_data->exam_head == nullptr)
    {
        cout << "Error,You have not created any exam" << endl;
    }
    else
    {
        string exam_input;
        cout << "Please enter the name of the exam that you want to view from the list below" << endl;
        Master::Exam *tmp_exam = Current_User->master_data->exam_head;
        while (tmp_exam != nullptr)
        {
            cout << "Exam name: ";
            tmp_exam->view_Exam_Name();
            cout << endl;
            tmp_exam = tmp_exam->next;
        }
        while (1)
        {
            getline(cin, exam_input);
            if (exam_input == "logout")
            {
                handle_logout(Current_User);
                return;
            }
            if (exam_input == "Finish viewing exams")
            {
                cout << "Please choose your next command('create exam','view exam','logout')" << endl;
                return;
            }

            tmp_exam = Current_User->master_data->exam_head;
            int E = 1;
            while (tmp_exam != nullptr)
            {
                if (exam_input == tmp_exam->get_Exam_Name())
                {
                    cout << "Exam name: ";
                    tmp_exam->view_Exam_Name();
                    cout << endl;
                    cout << "Exam code : " << tmp_exam->Get_Exam_code() << endl;
                    tmp_exam->view_Exam_Questions();
                    cout << "Please enter an exam name or 'logout' or 'Finish viewing exams'" << endl;
                    E = 0;
                    break;
                }
                tmp_exam = tmp_exam->next;
            }
            if (E == 1)
            {
                cout << "Invalid input,Please enter the correct exam name or 'logout' or 'Finish viewing exams'" << endl;
            }
        }
    }
}
// function for adding exams to the list of student's exams
void handle_AddExam(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    if (!Current_User || !Current_User->student_data || !Current_User->student_data->check_loggedin())
    {
        cout << "Error,You can not add an exam because you are not logged in as a student" << endl;
        return;
    }

    cout << "Please enter the code of the exam you want to add" << endl;
    cout << "If you wanted to exit from this section enter 'back'" << endl;
    string add_examcode_tmp;
    while (1)
    {
        getline(cin, add_examcode_tmp);
        if (add_examcode_tmp == "logout")
        {
            handle_logout(Current_User);
            return;
        }
        else if (add_examcode_tmp == "back")
        {
            cout<<CHOOSE_NEXT_COMMAND<<endl;
            return;
        }
        Student::Exam_S *tmp_exam_student = Current_User->student_data->exam_s_head;
        while (tmp_exam_student)
        {
            if (add_examcode_tmp == tmp_exam_student->Get_Exam_S_code())
            {
                cout << "Exam is already added" << endl
                     << CHOOSE_NEXT_COMMAND << endl;
                return;
            }
            tmp_exam_student = tmp_exam_student->next;
        }
        Master::Exam *tmp_exam = AIinfo.SEARCH_MASTER_Exam_Code(add_examcode_tmp);
        if (tmp_exam == nullptr)
        {
            cout << "Error,No exam is created with the code given..." << endl;
            cout << "Please input a valid exam code " << endl;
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
        Current_User->student_data->Store_Exam(tmp_exam_s);
        cout << "Exam added succesfully" << endl;
        cout << CHOOSE_NEXT_COMMAND << endl;
        return;
    }
}
// function for viewing exams added to the student's account's exam list
void handle_viewExams_Added(Info *Current_User)
{
    if (!Current_User || !Current_User->student_data || !Current_User->student_data->check_loggedin())
    {
        cout << "Error,You can not add an exam because you are not logged in as a student" << endl;
        return;
    }
    Current_User->student_data->view_Exams();
}
// function for attending to one of (or the) exam(s) added to the student's account's exam list
void handle_participate_in_an_exam(Academy_ILIA_Info &AIinfo, Info *Current_User)
{
    if (!Current_User || !Current_User->student_data || !Current_User->student_data->check_loggedin())
    {
        cout << "Error,You can not add an exam because you are not logged in as a student" << endl;
        return;
    }

    cout << "Please enter the code of the exam that you want to participate in" << endl;
    cout << "If you wanted to exit from this section enter 'back'" << endl;
    string participate_examcode_tmp;
    while (1)
    {
        getline(cin, participate_examcode_tmp);
        if (participate_examcode_tmp == "logout")
        {
            handle_logout(Current_User);
            return;
        }
        else if (participate_examcode_tmp == "back")
        {
            cout << CHOOSE_NEXT_COMMAND << endl;
            return;
        }
        Student::Exam_S *tmp_exam_s_participate = Current_User->student_data->exam_s_head;
        int valid_exam = 1;
        while (tmp_exam_s_participate)
        {
            if (tmp_exam_s_participate->Get_Exam_S_code() == participate_examcode_tmp)
            {
                valid_exam = 0;
                break;
            }
            tmp_exam_s_participate = tmp_exam_s_participate->next;
        }
        if (valid_exam == 1)
        {
            cout << "No exams are added with the entered code,Please try aggain" << endl;
            continue;
        }
        if (valid_exam == 0)
        {
            cout << "Exam found" << endl;
            cout << "Exam name : " << tmp_exam_s_participate->Get_Exam_S_Name() << endl;
            cout << "Begin exam?('Yes' or 'No')" << endl;
            string exam_begin;
            while (1)
            {
                getline(cin, exam_begin);
                if (exam_begin == "logout")
                {
                    handle_logout(Current_User);
                    return;
                }
                else if (exam_begin == "No")
                {
                    break;
                }
                else if (exam_begin == "Yes")
                {
                    cout << "Exam ends when you enter 'finish'" << endl;
                    cout << "Exam " << tmp_exam_s_participate->Get_Exam_S_Name() << " starts..." << endl;
                    Master::Exam *tmp_exam_begin = AIinfo.SEARCH_MASTER_Exam_Code(participate_examcode_tmp);
                    if (!tmp_exam_begin)
                    {
                        cout << "Error: Exam not found" << endl;
                        return;
                    }
                    float correct_answers = 0;
                    float question_numbers = 0;
                    Master::Exam::Question *q_tmp_begin = tmp_exam_begin->q_head->next;
                    while (q_tmp_begin != tmp_exam_begin->q_tail)
                    {
                        question_numbers++;
                        q_tmp_begin = q_tmp_begin->next;
                    }

                    q_tmp_begin = tmp_exam_begin->q_head->next;
                    string student_answer;
                    while (1)
                    {
                        if (q_tmp_begin == tmp_exam_begin->q_tail)
                        {
                            q_tmp_begin = tmp_exam_begin->q_head->next;
                        }
                        cout << "Question " << q_tmp_begin->Question_number << " of " << (int)question_numbers << ": ";
                        q_tmp_begin->view_Question_text();
                        cout << "?" << endl
                             << "Answer ('next', 'back', 'logout', or float number or 'finish'): ";

                        getline(cin, student_answer);
                        if (student_answer == "logout")
                        {
                            float final_grade = question_numbers > 0 ? 20 * (correct_answers / question_numbers) : 0;
                            tmp_exam_s_participate->set_Exam_S_grade(final_grade);
                            cout << "You got the grade: " << tmp_exam_s_participate->Get_Exam_S_grade() << endl;
                            handle_logout(Current_User);
                            return;
                        }
                        else if (student_answer == "next")
                        {
                            if (q_tmp_begin->next != tmp_exam_begin->q_tail)
                            {
                                q_tmp_begin = q_tmp_begin->next;
                            }
                            else
                            {
                                cout << "This is the last question" << endl;
                            }
                            continue;
                        }
                        else if (student_answer == "back")
                        {
                            if (q_tmp_begin->prev != tmp_exam_begin->q_head)
                            {
                                q_tmp_begin = q_tmp_begin->prev;
                            }
                            else
                            {
                                cout << "This is the first question" << endl;
                            }
                            continue;
                        }
                        else if (student_answer == "finish")
                        {
                            float final_grade = question_numbers > 0 ? 20 * (correct_answers / question_numbers) : 0;
                            tmp_exam_s_participate->set_Exam_S_grade(final_grade);
                            cout << "You got the grade: " << tmp_exam_s_participate->Get_Exam_S_grade() << endl;
                            cout << CHOOSE_NEXT_COMMAND << endl;
                            return;
                        }

                        int valid_answer = 1;
                        int has_decimal = 0;
                        for (char ch : student_answer)
                        {
                            if (ch == '.')
                            {
                                if (has_decimal)
                                {
                                    valid_answer = 0;
                                    break;
                                }
                                has_decimal = 1;
                            }
                            else if (ch < '0' || ch > '9')
                            {
                                valid_answer = 0;
                                break;
                            }
                        }
                        if (!valid_answer)
                        {
                            cout << "Invalid input, please enter a float number, 'next', 'back', 'logout' or 'finish'" << endl;
                            continue;
                        }

                        float student_answer_float = 0.0f;
                        int decimal_pos = -1;
                        for (int i = 0; i < student_answer.length(); i++)
                        {
                            if (student_answer[i] == '.')
                            {
                                decimal_pos = i;
                                continue;
                            }
                            int digit = student_answer[i] - '0';
                            if (decimal_pos == -1)
                            {
                                student_answer_float = student_answer_float * 10 + digit;
                            }
                            else
                            {
                                float fraction = digit;
                                for (int j = 0; j < i - decimal_pos; j++)
                                    fraction /= 10;
                                student_answer_float += fraction;
                            }
                        }

                        float diff = student_answer_float - q_tmp_begin->Get_Question_Answer();
                        if (diff < 0)
                            diff = -diff;
                        if (diff == 0)
                        {
                            correct_answers++;
                        }
                        q_tmp_begin = q_tmp_begin->next;
                    }
                }
                else
                {
                    cout << "Invalid input,Please try again (Yes/No)" << endl;
                }
            }
        }
    }
}
//function for exiting from the site and ending the program
void handle_exit(Info *Current_User)
{
    if (Current_User->master_data && Current_User->master_data->check_loggedin())
    {
        Current_User->master_data->unsave_loggedin();
    }
    if (Current_User->student_data && Current_User->student_data->check_loggedin())
    {
        Current_User->student_data->unsave_loggedin();
    }
    Current_User->clear();
    delete Current_User;
    Current_User = nullptr;
}
// main function for recieving commands from the user
int main()
{
    Academy_ILIA_Info AIinfo;
    Info *Current_User = new Info();
    cout << "Welcome to Academy ILIA" << endl
         << "Here you can be a part of a world of knowledge and innovation" << endl
         << "We hope you enjoy your experience!" << endl;
    cout << "If you already have an account, please enter 'login'" << endl
         << "If you don't have one, enter 'sign up' to make one." << endl;
    cout << "At any point if you wanted to return to main page please enter 'logout'" << endl;
    string First_input;

    while (1)
    {
        getline(cin, First_input);
        if (First_input == "exit")
        {
           handle_exit(Current_User);
           break;
        }
        else if (First_input == "logout")
        {
            handle_logout(Current_User);
        }
        else if (First_input == "login")
        {
            handle_login(AIinfo, Current_User);
        }
        else if (First_input == "sign up")
        {
            handle_sign_up(AIinfo, Current_User);
        }
        else if (First_input == "create exam")
        {
            handle_create_exam(Current_User);
        }
        else if (First_input == "view exam")
        {
            handle_view_exams(Current_User);
        }
        else if (First_input == "add exam")
        {
            handle_AddExam(AIinfo, Current_User);
        }
        else if (First_input == "view exams added")
        {
            handle_viewExams_Added(Current_User);
        }
        else if (First_input == "participate in an exam")
        {
            handle_participate_in_an_exam(AIinfo, Current_User);
        }
        else
        {
            cout << "Invalid input. Please enter 'login', 'sign up', or 'exit'." << endl;
            cout << "If you are a master you can also command 'view exam' and 'create exam'." << endl;
            cout << "If you are a student you can also command 'add exam','view exams added' and 'participate in an exam'." << endl;
        }
    }
    return 0;
}