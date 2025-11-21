#include "PmergeVec.hpp"


/// ------------------------------------------------------------
/// vector implementation of Ford-Johnson sorting algorithm
/// ------------------------------------------------------------

Pmergevector::Pmergevector( std::vector<int> vec )
	: _vec(vec), hasStruggler(false), struggler(0) {}

Pmergevector::Pmergevector(const Pmergevector& other)
	: _vec(other._vec), pairs(other.pairs), mainChain(other.mainChain),
	  pendChain(other.pendChain), insertionOrder(other.insertionOrder),
	  jac(other.jac), hasStruggler(other.hasStruggler), struggler(other.struggler) {}
Pmergevector& Pmergevector::operator=(const Pmergevector& other) {
	if (this != &other) {
		_vec = other._vec;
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

Pmergevector::~Pmergevector() {}


void Pmergevector::fordJohnsonVector(){
	//step 1 : build pairs (bigger, smaller)
	// printInputVector();
	// std::cout << "---- Ford-Johnson Vector Sorting ----" << std::endl;
	pairs = makePairs(_vec);
	// std::cout << "After making pairs: " << std::endl;
	// printPairs();
	// strugller
	if (_vec.size() % 2 != 0) {
		hasStruggler = true;
		struggler = _vec.back();
	}
	// std::cout << "Has Struggler: " << hasStruggler << ", Struggler: " << struggler << std::endl;
	//step 2 : sort pairs based on bigger element
	sortPairs(pairs);
	// std::cout << "After sorting pairs based on bigger element: " << std::endl;
	// printPairs();
	// step 2.
	buildChains();
	// std::cout << "After building chains: " << std::endl;
	// printMainChain();
	// printPendChain();
	//step 3 : build main and pendant chains

	//step 4 : generate insertion order
	insertionSort(mainChain);
		//step 4.1 : generate Jacobsthal indices
	jac = generateJacobIndices(pendChain.size());
		//4.2  Then build insertion order
	insertionOrder = generateInsertionOrder(jac, pendChain.size());
	//step 5 : insert pendant elements into main chain
	for (size_t i = 0; i < insertionOrder.size(); ++i) {
		int pos = binarySearchIndex(mainChain, pendChain[insertionOrder[i]]);
		mainChain.insert(mainChain.begin() + pos, pendChain[insertionOrder[i]]);
	}
	// handle struggler
	if (hasStruggler) {
		int pos = binarySearchIndex(mainChain, struggler);
		mainChain.insert(mainChain.begin() + pos, struggler);
	}
	// main chain is now sorted
}

// step 1 : build pairs (bigger, smaller)
std::vector<std::pair<int,int> > Pmergevector::makePairs(const std::vector<int>& input){
	// to be implemented
	std::vector<std::pair<int,int> > pairs;
	for(size_t i = 0; i < input.size(); i += 2) {
		if (i + 1 < input.size()) {
			pairs.push_back(std::make_pair(input[i], input[i + 1]));
		}
	}

	return pairs;
}

// step 2 : sort pairs based on bigger element
void Pmergevector::sortPairs(std::vector< std::pair<int,int> >& pairs)
{
    for (std::vector< std::pair<int,int> >::iterator it = pairs.begin();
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
void Pmergevector::insertionSort(std::vector<int>& vec)
{
    for (size_t i = 1; i < vec.size(); ++i)
    {
        int key = vec[i];
        int j = i - 1;

        while (j >= 0 && vec[j] > key)
        {
            vec[j + 1] = vec[j];
            j--;
        }

        vec[j + 1] = key;
    }
}


// step 3: build main and pend

void Pmergevector::buildChains(){
		for(size_t i = 0; i < pairs.size(); ++i) {
			mainChain.push_back(pairs[i].second);
			pendChain.push_back(pairs[i].first);
		}
	}


// step 4: generate insertion order
	// step 4.1: generate jacobsthal indices

/// ------------------------------------------------------------
/// Jacobsthal sequence generator
/// J(0)=0, J(1)=1, J(n)=J(n-1) + 2*J(n-2)
/// ------------------------------------------------------------
std::vector<size_t> Pmergevector::generateJacobIndices(size_t n)
{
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

std::vector<size_t> Pmergevector::generateInsertionOrder(const std::vector<size_t>& jac, size_t pendSize)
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

int Pmergevector::binarySearchIndex(const std::vector<int>& mainChain, int value){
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






// ------------------------------------------------------------
//getter printers
// ------------------------------------------------------------
void Pmergevector::printInputVector() const {
	// std::cout << "Input Vector: ";
	for (size_t i = 0; i < _vec.size(); ++i) {
		std::cout << _vec[i] << " ";
	}
	std::cout << std::endl;
}
void Pmergevector::printPairs() const {
	// std::cout << "Pairs: ";
	for (size_t i = 0; i < pairs.size(); ++i) {
		std::cout << "(" << pairs[i].first << ", " << pairs[i].second << ") ";
	}
	std::cout << std::endl;
}
void Pmergevector::printMainChain() const {
	// std::cout << "Main Chain: ";
	for (size_t i = 0; i < mainChain.size(); ++i) {
		std::cout << mainChain[i] << " ";
	}
	std::cout << std::endl;
}
void Pmergevector::printPendChain() const {
	// std::cout << "Pendant Chain: ";
	for (size_t i = 0; i < pendChain.size(); ++i) {
		std::cout << pendChain[i] << " ";
	}
	std::cout << std::endl;
}
void Pmergevector::printInsertionOrder() const {
	// std::cout << "Insertion Order: ";
	for (size_t i = 0; i < insertionOrder.size(); ++i) {
		std::cout << insertionOrder[i] << " ";
	}
	std::cout << std::endl;
}
void Pmergevector::printJacobIndices() const {
	// std::cout << "Jacobsthal Indices: ";
	for (size_t i = 0; i < jac.size(); ++i) {
		std::cout << jac[i] << " ";
	}
	std::cout << std::endl;
}
