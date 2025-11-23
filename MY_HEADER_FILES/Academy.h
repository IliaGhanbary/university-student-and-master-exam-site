#ifndef ACADEMY_H
#define ACADEMY_H
#include "Student.h"

class Info
{
public:
    Master *master_data;
    Student *student_data;
    Info *next;
    bool logoutRequested;

    Info() : master_data(nullptr), student_data(nullptr), next(nullptr),
             logoutRequested(false) {}
    ~Info() {}
    void clear()
    {
        master_data = nullptr;
        student_data = nullptr;
        logoutRequested = false;
    }
};

class Academy_ILIA_Info
{
private:
    Info *master_head;
    Info *student_head;

    void clearData();

public:
    Academy_ILIA_Info() : master_head(nullptr), student_head(nullptr) {}
    ~Academy_ILIA_Info() { clearData(); }

    void STORE_MASTER(const Master &master);
    void STORE_STUDENT(const Student &student);
    Master *SEARCH_MASTER_ID(const string &input_id);
    Student *SEARCH_STUDENT_ID(const string &input_id);
    Master::Exam *SEARCH_MASTER_Exam_Code(const string &input_code);
    void saveToFile(const string &filename);
    void loadFromFile(const string &filename);
};

#endif