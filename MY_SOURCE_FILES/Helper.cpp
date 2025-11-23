#include "Helper.h"

#define CHOOSE_NEXT_COMMAND "Please choose your next command"

string escapeString(const string &input)
{
    string output;
    for (char c : input)
    {
        switch (c)
        {
        case '\n':
            output += "\\n";
            break;
        case '\r':
            output += "\\r";
            break;
        case '\t':
            output += "\\t";
            break;
        case '|':
            output += "\\p";
            break;
        default:
            output += c;
        }
    }
    return output;
}

string unescapeString(const string &input)
{
    string output;
    for (size_t i = 0; i < input.size(); i++)
    {
        if (input[i] == '\\' && i + 1 < input.size())
        {
            switch (input[i + 1])
            {
            case 'n':
                output += '\n';
                break;
            case 'r':
                output += '\r';
                break;
            case 't':
                output += '\t';
                break;
            case 'p':
                output += '|';
                break;
            default:
                output += input[i];
            }
            i++;
        }
        else
        {
            output += input[i];
        }
    }
    return output;
}

void shuffleArray(string arr[], int n)
{
    srand(static_cast<unsigned>(time(nullptr)));
    for (int i = n - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        swap(arr[i], arr[j]);
    }
}

bool isValidID(const string &input)
{
    if (input == "logout")
        return true;
    if (input.empty())
        return false;
    for (char ch : input)
        if (!isdigit(ch))
            return false;
    return true;
}

bool isValidFloat(const string &input)
{
    try
    {
        size_t pos;
        stof(input, &pos);
        return pos == input.length();
    }
    catch (...)
    {
        return false;
    }
}

bool isSingleWord(const string &input)
{
    for (char ch : input)
    {
        if (((ch >= '0') && (ch <= '9')) || (ch == ' '))
        {
            return 0;
        }
    }
    return 1;
}