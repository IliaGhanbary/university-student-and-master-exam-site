#ifndef UNIVERSITY_H
#define UNIVERSITY_H
#include "Helper.h"

class University
{
protected:
    string NAME;
    string LAST_NAME;
    string ID;
    string PASSWORD;

public:
    virtual ~University() = default;
    virtual void set_NAME(const string &N) = 0;
    virtual void set_LAST_NAME(const string &LN) = 0;
    virtual void set_ID(const string &id) = 0;
    virtual void set_PASSWORD(const string &PW) = 0;
    virtual string get_NAME() const = 0;
    virtual string get_LAST_NAME() const = 0;
    virtual string get_ID() const = 0;
    virtual string get_PASSWORD() const = 0;
};

#endif