#ifndef PARSING_HPP
#define PARSING_HPP

#include <vector>
#include <deque>
#include <string>
#include <exception>
#include <iostream>
#include <climits>
#include <utility> // for std::pair
#include <cctype> // for isdigit
#include <ctime>
#include <iomanip> // for setprecision
#include <sys/time.h>


bool isPositiveNumber(const std::string& s);
int toInt(const std::string& s);
void parseInput(int ac, char** av, std::vector<int>& vec, std::deque<int>& deq);
double getTimeMicroseconds();


#endif