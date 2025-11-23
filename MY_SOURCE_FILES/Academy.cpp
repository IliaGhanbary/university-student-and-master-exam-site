#include "Academy.h"

void Academy_ILIA_Info :: clearData()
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
        master_head = nullptr;
        student_head = nullptr;
    }

    void Academy_ILIA_Info :: STORE_MASTER(const Master &master)
    {
        Info *newNode = new Info();
        newNode->master_data = new Master(master);
        newNode->next = master_head;
        master_head = newNode;
    }

    void Academy_ILIA_Info :: STORE_STUDENT(const Student &student)
    {
        Info *newNode = new Info();
        newNode->student_data = new Student(student);
        newNode->next = student_head;
        student_head = newNode;
    }

    Master * Academy_ILIA_Info :: SEARCH_MASTER_ID(const string &input_id)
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

    Student * Academy_ILIA_Info :: SEARCH_STUDENT_ID(const string &input_id)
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

    Master::Exam * Academy_ILIA_Info :: SEARCH_MASTER_Exam_Code(const string &input_code)
    {
        Info *current = master_head;
        while (current)
        {
            if (current->master_data)
            {
                Master::Exam *exam = current->master_data->exam_head;
                while (exam)
                {
                    if (exam->Get_Exam_code() == input_code)
                    {
                        return exam;
                    }
                    exam = exam->next;
                }
            }
            current = current->next;
        }
        return nullptr;
    }

    void Academy_ILIA_Info :: saveToFile(const string &filename)
    {
        Master::Exam::saveExamCounter();
        Master::Exam::saveReportCounter();

        try
        {
            ofstream outFile(filename, ios::trunc);
            if (!outFile.is_open())
            {
                throw runtime_error("Could not open file for writing");
            }
            Info *current = master_head;
            while (current)
            {
                if (current->master_data)
                {
                    current->master_data->serialize(outFile);
                }
                current = current->next;
            }
            current = student_head;
            while (current)
            {
                if (current->student_data)
                {
                    current->student_data->serialize(outFile);
                }
                current = current->next;
            }

            outFile.close();
        }
        catch (exception &e)
        {
            cout << "Error saving data: " << e.what() << endl;
        }
    }

    void Academy_ILIA_Info :: loadFromFile(const string &filename)
    {
        Master::Exam::loadExamCounter();
        Master::Exam::loadReportCounter();

        ifstream inFile(filename);
        if (!inFile.is_open())
        {
            cout << "Note: Could not open '" << filename << "'. Starting fresh.\n";
            return;
        }

        clearData();

        try
        {
            string line;
            Master *current_master = nullptr;
            Student *current_student = nullptr;
            Info *current_master_node = nullptr;
            Info *current_student_node = nullptr;

            while (getline(inFile, line))
            {
                if (line.empty())
                    continue;

                vector<string> parts;
                stringstream ss(line);
                string part;
                while (getline(ss, part, '|'))
                {
                    parts.push_back(unescapeString(part));
                }

                if (parts[0] == "M")
                {
                    current_master = new Master();
                    current_master->set_ID(parts[1]);
                    current_master->set_NAME(parts[2]);
                    current_master->set_LAST_NAME(parts[3]);
                    current_master->set_PASSWORD(parts[4]);

                    int course_count = stoi(parts[5]);
                    current_master->set_COURSE_COURSES_AMOUNT(course_count);
                    for (int i = 0; i < course_count && (i + 6) < parts.size(); i++)
                    {
                        current_master->set_course_number_i(parts[6 + i], i);
                    }
                    Info *newInfo = new Info();
                    newInfo->master_data = current_master;
                    newInfo->next = master_head;
                    master_head = newInfo;
                    current_master_node = newInfo;
                }
                else if (parts[0] == "S")
                {
                    current_student = new Student();
                    current_student->set_ID(parts[1]);
                    current_student->set_NAME(parts[2]);
                    current_student->set_LAST_NAME(parts[3]);
                    current_student->set_PASSWORD(parts[4]);
                    current_student->set_FIELD_OF_STUDY(parts[5]);
                    Info *newInfo = new Info();
                    newInfo->student_data = current_student;
                    newInfo->next = student_head;
                    student_head = newInfo;
                    current_student_node = newInfo;
                }
                else if (parts[0] == "E" && current_master_node && current_master_node->master_data)
                {
                    Master::Exam *exam = new Master::Exam(current_master_node->master_data);
                    exam->setExamName(parts[1]);
                    exam->Set_Exam_code(parts[2]);
                    if (!current_master_node->master_data->exam_head)
                    {
                        current_master_node->master_data->exam_head = current_master_node->master_data->exam_tail = exam;
                    }
                    else
                    {
                        current_master_node->master_data->exam_tail->next = exam;
                        current_master_node->master_data->exam_tail = exam;
                    }
                    while (getline(inFile, line) && line != "END_EXAM")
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
                                exam->save_sorted_report_grade(grade, name);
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

                            if (qparts.size() >= 5 && qparts[0] == "Q")
                            {
                                Master::Exam::Question *q = new Master::Exam::Question();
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
                                    for (int i = 0; i < 4 && (idx + i) < qparts.size() - 1; i++)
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
                                else if (type == "long")
                                {
                                    q->set_type_long();
                                    q->set_long_answer(qparts[idx]);
                                }
                                if (getline(inFile, line) && line.find("STUDENT_ANSWERS|") == 0)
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
                                q->next = exam->q_tail;
                                q->prev = exam->q_tail->prev;
                                exam->q_tail->prev->next = q;
                                exam->q_tail->prev = q;
                            }
                        }
                    }
                }
                else if (parts[0] == "S_E" && current_student_node && current_student_node->student_data)
                {
                    Student::Exam_S *exam_s = new Student::Exam_S();
                    exam_s->set_Exam_S_Name(parts[1]);
                    exam_s->set_Exam_S_code(parts[2]);
                    exam_s->set_Exam_S_grade(stof(parts[3]));
                    while (getline(inFile, line) && line != "END_STUDENT_EXAMS")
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
                                exam_s->add_four_option_q(qparts[i]);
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
                                exam_s->add_short_answer_q(qparts[i]);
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
                                exam_s->add_long_answer_q(qparts[i]);
                            }
                        }
                    }
                    current_student_node->student_data->Store_Exam(exam_s);
                }
            }
        }
        catch (exception &e)
        {
            cout << "Error loading data: " << e.what() << endl;
        }

        inFile.close();
        cout << "Data successfully loaded from '" << filename << "'.\n";
    }
