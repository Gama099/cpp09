#ifndef MRGDEQ
#define MRGDEQ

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

class Pmergedeque{
	private:
		std::deque<int> _deq;
		std::deque<std::pair<int,int> > pairs;
		std::deque<int> mainChain;
		std::deque<int> pendChain;
		std::vector<size_t> insertionOrder;
		std::vector<size_t> jac;
		bool hasStruggler;
		int struggler;

	public:
		//canonical form
		Pmergedeque( std::deque<int> deq );
		Pmergedeque(const Pmergedeque&);
		Pmergedeque& operator=(const Pmergedeque&);
		~Pmergedeque();

		void fordJohnsonDeque();

		//step 1 : build pairs (bigger, smaller)
		std::deque<std::pair<int,int> > makePairs(const std::deque<int>& input);

		//step 2 : sort pairs based on bigger element
		void sortPairs(std::deque< std::pair<int,int> >& pairs);

		void insertionSort(std::deque<int>& mainChain);

		//step 3 : build main and pendant chains
		void buildChains();
		// step 4: generate Jacobsthal indices
		std::vector<size_t> generateJacobIndices(size_t n);

		std::vector<size_t> generateInsertionOrder(const std::vector<size_t>& jac, size_t pendSize);

		//step 5 : insert pendant elements into main chain

		int binarySearchIndex(const std::deque<int>& mainChain, int value);

		//getters
		std::deque<int> getSortedDeque() const { return mainChain; }
		std::deque<int> getInputDeque() const { return _deq; }
		std::deque<std::pair<int,int> > getPairs() const { return pairs; }
		std::deque<int> getMainChain() const { return mainChain; }
		std::deque<int> getPendChain() const { return pendChain; }
		std::vector<size_t> getInsertionOrder() const { return insertionOrder; }

		//getters printes
		void printInputDeque() const;
		void printPairs() const;
		void printMainChain() const;
		void printPendChain() const;
		void printSortedDeque() const;
		void printJacobIndices() const;

};

#endif