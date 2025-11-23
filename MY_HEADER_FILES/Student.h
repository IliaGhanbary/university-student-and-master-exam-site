#ifndef STUDENT_H
#define STUDENT_H
#include "Master.h"

class Student : public University
{
private:
    string FIELD_OF_STUDY;
    bool loggedin;

public:
    class Exam_S
    {
    private:
        string exam_s_name;
        string exam_s_code;
        float exam_grade;
        vector<string> four_option_qs;
        vector<string> short_answer_qs;
        vector<string> long_answer_qs;

    public:
        Exam_S *next;
        void add_four_option_q(const string &q) { four_option_qs.push_back(q); }
        void add_short_answer_q(const string &q) { short_answer_qs.push_back(q); }
        void add_long_answer_q(const string &q) { long_answer_qs.push_back(q); }

        Exam_S() : next(nullptr), exam_grade(-1) {}
        ~Exam_S() {}

        string Get_Exam_S_code() const { return exam_s_code; }
        void set_Exam_S_code(const string &ESC) { exam_s_code = ESC; }
        void set_Exam_S_grade(float ESG) { exam_grade = ESG; }
        float Get_Exam_S_grade() const { return exam_grade; }
        void set_Exam_S_Name(const string &EN) { exam_s_name = EN; }
        string Get_Exam_S_Name() const { return exam_s_name; }
        void add_q_to_the_list(Master::Exam::Question *q, int TF);
        void show_q_vectors();
        void serialize(ofstream &out) const;
        static Exam_S *deserialize(ifstream &in);
    };

    Exam_S *exam_s_head;

    Student() : loggedin(false), exam_s_head(nullptr) {}
    Student(const Student &other);
    Student &operator=(const Student &other);
    ~Student();

    void Store_Exam(Exam_S *this_exam);
    void view_Exams() const;
    void set_FIELD_OF_STUDY(const string &FOS) { FIELD_OF_STUDY = FOS; }
    string get_FIELD_OF_STUDY() const { return FIELD_OF_STUDY; }
    void set_NAME(const string &N) override { NAME = N; }
    void set_LAST_NAME(const string &LN) override { LAST_NAME = LN; }
    void set_ID(const string &id) override { ID = id; }
    void set_PASSWORD(const string &PW) override { PASSWORD = PW; }
    string get_NAME() const override { return NAME; }
    string get_LAST_NAME() const override { return LAST_NAME; }
    string get_ID() const override { return ID; }
    string get_PASSWORD() const override { return PASSWORD; }
    bool check_loggedin() const { return loggedin; }
    void save_loggedin() { loggedin = true; }
    void unsave_loggedin() { loggedin = false; }
    void serialize(ofstream &out) const;
    static Student *deserialize(ifstream &in);
};

#endif