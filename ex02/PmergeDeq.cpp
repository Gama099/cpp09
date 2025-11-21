#include "PmergeDeq.hpp"

Pmergedeque::Pmergedeque( std::deque<int> deq ) : _deq(deq), hasStruggler(false), struggler(0) {
}
Pmergedeque::Pmergedeque(const Pmergedeque& other)
: _deq(other._deq), pairs(other.pairs), mainChain(other.mainChain),
  pendChain(other.pendChain), insertionOrder(other.insertionOrder),
  jac(other.jac), hasStruggler(other.hasStruggler), struggler(other.struggler) {
}
Pmergedeque& Pmergedeque::operator=(const Pmergedeque& other) {
	if (this != &other) {
		_deq = other._deq;
		pairs = other.pairs;
		mainChain = other.mainChain;
		pendChain = other.pendChain;
		insertionOrder = other.insertionOrder;
		jac = other.jac;
		hasStruggler = other.hasStruggler;
		struggler = other.struggler;
	}
	return *this;
}
Pmergedeque::~Pmergedeque() {}


void Pmergedeque::fordJohnsonDeque(){
	//step 1 : build pairs (bigger, smaller)
	pairs = makePairs(_deq);
	// strugller
	if (_deq.size() % 2 != 0) {
		hasStruggler = true;
		struggler = _deq.back();
	}
	//step 2 : sort pairs based on bigger element
	sortPairs(pairs);
	// step 2.
	buildChains();
	//step 3 : build main and pendant chains

	//step 4 : generate insertion order
	insertionSort(mainChain);
		//step 4.1 : generate Jacobsthal indices
	jac = generateJacobIndices(pendChain.size());
		//4.2  Then build insertion order
	insertionOrder = generateInsertionOrder(jac, pendChain.size());
	//step 5 : insert pendant elements into main chain
	for (size_t i = 0; i < insertionOrder.size(); ++i) {
		size_t pendIndex = insertionOrder[i];
		int valueToInsert = pendChain[pendIndex];
		int insertPos = binarySearchIndex(mainChain, valueToInsert);
		mainChain.insert(mainChain.begin() + insertPos, valueToInsert);
	}
	// handle struggler if exists
	if (hasStruggler) {
		int insertPos = binarySearchIndex(mainChain, struggler);
		mainChain.insert(mainChain.begin() + insertPos, struggler);
	}

	// main chain is now sorted
}

// step 1 : build pairs (bigger, smaller)
std::deque<std::pair<int,int> > Pmergedeque::makePairs(const std::deque<int>& input){
	std::deque<std::pair<int,int> > pairs;
	for(size_t i = 0; i < input.size(); i += 2) {
		if (i + 1 < input.size()) {
			pairs.push_back(std::make_pair(input[i], input[i + 1]));
		}
	}

	return pairs;
}

// step 2 : sort pairs based on bigger element
void Pmergedeque::sortPairs(std::deque< std::pair<int,int> >& pairs)
{
	for (std::deque< std::pair<int,int> >::iterator it = pairs.begin();
		 it != pairs.end(); ++it)
	{
		if (it->first < it->second)
		{
			int tmp = it->first;
			it->first = it->second;
			it->second = tmp;
		}
	}
}

void Pmergedeque::insertionSort(std::deque<int>& deq)
{
	for (size_t i = 1; i < deq.size(); ++i)
	{
		int key = deq[i];
		int j = i - 1;

		while (j >= 0 && deq[j] > key)
		{
			deq[j + 1] = deq[j];
			j--;
		}
		deq[j + 1] = key;
	}
}

// step 3: build main and pendant chains
void Pmergedeque::buildChains(){
	for (size_t i = 0; i < pairs.size(); ++i) {
		mainChain.push_back(pairs[i].first);
		pendChain.push_back(pairs[i].second);
	}
}

