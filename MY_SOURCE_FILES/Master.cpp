#include "Master.h"

string Master::Exam::generateReportFilename(const string &exam_code)
{
    static bool initialized = false;
    if (!initialized)
    {
        loadReportCounter();
        initialized = true;
    }
    report_counter++;
    saveReportCounter();
    return exam_code + "_report_" + to_string(report_counter) + ".csv";
}
const string Master::Exam::REPORT_COUNTER_FILE = "report_counter.txt";
int Master::Exam::report_counter = 0;
const string Master::Exam::EXAM_COUNTER_FILE = "exam_counter.txt";
int Master::Exam::exam_counter = 0;

void Master::Exam::saveReportCounter()
{
    ofstream out(REPORT_COUNTER_FILE);
    if (out)
    {
        out << report_counter;
    }
}

void Master::Exam::loadReportCounter()
{
    ifstream in(REPORT_COUNTER_FILE);
    if (in)
    {
        in >> report_counter;
    }
    else
    {
        report_counter = 0;
    }
}

Master::Master(const Master &other) : University(), loggedin(other.loggedin), course_count(other.course_count),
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
            COURSE_COURSES[i] = other.COURSE_COURSES[i];
    }
}

Master &Master::operator=(const Master &other)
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
                COURSE_COURSES[i] = other.COURSE_COURSES[i];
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
        course_count = i;
        COURSE_COURSES = (i > 0) ? new string[i] : nullptr;
    }
}

void Master::set_course_number_i(const string &Ci, int number_i)
{
    if (number_i >= 0 && number_i < course_count && COURSE_COURSES)
        COURSE_COURSES[number_i] = Ci;
}

string Master::get_course(int i) const
{
    if (i >= 0 && i < course_count && COURSE_COURSES)
        return COURSE_COURSES[i];
    return "";
}

Master::Exam *Master::Create_Exam()
{
    Exam *new_exam = new Exam(this);
    if (!new_exam)
        return nullptr;

    if (!exam_head)
    {
        exam_head = exam_tail = new_exam;
    }
    else
    {
        exam_tail->next = new_exam;
        exam_tail = new_exam;
    }
    return new_exam;
}

void Master::serialize(ofstream &out) const
{
    out << "M|" << ID << "|" << escapeString(NAME) << "|" << escapeString(LAST_NAME) << "|"
        << escapeString(PASSWORD) << "|" << course_count;

    for (int i = 0; i < course_count; i++)
    {
        out << "|" << escapeString(get_course(i));
    }
    out << endl;

    Exam *exam = exam_head;
    while (exam)
    {
        exam->serialize(out);
        exam = exam->next;
    }
}

Master *Master::deserialize(ifstream &in)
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

    if (parts.size() < 6 || parts[0] != "M")
        return nullptr;

    Master *master = new Master();
    master->set_ID(parts[1]);
    master->set_NAME(parts[2]);
    master->set_LAST_NAME(parts[3]);
    master->set_PASSWORD(parts[4]);

    int course_count = stoi(parts[5]);
    master->set_COURSE_COURSES_AMOUNT(course_count);
    for (int i = 0; i < course_count && i + 6 < parts.size(); i++)
    {
        master->set_course_number_i(parts[6 + i], i);
    }

    return master;
}

void Master ::Exam ::set_report_grade_at(size_t index, float grade)
{
    report_grade[index] = grade;
    sort_report();
}
void Master ::Exam ::update_report_grade(float grade, const string &name)
{
    for (size_t i = 0; i < report_name.size(); i++)
    {
        if (report_name[i] == name)
        {
            report_grade[i] = grade;
            sort_report();
            return;
        }
    }
    save_sorted_report_grade(grade, name);
}

void Master ::Exam ::sort_report()
{
    vector<pair<float, string>> combined;
    for (size_t i = 0; i < report_grade.size(); i++)
    {
        combined.emplace_back(report_grade[i], report_name[i]);
    }
    sort(combined.rbegin(), combined.rend());
    report_grade.clear();
    report_name.clear();
    for (const auto &item : combined)
    {
        report_grade.push_back(item.first);
        report_name.push_back(item.second);
    }
}

