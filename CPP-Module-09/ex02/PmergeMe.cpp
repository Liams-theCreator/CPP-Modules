#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}
PmergeMe::PmergeMe(const PmergeMe &other) : vec(other.vec), deq(other.deq) {}
PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        vec = other.vec;
        deq = other.deq;
    }
    return *this;
}
PmergeMe::~PmergeMe() {}

void PmergeMe::parse(int ac, char **av)
{
    for (int i = 1; i < ac; i++)
    {
        std::istringstream iss(av[i]);
		long n;
		char extra;

		if (!(iss >> n) || (iss >> extra) || n < 0 || n > INT_MAX)
			throw std::runtime_error("Error");
		if (std::find(vec.begin(), vec.end(), static_cast<int>(n)) != vec.end())
			throw std::runtime_error("Error");

		vec.push_back(static_cast<int>(n));
		deq.push_back(static_cast<int>(n));
    }
}

template <typename PairContainer, typename Container>
static PairContainer makePairs(const Container &input)
{
	PairContainer pairs;
	for (size_t i = 0; i + 1 < input.size(); i += 2)
	{
		int big = input[i];
		int small = input[i + 1];
		if (small > big)
		{
			big = input[i + 1];
			small = input[i];
		}
		pairs.push_back(std::make_pair(big, small));
	}
	return pairs;
}

template <typename Container, typename PairContainer>
static Container getWinners(const PairContainer &pairs)
{
	Container winners;
	for (size_t i = 0; i < pairs.size(); ++i)
		winners.push_back(pairs[i].first);
	return winners;
}

template <typename Container, typename PairContainer>
static Container orderPend(const Container &sortedWinners, const PairContainer &pairs)
{
	Container pendChain;
	for (size_t i = 0; i < sortedWinners.size(); ++i)
	{
		for (size_t j = 0; j < pairs.size(); ++j)
		{
			if (pairs[j].first == sortedWinners[i])
			{
				pendChain.push_back(pairs[j].second);
				break;
			}
		}
	}
	return pendChain;
}

static std::vector<size_t> generateSeq(size_t n)
{
    std::vector<size_t> order;
    size_t Prev = 1;
    size_t Curr = 3;

    while (Prev < n)
    {
        size_t Start = Curr;
        if (Start > n)
            Start = n;
		
        for (size_t i = Start; i > Prev; --i)
            order.push_back(i - 1);

        size_t Next = Curr + 2 * Prev;
        Prev = Curr;
        Curr = Next;
    }
    return order;
}

template <typename Container, typename PairContainer>
static void mergeInsert(Container &input)
{
	if (input.size() < 2)
		return;

	int leftover = 0;
	bool hasLeftover = false;
	if (input.size() % 2 == 1)
	{
		hasLeftover = true;
		leftover = input.back();
	}

	PairContainer pairs = makePairs<PairContainer>(input);
	Container winners = getWinners<Container>(pairs);

	mergeInsert<Container, PairContainer>(winners);

	Container mainChain = winners;
	Container pendChain = orderPend(winners, pairs);

	mainChain.insert(mainChain.begin(), pendChain[0]);
	std::vector<size_t> order = generateSeq(pendChain.size());

	for (size_t i = 0; i < order.size(); ++i)
	{
		size_t idx = order[i];
		int value = pendChain[idx];
		typename Container::iterator bound = std::lower_bound(mainChain.begin(), mainChain.end(), winners[idx]);
		typename Container::iterator pos = std::lower_bound(mainChain.begin(), bound, value);
		mainChain.insert(pos, value);
	}

	if (hasLeftover)
	{
		typename Container::iterator pos = std::lower_bound(mainChain.begin(), mainChain.end(), leftover);
		mainChain.insert(pos, leftover);
	}

	input = mainChain;
}

void PmergeMe::sortVector()
{
	mergeInsert<std::vector<int>, std::vector<std::pair<int, int> > >(vec);
}

void PmergeMe::sortDeque()
{
	mergeInsert<std::deque<int>, std::deque<std::pair<int, int> > >(deq);
}

static double nowMicro()
{
	struct timeval tv;
	gettimeofday(&tv, NULL);
	return tv.tv_sec * 1000000.0 + tv.tv_usec;
}

void PmergeMe::run(int ac, char **av)
{
	parse(ac, av);

	std::cout << "Before:";
	for (size_t i = 0; i < vec.size(); ++i)
		std::cout << " " << vec[i];
	std::cout << std::endl;

	double startVec = nowMicro();
	sortVector();
	double endVec = nowMicro();

	double startDeq = nowMicro();
	sortDeque();
	double endDeq = nowMicro();

	std::cout << "After:";
	for (size_t i = 0; i < vec.size(); ++i)
		std::cout << " " << vec[i];
	std::cout << std::endl;
	std::cout << "Time to process a range of " << vec.size() << " elements with std::vector : " << (endVec - startVec) << " us" << std::endl;
	std::cout << "Time to process a range of " << deq.size() << " elements with std::deque  : " << (endDeq - startDeq) << " us" << std::endl;
}
