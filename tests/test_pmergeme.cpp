#include "../CPP-Module-09/ex02/PmergeMe.hpp"
#include "test_utils.hpp"

#include <cstdlib>

using namespace testing;

// Extracts the sequence printed after the given label, e.g. "After:".
static std::string lineStartingWith(const std::string &output, const std::string &label)
{
	std::istringstream iss(output);
	std::string line;

	while (std::getline(iss, line))
	{
		if (line.compare(0, label.size(), label) == 0)
			return line;
	}
	return "";
}

static std::string runSorter(const std::vector<std::string> &args, bool &threw)
{
	std::vector<char *> argv;
	std::vector<std::vector<char> > storage(args.size() + 1);

	storage[0] = std::vector<char>(std::string("PmergeMe").begin(), std::string("PmergeMe").end());
	storage[0].push_back('\0');
	argv.push_back(&storage[0][0]);
	for (size_t i = 0; i < args.size(); ++i)
	{
		storage[i + 1] = std::vector<char>(args[i].begin(), args[i].end());
		storage[i + 1].push_back('\0');
		argv.push_back(&storage[i + 1][0]);
	}

	PmergeMe sorter;
	CoutCapture capture;

	threw = false;
	try
	{
		sorter.run(static_cast<int>(argv.size()), &argv[0]);
	}
	catch (const std::exception &)
	{
		threw = true;
	}
	return capture.str();
}

static std::vector<std::string> split(const std::string &input)
{
	std::vector<std::string> tokens;
	std::istringstream iss(input);
	std::string token;

	while (iss >> token)
		tokens.push_back(token);
	return tokens;
}

static void expectSorted(const std::string &input, const std::string &expected)
{
	bool threw = false;
	std::string output = runSorter(split(input), threw);

	if (threw)
	{
		report(false, "sort \"" + input + "\"", "unexpected exception");
		return;
	}
	expectEqual(lineStartingWith(output, "After:"), "After: " + expected, "sort \"" + input + "\"");
	expectEqual(lineStartingWith(output, "Before:"), "Before: " + input, "echo input \"" + input + "\"");
	expectTrue(lineStartingWith(output, "Time to process a range of ").find("std::vector") != std::string::npos,
		"reports std::vector timing for \"" + input + "\"");
	expectTrue(output.find("std::deque") != std::string::npos,
		"reports std::deque timing for \"" + input + "\"");
}

static void expectRejected(const std::string &input, const std::string &name)
{
	bool threw = false;

	runSorter(split(input), threw);
	expectTrue(threw, name);
}

int main()
{
	suite("PmergeMe (CPP-Module-09/ex02)");

	expectSorted("1", "1");
	expectSorted("2 1", "1 2");
	expectSorted("1 2", "1 2");
	expectSorted("3 5 9 7 4", "3 4 5 7 9");
	expectSorted("5 4 3 2 1", "1 2 3 4 5");
	expectSorted("1 2 3 4 5 6", "1 2 3 4 5 6");
	expectSorted("11 3 7 1 9 5 13 2", "1 2 3 5 7 9 11 13");
	expectSorted("0 2147483647 42", "0 42 2147483647");

	expectRejected("-1", "rejects negative numbers");
	expectRejected("2147483648", "rejects numbers above INT_MAX");
	expectRejected("abc", "rejects non numeric arguments");
	expectRejected("3 4x", "rejects arguments with trailing characters");
	expectRejected("3 3", "rejects duplicates");

	// Larger randomised inputs, compared against std::sort.
	for (int run = 0; run < 5; ++run)
	{
		std::vector<int> values;
		std::vector<std::string> args;
		std::srand(run + 1);
		while (values.size() < 101)
		{
			int candidate = std::rand() % 10000;
			if (std::find(values.begin(), values.end(), candidate) == values.end())
			{
				values.push_back(candidate);
				args.push_back(toString(candidate));
			}
		}

		std::vector<int> expected = values;
		std::sort(expected.begin(), expected.end());
		std::string joined;
		for (size_t i = 0; i < expected.size(); ++i)
			joined += (i ? " " : "") + toString(expected[i]);

		bool threw = false;
		std::string output = runSorter(args, threw);
		expectFalse(threw, "sorts 101 unique values without throwing (run " + toString(run) + ")");
		expectEqual(lineStartingWith(output, "After:"), "After: " + joined,
			"sorts 101 unique values like std::sort (run " + toString(run) + ")");
	}

	return summary("PmergeMe");
}
