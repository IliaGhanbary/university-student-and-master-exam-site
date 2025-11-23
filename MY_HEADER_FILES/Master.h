#ifndef MASTER_H
#define MASTER_H
#include "University.h"

class Master : public University
{
private:
    bool loggedin;
    string *COURSE_COURSES;
    int course_count;

public:
    class Exam;
    Exam *exam_head;
    Exam *exam_tail;

    Master() : COURSE_COURSES(nullptr), course_count(0), exam_head(nullptr), exam_tail(nullptr), loggedin(false) {}
    Master(const Master &other);
    Master &operator=(const Master &other);
    ~Master();

    void set_COURSE_COURSES_AMOUNT(int i);
    void set_course_number_i(const string &Ci, int number_i);
    int get_course_count() const { return course_count; }
    string get_course(int i) const;
    bool check_loggedin() const { return loggedin; }
    void save_loggedin() { loggedin = true; }
    void unsave_loggedin() { loggedin = false; }
    void set_NAME(const string &N) override { NAME = N; }
    void set_LAST_NAME(const string &LN) override { LAST_NAME = LN; }
    void set_ID(const string &id) override { ID = id; }
    void set_PASSWORD(const string &PW) override { PASSWORD = PW; }
    string get_NAME() const override { return NAME; }
    string get_LAST_NAME() const override { return LAST_NAME; }
    string get_ID() const override { return ID; }
    string get_PASSWORD() const override { return PASSWORD; }
    Exam *Create_Exam();
    void serialize(ofstream &out) const;
    static Master *deserialize(ifstream &in);
};

class Master::Exam
{
private:
    string exam_name;
    string exam_code;
    static int exam_counter;
    static const string REPORT_COUNTER_FILE;
    static const string EXAM_COUNTER_FILE;
    Master *parent;
    vector<float> report_grade;
    vector<string> report_name;
    static int report_counter;
    static string generateReportFilename(const string &exam_code);

public:
    static void saveReportCounter();
    static void loadReportCounter();

    size_t get_report_name_size() const { return report_name.size(); }
    const string &get_report_name_at(size_t index) const { return report_name[index]; }
    void set_report_grade_at(size_t index, float grade);
    void update_report_grade(float grade, const string &name);
    void sort_report();

    class Question
    {
    private:
        struct StudentAnswer
        {
            string studentId;
            string answer;
            string studentName;
            float grade;
            bool graded;
        };
        vector<StudentAnswer> studentAnswers;
        string Question_text;
        float Answer;
        string short_answer;
        string long_answer;
        string four_option_answer;
        string *four_option;
        bool four_option_answer_check;
        bool short_answer_check;
        bool long_answer_check;
        float positive_grade;
        float negative_grade;
        vector<string> long_answers;
        vector<string> Ids;

    public:
        Question *next;
        Question *prev;
        int Question_number;

        Question() : next(nullptr), prev(nullptr), Question_number(0), Answer(0.0),
                     four_option_answer_check(false), short_answer_check(false), long_answer_check(false),
                     four_option(nullptr), positive_grade(0.0), negative_grade(0.0) {}
        ~Question() { delete[] four_option; }

        void view_4option() const;
        int find_Id(string id);
        void addStudentAnswer(const string &studentId, const string &answer, const string &studentName);
        vector<StudentAnswer> &getStudentAnswers()
        {
            return studentAnswers;
        }
        bool gradeStudentAnswer(const string &studentId, float grade);
        bool hasStudentAnswered(const string &studentId) const;

        string getStudentAnswerById(const string &studentId) const;
        void show_L_Q_A();
        void save_long_answer(string answer, string name, string id);
        string get_option_num_x(int x) const;
        void set_option_number_x(const string &option, int x);
        void set_short_answer(const string &SA) { short_answer = SA; }
        string get_short_answer() const { return short_answer; }
        void set_long_answer(const string &LA) { long_answer = LA; }
        string get_long_answer() const { return long_answer; }
        void set_4option_answer(const string &FOA) { four_option_answer = FOA; }
        string get_4option_answer() const { return four_option_answer; }
        void set_type_short();
        void set_type_long();
        void set_type_4option();
        bool get_type_short() const { return short_answer_check; }
        bool get_type_long() const { return long_answer_check; }
        bool get_type_4option() const { return four_option_answer_check; }
        void set_positive_grade(float PG) { positive_grade = PG; }
        float get_positive_grade() const { return positive_grade; }
        void set_negative_grade(float NG) { negative_grade = NG; }
        float get_negative_grade() const { return negative_grade; }
        void setQuestion_text_and_answer(const string &QT, float A)
        {
            Question_text = QT;
            Answer = A;
        }

        float Get_Question_Answer() const { return Answer; }
        string get_question_text() const { return Question_text; }
        void view_Question_text() const { cout << Question_text; }
        void view_Question_Answer() const { cout << Answer; }
        void serialize(ofstream &out) const;
        static Question *deserialize(ifstream &in);
    };

    Question *q_head;
    Question *q_tail;
    Exam *next;

    Exam(Master *p) : next(nullptr), q_head(new Question()), q_tail(new Question()), parent(p)
    {
        q_head->next = q_tail;
        q_tail->prev = q_head;
    }

    ~Exam()
    {
        Question *current = q_head;
        while (current)
        {
            Question *next = current->next;
            delete current;
            current = next;
        }
    }

    string get_Exam_Name() const { return exam_name; }
    void view_Exam_Name() const { cout << exam_name; }

    void view_Exam_Questions() const;
    void setExamName(const string &EN) { exam_name = EN; }
    void GenerateExamCode();
    string Get_Exam_code() const { return exam_code; }
    void Set_Exam_code(const string &code) { exam_code = code; }
    Question *AddQuestion();
    bool Remove_Question(int idx);
    void serialize(ofstream &out) const;
    static Exam *deserialize(Master *parent, ifstream &in);
    static void saveExamCounter();
    static void loadExamCounter();
    void save_sorted_report_grade(float grade, string name);
    void show_report();
    void give_min_max_rank(string name);
};

#endif