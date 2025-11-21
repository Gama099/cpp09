#include <iostream>
#include <vector>
#include <algorithm> // only for lower_bound in debug version, but we replace with hand-written binary search
#include <cstdlib>

/// ------------------------------------------------------------
/// NOTE: std::lower_bound is NOT allowed in C++98 for this task,
/// so we implement our own binary search to find insertion index.
/// ------------------------------------------------------------
size_t binarySearchInsert(const std::vector<int> &v, int value)
{
    size_t left = 0;
    size_t right = v.size();
    while (left < right)
    {
        size_t mid = (left + right) / 2;
        if (v[mid] < value)
            left = mid + 1;
        else
            right = mid;
    }
    return left; // position where value must be inserted
}

/// ------------------------------------------------------------
/// Jacobsthal sequence generator
/// J(0)=0, J(1)=1, J(n)=J(n-1) + 2*J(n-2)
/// ------------------------------------------------------------
std::vector<size_t> generateJacobIndices(size_t n)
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

/// ------------------------------------------------------------
/// Recursively apply Ford–Johnson sort
/// ------------------------------------------------------------
std::vector<int> fordJohnsonSort(const std::vector<int> &input)
{
    size_t n = input.size();
    if (n <= 1)
        return input;

    // -------------------------------
    // STEP 1: Pairing (winner, loser)
    // -------------------------------
    std::vector<int> winners;
    std::vector<int> losers;

    size_t i = 0;
    for (; i + 1 < n; i += 2)
    {
        int a = input[i];
        int b = input[i+1];
        if (a >= b)
        {
            winners.push_back(a);
            losers.push_back(b);
        }
        else
        {
            winners.push_back(b);
            losers.push_back(a);
        }
    }

    // Struggler: last unpaired element (if n is odd)
    bool hasStruggler = (n % 2 != 0);
    int struggler = 0;
    if (hasStruggler)
        struggler = input[n-1];

    // -----------------------------------------------
    // STEP 2: Recursively sort winners
    // -----------------------------------------------
    std::vector<int> mainChain = fordJohnsonSort(winners);
    std::vector<int> pend = losers; // still unsorted

    // -----------------------------------------------
    // STEP 3: Insert pend elements in special order
    // -----------------------------------------------

    std::vector<size_t> jac = generateJacobIndices(pend.size());
    std::vector<size_t> insertionOrder;

    // Jacob insertion order:
    // Take jac numbers IF < pend.size()
    for (size_t j = 0; j < jac.size(); ++j)
    {
        if (jac[j] < pend.size())
            insertionOrder.push_back(jac[j]);
    }

	std::cout << "Jacob Indices: ";
	for (size_t j = 0; j < insertionOrder.size(); ++j)
		std::cout << insertionOrder[j] << " ";
	std::cout << std::endl;

    // Then add indices that were NOT included yet
    for (size_t k = 0; k < pend.size(); ++k)
    {
        bool exists = false;
        for (size_t x = 0; x < insertionOrder.size(); ++x)
            if (insertionOrder[x] == k)
                exists = true;

        if (!exists)
            insertionOrder.push_back(k);
    }

	std::cout << "Final Insertion Order: ";
	for (size_t j = 0; j < insertionOrder.size(); ++j)
		std::cout << insertionOrder[j] << " ";
	std::cout << std::endl;

    // -----------------------------------------------
    // Actual insertion using binary search
    // -----------------------------------------------
    for (size_t x = 0; x < insertionOrder.size(); ++x)
    {
        size_t idx = insertionOrder[x];
        int val = pend[idx];

        size_t pos = binarySearchInsert(mainChain, val);
        mainChain.insert(mainChain.begin() + pos, val);
    }

    // -----------------------------------------------
    // STEP 4: Insert struggler (if exists)
    // -----------------------------------------------
    if (hasStruggler)
    {
        size_t pos = binarySearchInsert(mainChain, struggler);
        mainChain.insert(mainChain.begin() + pos, struggler);
    }

    return mainChain;
}

/// ------------------------------------------------------------
/// MAIN: example usage
/// ------------------------------------------------------------
int main()
{
    int arr[] = {7, 8, 27, -100, -11, -46, -2, -53, 0};
    size_t n = sizeof(arr) / sizeof(arr[0]);

    std::vector<int> v(arr, arr + n);

    std::vector<int> sorted = fordJohnsonSort(v);

    std::cout << "Sorted result: ";
    for (size_t i = 0; i < sorted.size(); ++i)
        std::cout << sorted[i] << " ";
    std::cout << std::endl;

    return 0;
}
