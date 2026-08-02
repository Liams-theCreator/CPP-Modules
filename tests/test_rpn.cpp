#include "../CPP-Module-09/ex01/RPN.hpp"
#include "test_utils.hpp"

using namespace testing;

static void expectValue(const std::string &expr, int expected)
{
	RPN calc;

	try
	{
		expectEqual(calc.evaluate(expr), expected, "evaluate(\"" + expr + "\")");
	}
	catch (const std::exception &e)
	{
		report(false, "evaluate(\"" + expr + "\")",
			std::string("unexpected exception: ") + e.what());
	}
}

static void expectThrow(const std::string &expr)
{
	RPN calc;

	try
	{
		int result = calc.evaluate(expr);
		report(false, "evaluate(\"" + expr + "\") throws",
			"no exception, returned " + toString(result));
	}
	catch (const std::exception &)
	{
		report(true, "evaluate(\"" + expr + "\") throws", "");
	}
}

int main()
{
	suite("RPN (CPP-Module-09/ex01)");

	expectValue("1 2 +", 3);
	expectValue("3 4 *", 12);
	expectValue("9 4 -", 5);
	expectValue("8 2 /", 4);
	expectValue("7 3 /", 2);
	expectValue("4 3 -", 1);
	expectValue("7", 7);
	expectValue("8 9 * 9 - 9 - 9 - 4 - 1 +", 42);
	expectValue("7 7 * 7 -", 42);
	expectValue("1 2 * 2 / 2 * 2 4 - +", 0);
	expectValue("  5   1 2 + 4 * + 3 -  ", 14);

	expectThrow("");
	expectThrow("   ");
	expectThrow("+");
	expectThrow("1 +");
	expectThrow("1 2");
	expectThrow("1 2 + +");
	expectThrow("8 0 /");
	expectThrow("12 2 +");
	expectThrow("(1 + 1)");
	expectThrow("1 2 %");
	expectThrow("a b +");
	expectThrow("-1 2 +");

	RPN original;
	RPN copy(original);
	RPN assigned;
	assigned = original;
	expectEqual(copy.evaluate("2 2 +"), 4, "copy constructed instance evaluates");
	expectEqual(assigned.evaluate("2 2 *"), 4, "assigned instance evaluates");

	return summary("RPN");
}
