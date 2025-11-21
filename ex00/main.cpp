#include "BitcoinExchange.hpp"

int main(int ac, char **av)
{
	try
	{
		if (ac != 2) throw std::runtime_error("invalid input!!");
		Btc b(av[1]);
		// b.getDataBaseMap();
		b.getrange();
		b.openWallet();

	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
}