void Master ::Exam ::view_Exam_Questions() const
{
    cout << endl
         << endl;
    Question *tmp_q = q_head->next;
    while (tmp_q != q_tail)
    {
        cout << "--------------------------------" << endl;
        cout << "Question " << tmp_q->Question_number << ": ";
        tmp_q->view_Question_text();
        cout << "?" << endl;
        if (tmp_q->get_type_4option())
        {
            tmp_q->view_4option();
        }
        cout << "Answer: ";
        if (tmp_q->get_type_4option())
            cout << tmp_q->get_4option_answer() << endl;
        else if (tmp_q->get_type_short())
            cout << tmp_q->get_short_answer() << endl;
        else if (tmp_q->get_type_long())
            cout << tmp_q->get_long_answer() << endl;
        cout << "Positive grade: " << tmp_q->get_positive_grade() << endl;
        if (!tmp_q->get_type_long())
            cout << "Negative grade: " << tmp_q->get_negative_grade() << endl;
        cout << endl;
        tmp_q = tmp_q->next;
    }
}

void Master ::Exam ::GenerateExamCode()
{
    exam_counter++;
    exam_code = "EXAM-" + parent->get_ID() + "-" + to_string(exam_counter);
}

Master ::Exam ::Question *Master ::Exam ::AddQuestion()
{
    Question *new_q = new Question();
    if (!new_q)
        return nullptr;
    new_q->next = q_tail;
    new_q->prev = q_tail->prev;
    q_tail->prev->next = new_q;
    q_tail->prev = new_q;
    new_q->Question_number = (new_q->prev == q_head) ? 1 : new_q->prev->Question_number + 1;
    return new_q;
}

bool Master ::Exam ::Remove_Question(int idx)
{
    if (!q_head || !q_tail || q_head->next == q_tail)
    {
        cout << "No questions to remove" << endl;
        return false;
    }
    Question *tmp = q_head->next;
    while (tmp != q_tail && tmp->Question_number != idx)
    {
        tmp = tmp->next;
    }
    if (tmp == q_tail)
    {
        cout << "Question " << idx << " not found" << endl;
        return false;
    }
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
    return true;
}

void Master ::Exam ::serialize(ofstream &out) const
{
    out << "E|" << escapeString(exam_name) << "|" << exam_code << endl;

    Question *q = q_head->next;
    while (q != q_tail)
    {
        q->serialize(out);
        q = q->next;
    }

    out << "REPORT_DATA|" << report_grade.size();
    for (size_t i = 0; i < report_grade.size(); i++)
    {
        out << "|" << report_grade[i] << "|" << escapeString(report_name[i]);
    }
    out << endl;

    out << "END_EXAM" << endl;
}

Master ::Exam *Master ::Exam ::deserialize(Master *parent, ifstream &in)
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

    if (parts.size() < 3 || parts[0] != "E")
        return nullptr;

    Exam *exam = new Exam(parent);
    exam->exam_name = parts[1];
    exam->exam_code = parts[2];

    while (getline(in, line) && line != "END_EXAM")
    {
        if (line.find("REPORT_DATA|") == 0)
        {
            vector<string> report_parts;
            stringstream rss(line.substr(12));
            string rpart;
            while (getline(rss, rpart, '|'))
            {
                report_parts.push_back(unescapeString(rpart));
            }

            size_t report_size = stoul(report_parts[0]);
            size_t idx = 1;
            for (size_t i = 0; i < report_size; i++)
            {
                if (idx + 1 >= report_parts.size())
                    break;
                float grade = stof(report_parts[idx++]);
                string name = report_parts[idx++];
                exam->report_grade.push_back(grade);
                exam->report_name.push_back(name);
            }
        }
        else if (line.find("Q|") == 0)
        {
            vector<string> qparts;
            stringstream qss(line);
            string qpart;
            while (getline(qss, qpart, '|'))
            {
                qparts.push_back(unescapeString(qpart));
            }

            if (qparts.size() > 0 && qparts[0] == "Q")
            {
                Question *q = new Question();
                q->Question_number = stoi(qparts[1]);
                q->setQuestion_text_and_answer(qparts[2], 0);
                q->set_positive_grade(stof(qparts[3]));

                int idx = 4;
                if (qparts.size() > 5 && (qparts[5] == "four_option" || qparts[5] == "short" || qparts[5] == "long"))
                {
                    q->set_negative_grade(stof(qparts[4]));
                    idx = 5;
                }

                string type = qparts[idx++];
                if (type == "four_option")
                {
                    q->set_type_4option();
                    for (int i = 0; i < 4 && idx + i < qparts.size() - 1; i++)
                    {
                        q->set_option_number_x(qparts[idx + i], i + 1);
                    }
                    q->set_4option_answer(qparts[idx + 4]);
                }
                else if (type == "short")
                {
                    q->set_type_short();
                    q->set_short_answer(qparts[idx]);
                }
                else
                {
                    q->set_type_long();
                    q->set_long_answer(qparts[idx]);
                }

                q->next = exam->q_tail;
                q->prev = exam->q_tail->prev;
                exam->q_tail->prev->next = q;
                exam->q_tail->prev = q;
            }
        }
    }

    return exam;
}

