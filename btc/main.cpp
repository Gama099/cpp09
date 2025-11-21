#include "BitcoinExchange.hpp"
#include <iostream>

int main(int argc, char **argv)
{
	if (argc != 2) {
	// Subject example shows "Error: could not open file." when program invoked without parameter
		std::cerr << "Error: could not open file." << std::endl;
		return 1;
	}

	try {
		BitcoinExchange app(argv[1]);
		app.processWallet();
	} catch (const std::exception &e) {
		// If the DB couldn't be opened, constructor throws "Error: could not open file."
		std::cerr << e.what() << std::endl;
		return 1;
	}

	return 0;


}
