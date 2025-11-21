#include "RPN.hpp"

int main(int ac, char **av){
	if (ac != 2)
		std::cerr << "Error invalid input\n";
	else {
		try
		{
			Rpn obj;
			obj.parse(av[1]);
			obj.calculate();
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}

	}
}