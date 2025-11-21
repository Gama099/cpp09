#include "BitcoinExchange.hpp"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cctype>

BitcoinExchange::BitcoinExchange(const std::string &walletPath) : _db(), _walletPath(walletPath), _startDate(), _endDate(){
	parseDataFile("data.csv");
	if (!_db.empty()) {
		_startDate = _db.begin()->first;
		std::map<std::string, float>::const_iterator it = _db.end();
		--it;
		_endDate = it->first;
	}
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _db(other._db), _walletPath(other._walletPath), _startDate(other._startDate), _endDate(other._endDate)
{}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other) {
		_db = other._db;
		_walletPath = other._walletPath;
		_startDate = other._startDate;
		_endDate = other._endDate;
	}
	return *this;
}

BitcoinExchange::~BitcoinExchange() { }





std::string BitcoinExchange::trim(const std::string &s)
{
	std::string::size_type start = 0;
	while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])))
		++start;
	std::string::size_type end = s.size();
	while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
		--end;
	return s.substr(start, end - start);
}

static bool isLeapYear(int year)
{
	return ( (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0) );
}

bool BitcoinExchange::isValidDateFormat(const std::string &date)
{
	// Expect exactly YYYY-MM-DD
	if (date.size() != 10) return false;
	if (date[4] != '-' || date[7] != '-') return false;
	for (size_t i = 0; i < date.size(); ++i) {
		if (i == 4 || i == 7) continue;
		if (!std::isdigit(static_cast<unsigned char>(date[i]))) return false;
	}
	int year = std::atoi(date.substr(0,4).c_str());
	int month = std::atoi(date.substr(5,2).c_str());
	int day = std::atoi(date.substr(8,2).c_str());

	if (month < 1 || month > 12) return false;
	int daysInMonth[12] = {31,28,31,30,31,30,31,31,30,31,30,31};
	if (month == 2 && isLeapYear(year)) daysInMonth[1] = 29;
	if (day < 1 || day > daysInMonth[month - 1]) return false;

	return true;

}

float BitcoinExchange::parseValueString(const std::string &s, bool isDbValue, const std::string &origLine)
{
	std::string str = trim(s);
	if (str.empty()) {
	// For input lines, report "bad input"
	if (!isDbValue)
		throw std::runtime_error(std::string("Error: bad input => ") + origLine);
	else
		throw std::runtime_error("db_bad"); // internal signal for DB parsing
	}


	// Validate allowed characters (optional leading +/-; digits; at most one '.')
	bool dot_seen = false;
	bool digit_seen = false;
	for (size_t i = 0; i < str.size(); ++i) {
		char c = str[i];
		if ((i == 0) && (c == '+' || c == '-')) continue;
		if (c == '.') {
			if (dot_seen) {
				if (!isDbValue)
					throw std::runtime_error(std::string("Error: bad input => ") + origLine);
				else
					throw std::runtime_error("db_bad");
			}
			dot_seen = true;
			continue;
		}
		if (!std::isdigit(static_cast<unsigned char>(c))) {
			if (!isDbValue)
				throw std::runtime_error(std::string("Error: bad input => ") + origLine);
			else
				throw std::runtime_error("db_bad");
		}
		digit_seen = true;
	}
	if (!digit_seen) {
		if (!isDbValue)
			throw std::runtime_error(std::string("Error: bad input => ") + origLine);
		else
			throw std::runtime_error("db_bad");
	}

	// Convert
	float val = static_cast<float>(std::atof(str.c_str()));

	// For input file: enforce 0 <= val <= 1000 (subject: positive number; example uses negative -> error)
	if (!isDbValue) {
		if (val < 0.0f)
			throw std::runtime_error("Error: not a positive number.");
		if (val > 1000.0f)
			throw std::runtime_error("Error: too large a number.");
	}
	// For DB values, accept any float (including negative or >1000)

	return val;


}

void BitcoinExchange::parseDataFile(const std::string &fileName)
{
	std::ifstream file(fileName.c_str());
	if (!file)
		throw std::runtime_error("Error: could not open file.");

	std::string line;
	bool headerSeen = false;

	while (std::getline(file, line)) {
		std::string t = trim(line);
		if (t.empty()) continue;

		// Optional header line "date,exchange_rate"
		if (!headerSeen && t == "date,exchange_rate") {
			headerSeen = true;
			continue;
		}

		// Expect "YYYY-MM-DD,rate"
		// Split on first comma
		std::string::size_type pos = line.find(',');
		if (pos == std::string::npos) {
			// ignore malformed DB lines (do not stop program)
			continue;
		}
		std::string datePart = trim(line.substr(0, pos));
		std::string valuePart = trim(line.substr(pos + 1));

		// Validate date format; if invalid, skip this DB line
		if (!isValidDateFormat(datePart)) {
			continue;
		}
		// Parse value: for DB lines we pass isDbValue=true
		try {
			float value = parseValueString(valuePart, true, line);
			_db[datePart] = value;
		} catch (const std::exception &e) {
			// skip malformed DB value lines
			(void)e;
			continue;
		}
	}
	file.close();
}

