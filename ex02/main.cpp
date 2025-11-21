// #include "PmergeMe.hpp"
#include "PmergeVec.hpp"
#include "PmergeDeq.hpp"
#include "PmergeMe.hpp"
#include <iostream>

int main(int ac, char **av){
	try
	{
		std::vector<int> vec;
		std::deque<int> deq;
		parseInput(ac, av, vec, deq);

		Pmergevector v(vec);
		Pmergedeque d(deq);

		std::cout << "Before:	"; v.printInputVector();


		double startVec = getTimeMicroseconds();
		v.fordJohnsonVector();
		double endVec = getTimeMicroseconds();
		std::vector<int> sortedVec = v.getSortedVector();
		double elapsedVec = endVec - startVec;
		std::cout << "After:	"; v.printMainChain();
		std::cout << "Time to process a range of "
			  << v.getInputVector().size()
			  << " elements with std::vector : "
			  << std::fixed << std::setprecision(5)
			  << elapsedVec
			  << " us" << std::endl;

		// std::cout << "------------------------" << std::endl;
		// std::cout << "Before:	"; d.printInputDeque();
		double startDeq = getTimeMicroseconds();
		d.fordJohnsonDeque();
		double endDeq = getTimeMicroseconds();
		std::deque<int> sortedDeq = d.getSortedDeque();
		double elapsedDeq = endDeq - startDeq;
		// std::cout << "After:	"; d.printMainChain();
		std::cout << "Time to process a range of "
			  << d.getInputDeque().size()
			  << " elements with std::deque : "
			  << std::fixed << std::setprecision(5)
			  << elapsedDeq
			  << " us" << std::endl;





	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	return 0;
}