void Master ::Exam ::saveExamCounter()
{
    ofstream out(EXAM_COUNTER_FILE);
    if (out)
        out << exam_counter;
}

void Master ::Exam ::loadExamCounter()
{
    ifstream in(EXAM_COUNTER_FILE);
    if (in)
    {
        in >> exam_counter;
    }
    else
    {
        exam_counter = 0;
    }
}

void Master ::Exam ::save_sorted_report_grade(float grade, string name)
{
    auto it = lower_bound(report_grade.begin(), report_grade.end(), grade, greater<float>());
    size_t pos = it - report_grade.begin();
    report_grade.insert(it, grade);
    report_name.insert(report_name.begin() + pos, name);
}

void Master ::Exam ::show_report()
{
    if (report_grade.empty())
    {
        cout << "No students have attended the exam: " << get_Exam_Name() << endl;
        cout << CHOOSE_NEXT_COMMAND << endl;
        return;
    }

    string filename = "M-";
    filename += generateReportFilename(exam_code);
    ofstream outFile(filename);

    if (!outFile.is_open())
    {
        cout << "Error: Could not create report file" << endl;
        return;
    }

    float average = 0;
    float max = -10000;
    int index_min = 0;
    float min = 10000;
    int index_max = 0;

    outFile << "Rank,Name,Grade" << endl;

    for (int i = 0; i < report_grade.size(); i++)
    {
        outFile << fixed << setprecision(2);
        outFile << i + 1 << "," << report_name[i] << "," << report_grade[i] << endl;
        if (report_grade[i] < min)
        {
            min = report_grade[i];
            index_min = i;
        }
        if (report_grade[i] > max)
        {
            max = report_grade[i];
            index_max = i;
        }
        average += report_grade[i];
    }

    float denom = static_cast<float>(report_grade.size());
    average /= denom;
    outFile << "\nStatistics" << endl;
    outFile << "Min grade,Name" << endl
            << report_grade[index_min] << "," << report_name[index_min] << endl;
    outFile << "Max grade,Name" << endl
            << report_grade[index_max] << "," << report_name[index_max] << endl;
    outFile << "Average grade," << endl
            << average << endl;

    outFile.close();

    cout << "Report saved to " << filename << endl;
}