float BitcoinExchange::computeValue(const std::string &date, float amount) const
{
	// If DB empty, behaviour should have been prevented earlier; but guard anyway
	if (_db.empty())
	return 0.0f;


	// Find exact
	std::map<std::string, float>::const_iterator it = _db.find(date);
	if (it != _db.end()) {
		return it->second * amount;
	}

	// Find first element with key >= date
	it = _db.lower_bound(date);
	if (it == _db.end()) {
		// date is after all DB keys -> use last element
		it = _db.end();
		--it;
		return it->second * amount;
	}

	// If lower_bound is begin() and date < first key, caller must treat as bad input
	if (it == _db.begin()) {
		// date is <= first DB key but not equal (since find failed) -> date < first DB key
		// caller expects to treat this as invalid (strict mode)
		// We'll return a sentinel (here 0) but caller will not rely on it; we prefer to let caller check date < startDate before calling compute.
		return 0.0f;
	}

	// Otherwise use the previous (closest lower) date
	--it;
	return it->second * amount;


}


void BitcoinExchange::processWallet()
{
	std::ifstream file(_walletPath.c_str());
	if (!file) {
		// Subject expects this message when wallet file can't be opened.
		std::cerr << "Error: could not open file." << std::endl;
		return;
	}

	std::string line;
	// Read header
	if (!std::getline(file, line)) {
		// empty wallet file: nothing to process
		file.close();
		return;
	}
	std::string headerTrim = trim(line);
	// The subject says header must be "date | value"
	if (headerTrim != "date | value") {
		// treat header mismatch as a bad input header line (print the error then continue processing lines)
		std::cerr << "Error: bad input => " << line << std::endl;
	}

	while (std::getline(file, line)) {
		std::string originalLine = line;
		// skip empty lines
		if (trim(line).empty()) continue;

		// Find delimiter '|'
		std::string::size_type pos = line.find('|');
		if (pos == std::string::npos) {
			std::cerr << "Error: bad input => " << originalLine << std::endl;
			continue;
		}
		// Ensure only one '|'? We'll allow extra '|' as bad input
		if (line.find('|', pos + 1) != std::string::npos) {
			std::cerr << "Error: bad input => " << originalLine << std::endl;
			continue;
		}

		std::string datePart = trim(line.substr(0, pos));
		std::string valuePart = trim(line.substr(pos + 1));

		// Validate date format first
		if (!isValidDateFormat(datePart)) {
			std::cerr << "Error: bad input => " << originalLine << std::endl;
			continue;
		}

		// For strict mode: reject dates earlier than DB first date
		if (!_db.empty() && datePart < _startDate) {
			std::cerr << "Error: bad input => " << originalLine << std::endl;
			continue;
		}

		// Parse value and check range for input file
		float amount = 0.0f;
		try {
			amount = parseValueString(valuePart, false, originalLine);
		} catch (const std::exception &e) {
			// parseValueString already produces the correct subject messages for input file
			std::string what = e.what();
			// If the thrown message already starts with "Error:", print it directly
			if (what.find("Error:") == 0) {
				std::cerr << what << std::endl;
			} else {
				// fallback (shouldn't occur)
				std::cerr << "Error: bad input => " << originalLine << std::endl;
			}
			continue;
		}

		// At this point compute value: computeValue expects caller to guarantee date >= _startDate (we checked) and DB not empty
		if (_db.empty()) {
			// If DB empty, no available rate -> treat as bad input
			std::cerr << "Error: bad input => " << originalLine << std::endl;
			continue;
		}

		float result = computeValue(datePart, amount);
		// computeValue returns 0 when date < startDate if caller didn't check; we already checked so result should be valid
		std::cout.setf(std::ios::fixed);
		std::cout.precision(2);
		// The subject's output uses numbers like 0.9 (1 decimal) but does not enforce formatting. Two decimals is safe.
		// To better match subject examples, we'll print result with default formatting if it has no fractional part.
		// However to keep things simple and deterministic, print with no trailing zeros if possible:
		// We print amount and result in a simple way:
		// Reconstruct amount string as parsed (we print as-is without forcing decimals)
		// Print result with up to 2 decimals but trim trailing zeros
		{
			// Convert result to string w/ 2 decimals, then trim trailing zeros and dot if needed
			std::ostringstream oss;
			oss.setf(std::ios::fixed);
			oss.precision(2);
			oss << result;
			std::string resultStr = oss.str();
			// trim trailing zeros
			// trim trailing zeros (C++98-compatible)
			while (!resultStr.empty() &&
			resultStr.find('.') != std::string::npos &&
			resultStr[resultStr.size() - 1] == '0')
			{
				resultStr.erase(resultStr.size() - 1);
			}

			// remove trailing dot
			if (!resultStr.empty() && resultStr[resultStr.size() - 1] == '.')
			{
				resultStr.erase(resultStr.size() - 1);
			}

			// For amount, print as provided string trimmed
			std::string amountStr = trim(valuePart);

			std::cout << datePart << " => " << amountStr << " = " << resultStr << std::endl;
		}
	}
	file.close();


}
// const std::string& BitcoinExchange::getStartDate() const { return _startDate; }
// const std::string& BitcoinExchange::getEndDate() const { return _endDate; }
