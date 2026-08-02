#include "../CPP-Module-06/ex00/ScalarConverter.hpp"
#include "test_utils.hpp"

using namespace testing;

static std::string convert(const std::string &input)
{
	CoutCapture capture;
	ScalarConverter::converter(input);
	return capture.str();
}

static void expectConversion(const std::string &input, const std::string &expected)
{
	expectEqual(convert(input), expected, "convert(\"" + input + "\")");
}

int main()
{
	suite("ScalarConverter (CPP-Module-06/ex00)");

	expectConversion("a",
		"char: 'a'\nint: 97\nfloat: 97.0f\ndouble: 97.0\n");
	expectConversion("*",
		"char: '*'\nint: 42\nfloat: 42.0f\ndouble: 42.0\n");
	expectConversion("42",
		"char: '*'\nint: 42\nfloat: 42.0f\ndouble: 42.0\n");
	expectConversion("+42",
		"char: '*'\nint: 42\nfloat: 42.0f\ndouble: 42.0\n");
	expectConversion("0",
		"char: Non displayable\nint: 0\nfloat: 0.0f\ndouble: 0.0\n");
	expectConversion("-1",
		"char: impossible\nint: -1\nfloat: -1.0f\ndouble: -1.0\n");
	expectConversion("200",
		"char: impossible\nint: 200\nfloat: 200.0f\ndouble: 200.0\n");
	expectConversion("42.5",
		"char: '*'\nint: 42\nfloat: 42.5f\ndouble: 42.5\n");
	expectConversion("42.5f",
		"char: '*'\nint: 42\nfloat: 42.5f\ndouble: 42.5\n");

	expectConversion("nan",
		"char: impossible\nint: impossible\nfloat: nanf\ndouble: nan\n");
	expectConversion("nanf",
		"char: impossible\nint: impossible\nfloat: nanf\ndouble: nan\n");
	expectConversion("+inf",
		"char: impossible\nint: impossible\nfloat: +inff\ndouble: +inf\n");
	expectConversion("+inff",
		"char: impossible\nint: impossible\nfloat: +inff\ndouble: +inf\n");
	expectConversion("-inf",
		"char: impossible\nint: impossible\nfloat: -inff\ndouble: -inf\n");
	expectConversion("-inff",
		"char: impossible\nint: impossible\nfloat: -inff\ndouble: -inf\n");

	const std::string impossible =
		"char: impossible\nint: impossible\nfloat: impossible\ndouble: impossible\n";
	expectConversion("hello", impossible);
	expectConversion("4a2", impossible);
	// A lone sign is a single printable character, so it converts as a char.
	expectConversion("-", "char: '-'\nint: 45\nfloat: 45.0f\ndouble: 45.0\n");
	expectConversion("+", "char: '+'\nint: 43\nfloat: 43.0f\ndouble: 43.0\n");
	expectConversion("--", impossible);
	expectConversion("42f", impossible);
	expectConversion("1.2.3", "char: Non displayable\nint: 1\nfloat: 1.2f\ndouble: 1.2\n");

	return summary("ScalarConverter");
}