void Master :: Exam :: give_min_max_rank(string name) {
    if (report_grade.empty()) {
        cout << "No students have attended the exam: " << get_Exam_Name() << endl;
        cout << CHOOSE_NEXT_COMMAND << endl;
        return;
    }

    string filename = generateReportFilename(exam_code);
    ofstream outFile(filename);

    if (!outFile.is_open()) {
        cout << "Error: Could not create report card file" << endl;
        return;
    }

    outFile << fixed << setprecision(2);

    outFile << "Question Type,Question Text,Correct Answer,Your Answer,Status,Grade" << endl;
    Question *current_q = q_head->next;
    while (current_q != q_tail) {
        string question_text = current_q->get_question_text();
        string correct_answer = "";
        string student_answer = "";
        string status = "Not graded";
        string grade = "N/A";

        if (current_q->get_type_4option()) {
            correct_answer = current_q->get_4option_answer();
        }
        else if (current_q->get_type_short()) {
            correct_answer = current_q->get_short_answer();
        }
        else if (current_q->get_type_long()) {
            correct_answer = current_q->get_long_answer();
            status = "Not graded";
        }

        auto &answers = current_q->getStudentAnswers();
        for (const auto &answer : answers) {
            if (answer.studentName == name) {
                student_answer = answer.answer;

                if (current_q->get_type_4option() || current_q->get_type_short()) {
                    if (student_answer == correct_answer) {
                        status = "Correct";
                        grade = to_string(current_q->get_positive_grade());
                        size_t dot_pos = grade.find('.');
                        if (dot_pos != string::npos && grade.length() > dot_pos + 3) {
                            grade = grade.substr(0, dot_pos + 3);
                        }
                    }
                    else {
                        status = "Incorrect";
                        grade = to_string(-current_q->get_negative_grade());
                        size_t dot_pos = grade.find('.');
                        if (dot_pos != string::npos && grade.length() > dot_pos + 3) {
                            grade = grade.substr(0, dot_pos + 3);
                        }
                    }
                }
                else if (current_q->get_type_long() && answer.graded) {
                    status = "Graded";
                    stringstream ss;
                    ss << fixed << setprecision(2) << answer.grade;
                    grade = ss.str();
                }
                break;
            }
        }

        outFile << (current_q->get_type_4option() ? "Four Option" : 
                   current_q->get_type_short() ? "Short Answer" : "Long Answer")
                << ","
                << escapeString(question_text) << ","
                << escapeString(correct_answer) << ","
                << escapeString(student_answer) << ","
                << status << ","
                << grade << endl;

        current_q = current_q->next;
    }

    outFile << "\nExam Statistics" << endl;

    int rank = -1;
    float average = 0;
    float max = -10000;
    int index_min = 0;
    float min = 10000;
    int index_max = 0;

    for (int i = 0; i < report_grade.size(); i++) {
        if (report_name[i] == name) {
            rank = i + 1;
        }
        if (report_grade[i] < min) {
            min = report_grade[i];
            index_min = i;
        }
        if (report_grade[i] > max) {
            max = report_grade[i];
            index_max = i;
        }
        average += report_grade[i];
    }

    float denom = static_cast<float>(report_grade.size());
    average /= denom;

    outFile << "\nYour Result" << endl;
    if (rank == -1) {
        outFile << "Not available (exam not taken by you),Not available" << endl;
    }
    else {
        outFile << "Rank,Name,Grade" << endl;
        outFile << rank << "," << name << "," << report_grade[rank - 1] << endl;
    }

    outFile << "\nClass Statistics" << endl;
    outFile << "Min grade," <<endl<< min << endl;
    outFile << "Max grade," <<endl <<max << endl;
    outFile << "Average grade," <<endl<< average << endl;

    outFile.close();

    cout << "Report card saved to " << filename << endl;
}

void Master ::Exam ::Question ::view_4option() const
{
    if (four_option)
    {
        string options[4];
        for (int i = 0; i < 4; i++)
            options[i] = four_option[i];
        shuffleArray(options, 4);
        for (int i = 0; i < 4; i++)
            cout << "Option " << i + 1 << ": " << options[i] << endl;
    }
}

int Master ::Exam ::Question ::find_Id(string id)
{
    for (int i = 0; i < Ids.size(); i++)
    {
        if (Ids[i] == id)
        {
            return 1;
        }
    }
    return 0;
}

void Master ::Exam ::Question ::addStudentAnswer(const string &studentId, const string &answer, const string &studentName)
{
    for (auto &sa : studentAnswers)
    {
        if (sa.studentId == studentId)
        {
            sa.answer = answer;
            return;
        }
    }
    studentAnswers.push_back({studentId, answer, studentName, 0.0f, false});
}

bool Master ::Exam ::Question ::gradeStudentAnswer(const string &studentId, float grade)
{
    for (auto &sa : studentAnswers)
    {
        if (sa.studentId == studentId)
        {
            sa.grade = grade;
            sa.graded = true;
            return true;
        }
    }
    return false;
}
bool Master ::Exam ::Question ::hasStudentAnswered(const string &studentId) const
{
    for (const auto &sa : studentAnswers)
    {
        if (sa.studentId == studentId)
            return true;
    }
    return false;
}

string Master ::Exam ::Question ::getStudentAnswerById(const string &studentId) const
{
    for (size_t i = 0; i < Ids.size(); i++)
    {
        if (Ids[i] == studentId)
        {
            size_t namePos = long_answers[i].find("       Mr/Mis: ");
            if (namePos != string::npos)
            {
                return long_answers[i].substr(0, namePos);
            }
            return long_answers[i];
        }
    }
    return "";
}

void Master ::Exam ::Question ::show_L_Q_A()
{
    if (long_answers.size() != 0)
    {
        for (int i = 0; i < long_answers.size(); i++)
        {
            cout << long_answers[i] << endl;
        }
    }
    else
    {
        cout << get_question_text() << endl;
        cout << "No long answers answered" << endl;
        return;
    }
}
void Master ::Exam ::Question ::save_long_answer(string answer, string name, string id)
{
    long_answers.push_back(answer + "       Mr/Mis: " + name);
    Ids.push_back(id);
}

