#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>
#include <iostream>
#include <fstream>
#include <exception>

class BitcoinExchange {
	private:
	std::map<std::string, float> 	_db;
	std::string 					_walletPath;
	std::string 					_startDate;
	std::string 					_endDate;

	public:
	BitcoinExchange(const std::string &walletPath);
	BitcoinExchange(const BitcoinExchange &other);
	BitcoinExchange& operator=(const BitcoinExchange &other);
	~BitcoinExchange();

	// Parse CSV database file ("data.csv"), delimiter ','.
	// Will skip malformed DB lines but throws on unable to open DB file.
	void parseDataFile(const std::string &fileName);

	// Open wallet file (input file) and process each line, printing results
	// or error messages to stdout/stderr as required by the subject.
	void processWallet();

	// Return computed btc value for the given pair (date, amount).
	// If the exact date exists, use it. Otherwise use the nearest lower date.
	// NOTE: for input dates earlier than _startDate, caller is expected to treat
	// them as bad input (we follow the strict behaviour).
	float computeValue(const std::string &date, float amount) const;

	// Helpers
	static std::string trim(const std::string &s);
	static bool isValidDateFormat(const std::string &date); // checks YYYY-MM-DD and calendar validity
	static float parseValueString(const std::string &s, bool isDbValue, const std::string &origLine);

	// For debugging/printing DB range
	const std::string& getStartDate() const;
	const std::string& getEndDate() const;

};

#endif // BITCOINEXCHANGE_HPP