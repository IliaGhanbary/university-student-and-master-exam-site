#ifndef HELPER_H
#define HELPER_H

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <cmath>
using namespace std;

#define CHOOSE_NEXT_COMMAND "Please choose your next command"

string escapeString(const string &input);

string unescapeString(const string &input);

void shuffleArray(string arr[], int n);

bool isValidID(const string &input);

bool isValidFloat(const string &input);

bool isSingleWord(const string &input);

#endif