string Master ::Exam ::Question ::get_option_num_x(int x) const
{
    if (x >= 1 && x <= 4 && four_option)
        return four_option[x - 1];
    return "";
}

void Master ::Exam ::Question ::set_option_number_x(const string &option, int x)
{
    if (x >= 1 && x <= 4 && four_option)
        four_option[x - 1] = option;
}

void Master ::Exam ::Question ::set_type_short()
{
    short_answer_check = true;
    long_answer_check = false;
    four_option_answer_check = false;
    delete[] four_option;
    four_option = nullptr;
}

void Master ::Exam ::Question ::set_type_long()
{
    long_answer_check = true;
    short_answer_check = false;
    four_option_answer_check = false;
    delete[] four_option;
    four_option = nullptr;
}

void Master ::Exam ::Question ::set_type_4option()
{
    four_option_answer_check = true;
    short_answer_check = false;
    long_answer_check = false;
    delete[] four_option;
    four_option = new string[4];
}
void Master ::Exam ::Question ::serialize(ofstream &out) const
{
    out << "Q|" << Question_number << "|" << escapeString(Question_text) << "|"
        << positive_grade << "|";

    if (!long_answer_check)
    {
        out << negative_grade << "|";
    }

    if (four_option_answer_check)
    {
        out << "four_option|";
        for (int i = 0; i < 4; i++)
        {
            out << escapeString(four_option[i]) << (i < 3 ? "|" : "");
        }
        out << "|" << escapeString(four_option_answer) << endl;
    }
    else if (short_answer_check)
    {
        out << "short|" << escapeString(short_answer) << endl;
    }
    else
    {
        out << "long|" << escapeString(long_answer) << endl;
    }

    out << "STUDENT_ANSWERS|" << studentAnswers.size();
    for (const auto &sa : studentAnswers)
    {
        out << "|" << escapeString(sa.studentId)
            << "|" << escapeString(sa.answer)
            << "|" << escapeString(sa.studentName)
            << "|" << sa.grade
            << "|" << (sa.graded ? "1" : "0");
    }
    out << endl;
}
Master ::Exam ::Question *Master ::Exam ::Question ::deserialize(ifstream &in)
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

    if (parts.size() < 5 || parts[0] != "Q")
        return nullptr;

    Question *q = new Question();
    q->Question_number = stoi(parts[1]);
    q->setQuestion_text_and_answer(parts[2], 0);
    q->set_positive_grade(stof(parts[3]));

    int idx = 4;
    if (parts.size() > 5 && (parts[5] == "four_option" || parts[5] == "short" || parts[5] == "long"))
    {
        q->set_negative_grade(stof(parts[4]));
        idx = 5;
    }

    string type = parts[idx++];
    if (type == "four_option")
    {
        q->set_type_4option();
        for (int i = 0; i < 4 && idx + i < parts.size() - 1; i++)
        {
            q->set_option_number_x(parts[idx + i], i + 1);
        }
        q->set_4option_answer(parts[idx + 4]);
    }
    else if (type == "short")
    {
        q->set_type_short();
        q->set_short_answer(parts[idx]);
    }
    else
    {
        q->set_type_long();
        q->set_long_answer(parts[idx]);
    }
    if (getline(in, line) && line.find("STUDENT_ANSWERS|") == 0)
    {
        vector<string> sa_parts;
        stringstream sa_ss(line.substr(16));
        string sa_part;
        while (getline(sa_ss, sa_part, '|'))
        {
            sa_parts.push_back(unescapeString(sa_part));
        }

        if (!sa_parts.empty())
        {
            size_t count = stoul(sa_parts[0]);
            size_t pos = 1;
            for (size_t i = 0; i < count && pos + 4 < sa_parts.size(); i++)
            {
                string studentId = sa_parts[pos++];
                string answer = sa_parts[pos++];
                string studentName = sa_parts[pos++];
                float grade = stof(sa_parts[pos++]);
                bool graded = (sa_parts[pos++] == "1");

                q->addStudentAnswer(studentId, answer, studentName);
                if (graded)
                {
                    q->gradeStudentAnswer(studentId, grade);
                }
            }
        }
    }

    return q;
}