// step 4: generate Jacobsthal indices
std::vector<size_t> Pmergedeque::generateJacobIndices(size_t n){
	std::vector<size_t> jac;

	// generate Jacob numbers up to >= n
	size_t j0 = 0;
	size_t j1 = 1;
	jac.push_back(j0);
	jac.push_back(j1);

	while (jac[jac.size()-1] < n)
	{
		size_t next = j1 + 2 * j0;
		jac.push_back(next);
		j0 = j1;
		j1 = next;
	}

	return jac;
}

std::vector<size_t> Pmergedeque::generateInsertionOrder(const std::vector<size_t>& jac, size_t pendSize)
{
	std::vector<size_t> insertionOrder;
	std::vector<bool> inserted(pendSize, false);

	for (size_t i = 2; i < jac.size(); ++i)
	{
		size_t index = jac[i];
		if (index < pendSize && !inserted[index])
		{
			insertionOrder.push_back(index);
			inserted[index] = true;
		}
		// Insert elements between previous Jacobsthal and current
		size_t prevJac = jac[i - 1];
		for (size_t j = prevJac + 1; j < index && j < pendSize; ++j)
		{
			if (!inserted[j])
			{
				insertionOrder.push_back(j);
				inserted[j] = true;
			}
		}
	}
	// Insert any remaining elements
	for (size_t i = 0; i < pendSize; ++i)
	{
		if (!inserted[i])
		{
			insertionOrder.push_back(i);
			inserted[i] = true;
		}
	}

	return insertionOrder;
}

// step 5 : insert pendant elements into main chain
int Pmergedeque::binarySearchIndex(const std::deque<int>& mainChain, int value){
	int left = 0;
	int right = mainChain.size() - 1;

	while (left <= right) {
		int mid = left + (right - left) / 2;

		if (mainChain[mid] == value) {
			return mid;
		} else if (mainChain[mid] < value) {
			left = mid + 1;
		} else {
			right = mid - 1;
		}
	}
	return left; // insertion point
}

//getters

// std::deque<int> Pmergedeque::getSortedDeque() const { return mainChain; }
// std::deque<int> Pmergedeque::getInputDeque() const { return _deq; }
// std::deque<std::pair<int,int> > Pmergedeque::getPairs() const { return pairs; }
// std::deque<int> Pmergedeque::getMainChain() const { return mainChain; }
// std::deque<int> Pmergedeque::getPendChain() const { return pendChain; }
// std::vector<size_t> Pmergedeque::getInsertionOrder() const { return insertionOrder; }
//getters printes
void Pmergedeque::printInputDeque() const {
	std::cout << "[ ";
	for (size_t i = 0; i < _deq.size(); ++i) {
		std::cout << _deq[i] << " ";
	}
	std::cout << "]" << std::endl;
}
void Pmergedeque::printPairs() const {
	std::cout << "Pairs (bigger, smaller):" << std::endl;
	for (size_t i = 0; i < pairs.size(); ++i) {
		std::cout << "(" << pairs[i].first << ", " << pairs[i].second << ")" << std::endl;
	}
}

void Pmergedeque::printMainChain() const{
	std::cout << "Main Chain: [ ";
	for (size_t i = 0; i < mainChain.size(); ++i) {
		std::cout << mainChain[i] << " ";
	}
	std::cout << "]" << std::endl;
}

void Pmergedeque::printPendChain() const{
	std::cout << "Pendant Chain: [ ";
	for (size_t i = 0; i < pendChain.size(); ++i) {
		std::cout << pendChain[i] << " ";
	}
	std::cout << "]" << std::endl;
}

void Pmergedeque::printSortedDeque() const{
	// std::cout << "Sorted Deque: [ ";
	for (size_t i = 0; i < mainChain.size(); ++i) {
		std::cout << mainChain[i] << " ";
	}
	std::cout << "]" << std::endl;
}

void Pmergedeque::printJacobIndices() const{
	// std::cout << "Jacobsthal Indices: ";
	for (size_t i = 0; i < jac.size(); ++i) {
		std::cout << jac[i] << " ";
	}
	std::cout << std::endl;
}
