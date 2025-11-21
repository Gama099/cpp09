#include "PmergeMe.hpp"

bool isPositiveNumber(const std::string& s) {
    if (s.empty())
        return false;

    for (size_t i = 0; i < s.size(); ++i) {
        if (!std::isdigit(s[i]))
            return false;
    }
    return true;
}

int toInt(const std::string& s) {
    long long num = 0;

    for (size_t i = 0; i < s.size(); ++i) {
        num = num * 10 + (s[i] - '0');
        if (num > INT_MAX)
            throw std::runtime_error("Error");
    }

    return static_cast<int>(num);
}

void parseInput(int ac, char** av, std::vector<int>& vec, std::deque<int>& deq) {
    if (ac < 2)
        throw std::runtime_error("Error");

    for (int i = 1; i < ac; ++i) {
        std::string s(av[i]);

        if (!isPositiveNumber(s))
            throw std::runtime_error("Error");

        int value = toInt(s);

        vec.push_back(value);
        deq.push_back(value);
    }
}

double getTimeMicroseconds() {
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return tv.tv_sec * 1e6 + tv.tv_usec;
}