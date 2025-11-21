#ifndef BTC
#define BTC

#include<map>
#include<algorithm>
#include<string>
#include<iostream>
#include<fstream>

class Btc{
	private:
		std::map<std::string, float> _DataBase;
		std::string						_Wallet;
		std::string					_startDate;
	    std::string 				_endDate;

	public:
		Btc(std::string input) : _Wallet(input){
			parseFile("data.csv", ',');
			_startDate = _DataBase.begin()->first;
			std::map<std::string, float>::iterator it = _DataBase.end();
			it--;
			_endDate = it->first;
		}
		Btc( const Btc &other){
			_DataBase = other._DataBase;
			_Wallet = other._Wallet;
		}
		Btc &operator=( const Btc &other){
			if (this != &other){
				_DataBase = other._DataBase;
				_Wallet = other._Wallet;
			}
			return *this;
		}
		~Btc(){}

		// Helper: trim spaces (C++98)
		static std::string trim(const std::string &s)
		{
			std::string::size_type start = 0;
			while (start < s.size() && std::isspace(s[start]))
				start++;

			std::string::size_type end = s.size();
			while (end > start && std::isspace(s[end - 1]))
				end--;

			return s.substr(start, end - start);
		}

		// Helper: validate numeric string and convert to float
		static float parseValue(const std::string &s, int flagDataBase)
		{
			// Check allowed characters: digits, optional decimal point
			bool dot_seen = false;
			for (std::string::size_type i = 0; i < s.size(); ++i)
			{
				if (i == 0 && (s[i] == '-' || s[i] == '+'))
				{
					// allow leading sign
					continue;
				}
				else if (s[i] == '.')
				{
					if (dot_seen)
						throw std::runtime_error("Invalid number: more than one decimal point."); //❌❌❌❌
						// throw std::runtime_error("Error: bad input => " + );
					dot_seen = true;
				}
				else if (!std::isdigit(s[i]))
				{
					throw std::runtime_error("Invalid number: contains invalid characters."); //❌❌❌❌
				}
			}

			float val = static_cast<float>(std::atof(s.c_str()));

			// if (val < 0.0f || val > 1000.0f)
			if (val < 0.0f )
				throw std::runtime_error("Error: not a positive number.");
			if (val > 1000.0f && !flagDataBase)
				throw std::runtime_error("Error: too large a number.");

			return val;
		}


		bool isLeapYear(int year)
		{
			return ( (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0) );
		}

		bool isDate(std::string Date, int flag)
		{
			// Must be exactly: YYYY-MM-DD
			if (Date.length() != 10)
				return false;

			// Check positions of hyphens
			if (Date[4] != '-' || Date[7] != '-')
				return false;

			// Check digits in other positions
			for (int i = 0; i < 10; ++i)
			{
				if (i == 4 || i == 7)
					continue;
				if (Date[i] < '0' || Date[i] > '9')
					return false;
			}

			// Extract parts
			int year  = std::atoi(Date.substr(0, 4).c_str());
			int month = std::atoi(Date.substr(5, 2).c_str());
			int day   = std::atoi(Date.substr(8, 2).c_str());

			// Validate ranges
			if (month < 1 || month > 12)
				return false;

			// Days in each month
			int daysInMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

			// Adjust for leap year
			if (month == 2 && isLeapYear(year))
				daysInMonth[1] = 29;

			if (day < 1 || day > daysInMonth[month - 1])
				return false;

			// ------------------------------------
			//  NOW CHECK IF DATE IS WITHIN RANGE
			// ------------------------------------

			if (Date < _startDate && !flag)   // earlier than allowed
				return false;

			if (Date > _endDate && !flag)     // later than allowed
				return false;

			return true;
		}

		std::pair<std::string, float> spliter(std::string line, char delimiter, int flag)
		{
			line = trim(line);

			// Find the delimiter
			std::string::size_type pos = line.find(delimiter);
			if (pos == std::string::npos)
				throw std::runtime_error("Error: bad input => " + line);
				// throw std::runtime_error("Delimiter not found.");

			// Check for more than one delimiter
			if (line.find(delimiter, pos + 1) != std::string::npos)
				throw std::runtime_error("Error: bad input => " + line);
				// throw std::runtime_error("More than one delimiter found.");

			// Split into two parts
			std::string part1 = trim(line.substr(0, pos));
			std::string part2 = trim(line.substr(pos + 1));

			// Validate date
			if (!isDate(part1, flag))
				throw std::runtime_error("Error: bad input => " + line);
				// throw std::runtime_error("Error: Invalid date format: " + part1);

			// Validate numeric value
			float value = parseValue(part2, flag);

			return std::make_pair(part1, value);
		}

		void	parseFile( std::string fileName, char delimiter ){
			std::ifstream file(fileName.c_str());
			std::string line;
			bool titleAppear = false;

			if (!file)
				throw std::runtime_error("Data Base file didn't opend!!");

			while(std::getline(file, line)) {

				if (line == "date,exchange_rate" && titleAppear == false){
					titleAppear = true;
					continue;
				}
				std::pair<std::string, float> map = spliter(line, delimiter, 1); // can throw
				_DataBase[map.first] = map.second;

			}
			file.close();
		}


		void getDataBaseMap(){
			for (std::map<std::string , float>::iterator it = _DataBase.begin(); it != _DataBase.end(); it++)
			{
				std::cout << it->first << " <--------> " << it->second << std::endl;
			}

		}

		void openWallet(){
			std::ifstream file(_Wallet.c_str());
			std::string line;
			// bool titleAppear = false;

			if (!file)
				throw std::runtime_error("Error: could not open file.");

			std::getline(file, line);
			if (trim(line) != "date | value")
				std::cout << "Error: Invalid format => " << line << std::endl;
			while(std::getline(file, line)) {
				try
				{
					std::pair<std::string, float> map = spliter(line, '|', 0); // can throw
					std::cout << map.first << " => " << map.second << " = " << Calc(map) << std::endl;
				}
				catch(const std::exception& e)
				{
					std::cerr << e.what() << '\n';
				}
			}
			file.close();
		}


		float Calc(const std::pair<std::string, float>& map)
		{
			std::map<std::string, float>::const_iterator it = _DataBase.find(map.first);
			if (it != _DataBase.end())
				return it->second * map.second;

			it = _DataBase.lower_bound(map.first);

			if (it == _DataBase.begin())
				return 0.0f;            // no earlier date exists

			--it;                       // closest earlier date
			return it->second * map.second;
		}

		void getrange(){
			std::cout << _startDate << std::endl;
			std::cout << _endDate << std::endl;
		}

};

#endif