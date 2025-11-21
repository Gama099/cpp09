#ifndef MRGVEC
#define MRGVEC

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

class Pmergevector{
	private:
		std::vector<int> _vec;
		std::vector<std::pair<int,int> > pairs;
		std::vector<int> mainChain;
		std::vector<int> pendChain;
		std::vector<size_t> insertionOrder;
		std::vector<size_t> jac;
		bool hasStruggler;
		int struggler;

	public:
		//canonical form
		Pmergevector( std::vector<int> vec );
		Pmergevector(const Pmergevector&);
		Pmergevector& operator=(const Pmergevector&);
		~Pmergevector();

		void fordJohnsonVector();

		//step 1 : build pairs (bigger, smaller)
		std::vector<std::pair<int,int> > makePairs(const std::vector<int>& input);

		//step 2 : sort pairs based on bigger element
		void sortPairs(std::vector< std::pair<int,int> >& pairs);

		void insertionSort(std::vector<int>& mainChain);

		//step 3 : build main and pendant chains
		void buildChains();
		// step 4: generate Jacobsthal indices
		std::vector<size_t> generateJacobIndices(size_t n);

		std::vector<size_t> generateInsertionOrder(const std::vector<size_t>& jac, size_t pendSize);

		//step 5 : insert pendant elements into main chain

		int binarySearchIndex(const std::vector<int>& mainChain, int value);

		//getters
		std::vector<int> getSortedVector() const { return mainChain; }
		std::vector<int> getInputVector() const { return _vec; }
		std::vector<std::pair<int,int> > getPairs() const { return pairs; }
		std::vector<int> getMainChain() const { return mainChain; }
		std::vector<int> getPendChain() const { return pendChain; }
		std::vector<size_t> getInsertionOrder() const { return insertionOrder; }
		std::vector<size_t> getJacobIndices() const { return jac; }

		//getters printers
		void printInputVector() const;
		void printPairs() const;
		void printMainChain() const;
		void printPendChain() const;
		void printInsertionOrder() const;
		void printJacobIndices() const;

};

#endif