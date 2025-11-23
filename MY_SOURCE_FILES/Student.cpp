#include "Student.h"

Student::Student(const Student &other) : University(), FIELD_OF_STUDY(other.FIELD_OF_STUDY),
                                         loggedin(other.loggedin), exam_s_head(nullptr)
{
    NAME = other.NAME;
    LAST_NAME = other.LAST_NAME;
    ID = other.ID;
    PASSWORD = other.PASSWORD;
}

Student &Student::operator=(const Student &other)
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

void Student::Store_Exam(Exam_S *this_exam)
{
    if (this_exam)
    {
        this_exam->next = exam_s_head;
        exam_s_head = this_exam;
    }
}

void Student::view_Exams() const
{
    Exam_S *tmp_exam_s = exam_s_head;
    if (!tmp_exam_s)
    {
        cout << "You have not added any exams..." << endl
             << CHOOSE_NEXT_COMMAND << endl;
        return;
    }
    while (tmp_exam_s)
    {
        cout << fixed << setprecision(2);
        cout << "Exam name: " << tmp_exam_s->Get_Exam_S_Name() << endl;
        cout << "Exam code: " << tmp_exam_s->Get_Exam_S_code() << endl;
        cout << "Your grade: ";
        if (tmp_exam_s->Get_Exam_S_grade() == -1)
            cout << "No grades" << endl;
        else
            cout << tmp_exam_s->Get_Exam_S_grade() << endl;
        tmp_exam_s = tmp_exam_s->next;
    }
    cout << CHOOSE_NEXT_COMMAND << endl;
}

void Student::serialize(ofstream &out) const
{
    out << "S|" << ID << "|" << escapeString(NAME) << "|" << escapeString(LAST_NAME) << "|"
        << escapeString(PASSWORD) << "|" << escapeString(FIELD_OF_STUDY) << endl;

    Exam_S *exam = exam_s_head;
    while (exam)
    {
        exam->serialize(out);
        exam = exam->next;
    }
    out << "END_STUDENT_EXAMS" << endl;
}

Student *Student::deserialize(ifstream &in)
{
    string line;
    if (!getline(in, line))
        return nullptr;

    vector<string> parts;
    stringstream ss(line);
    string part;
    while (getline(ss, part, '|'))
    {
        parts.push_back(unescapeString(part));
    }

    if (parts.size() < 6 || parts[0] != "S")
        return nullptr;

    Student *student = new Student();
    student->set_ID(parts[1]);
    student->set_NAME(parts[2]);
    student->set_LAST_NAME(parts[3]);
    student->set_PASSWORD(parts[4]);
    student->set_FIELD_OF_STUDY(parts[5]);

    return student;
}

void Student ::Exam_S ::add_q_to_the_list(Master::Exam::Question *q, int TF)
{
    if (q->get_type_4option())
    {
        string res = "Text: " + q->get_question_text() + "?    correct_ans:" + q->get_4option_answer() + " ";
        res += TF == 1 ? "Your answer :(true)" : "Your answer :(false)";
        four_option_qs.push_back(res);
    }
    else if (q->get_type_short())
    {
        string res = "Text: " + q->get_question_text() + "?    correct_ans:" + q->get_short_answer() + " ";
        res += TF == 1 ? "Your answer :(true)" : "Your answer :(false)";
        short_answer_qs.push_back(res);
    }
    else if (q->get_type_long())
    {
        string res;
        if (TF != 3)
        {
            res = "Text: " + q->get_question_text() + "?    correct_ans:" + q->get_long_answer();
            res += TF == 1 ? "Your answer :(true)" : "Your answer :(false)";
        }
        else
        {
            res += "Your answer :(not marked by the master yet)";
        }

        long_answer_qs.push_back(res);
    }
}
void Student ::Exam_S ::show_q_vectors()
{
    if (four_option_qs.empty() && short_answer_qs.empty() && long_answer_qs.empty())
    {
        cout << "No answers recorded for this exam yet." << endl;
        return;
    }

    cout << "Four-option questions:" << endl;
    for (const auto &q : four_option_qs)
    {
        cout << q << endl;
    }
    cout << "Short-answer questions:" << endl;
    for (const auto &q : short_answer_qs)
    {
        cout << q << endl;
    }
    cout << "Long-answer questions:" << endl;
    for (const auto &q : long_answer_qs)
    {
        cout << q << endl;
    }
}

void Student ::Exam_S ::serialize(ofstream &out) const
{
    out << "S_E|" << escapeString(exam_s_name) << "|" << exam_s_code << "|" << exam_grade << endl;

    out << "FOUR_OPTION_QS|" << four_option_qs.size();
    for (const auto &q : four_option_qs)
    {
        out << "|" << escapeString(q);
    }
    out << endl;

    out << "SHORT_ANSWER_QS|" << short_answer_qs.size();
    for (const auto &q : short_answer_qs)
    {
        out << "|" << escapeString(q);
    }
    out << endl;

    out << "LONG_ANSWER_QS|" << long_answer_qs.size();
    for (const auto &q : long_answer_qs)
    {
        out << "|" << escapeString(q);
    }
    out << endl;
}

Student ::Exam_S *Student ::Exam_S ::deserialize(ifstream &in)
{
    string line;
    if (!getline(in, line))
        return nullptr;

    vector<string> parts;
    stringstream ss(line);
    string part;
    while (getline(ss, part, '|'))
    {
        parts.push_back(unescapeString(part));
    }

    if (parts.size() < 4 || parts[0] != "S_E")
        return nullptr;

    Exam_S *exam = new Exam_S();
    exam->set_Exam_S_Name(parts[1]);
    exam->set_Exam_S_code(parts[2]);
    exam->set_Exam_S_grade(stof(parts[3]));

    while (getline(in, line) && line != "END_STUDENT_EXAMS")
    {
        if (line.find("FOUR_OPTION_QS|") == 0)
        {
            vector<string> qparts;
            stringstream qss(line.substr(15));
            string qpart;
            while (getline(qss, qpart, '|'))
            {
                qparts.push_back(unescapeString(qpart));
            }
            size_t count = stoul(qparts[0]);
            for (size_t i = 1; i <= count && i < qparts.size(); i++)
            {
                exam->four_option_qs.push_back(qparts[i]);
            }
        }
        else if (line.find("SHORT_ANSWER_QS|") == 0)
        {
            vector<string> qparts;
            stringstream qss(line.substr(16));
            string qpart;
            while (getline(qss, qpart, '|'))
            {
                qparts.push_back(unescapeString(qpart));
            }
            size_t count = stoul(qparts[0]);
            for (size_t i = 1; i <= count && i < qparts.size(); i++)
            {
                exam->short_answer_qs.push_back(qparts[i]);
            }
        }
        else if (line.find("LONG_ANSWER_QS|") == 0)
        {
            vector<string> qparts;
            stringstream qss(line.substr(15));
            string qpart;
            while (getline(qss, qpart, '|'))
            {
                qparts.push_back(unescapeString(qpart));
            }
            size_t count = stoul(qparts[0]);
            for (size_t i = 1; i <= count && i < qparts.size(); i++)
            {
                exam->long_answer_qs.push_back(qparts[i]);
            }
        }
    }

    return exam;
}
