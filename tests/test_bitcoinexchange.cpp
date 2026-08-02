#include "../CPP-Module-09/ex00/BitcoinExchange.hpp"
#include "test_utils.hpp"

using namespace testing;

static const char *databaseCsv =
	"date,exchange_rate\n"
	"2009-01-02,0.5\n"
	"2011-01-03,0.3\n"
	"2012-01-11,7.1\n";

static std::string process(const BitcoinExchange &btc, const std::string &name, const std::string &content)
{
	TempFile input(name, content);
	CoutCapture capture;

	btc.ProcessDB(input.path());
	return capture.str();
}

int main()
{
	suite("BitcoinExchange (CPP-Module-09/ex00)");

	BitcoinExchange empty;
	expectFalse(empty.GetDB("/tmp/cppmodules_tests_missing_database.csv"),
		"GetDB returns false for a missing database");

	TempFile database("database.csv", databaseCsv);
	BitcoinExchange btc;
	expectTrue(btc.GetDB(database.path()), "GetDB returns true for a readable database");

	expectEqual(process(btc, "exact.txt", "date | value\n2011-01-03 | 2\n"),
		std::string("2011-01-03 => 2 = 0.6\n"),
		"uses the rate of an exact date match");

	expectEqual(process(btc, "earlier.txt", "date | value\n2011-06-01 | 10\n"),
		std::string("2011-06-01 => 10 = 3\n"),
		"falls back to the closest earlier date");

	expectEqual(process(btc, "before_db.txt", "date | value\n2008-01-01 | 4\n"),
		std::string("2008-01-01 => 4 = 2\n"),
		"uses the first entry for dates before the database starts");

	expectEqual(process(btc, "after_db.txt", "date | value\n2020-05-05 | 1\n"),
		std::string("2020-05-05 => 1 = 7.1\n"),
		"uses the last entry for dates after the database ends");

	expectEqual(process(btc, "float.txt", "date | value\n2012-01-11 | 0.5\n"),
		std::string("2012-01-11 => 0.5 = 3.55\n"),
		"accepts fractional values");

	expectEqual(process(btc, "zero.txt", "date | value\n2011-01-03 | 0\n"),
		std::string("2011-01-03 => 0 = 0\n"),
		"accepts a zero value");

	expectEqual(process(btc, "limit.txt", "date | value\n2011-01-03 | 1000\n"),
		std::string("2011-01-03 => 1000 = 300\n"),
		"accepts the maximum allowed value");

	expectEqual(process(btc, "negative.txt", "date | value\n2011-01-03 | -1\n"),
		std::string("Error: not a positive number.\n"),
		"rejects negative values");

	expectEqual(process(btc, "too_large.txt", "date | value\n2011-01-03 | 1001\n"),
		std::string("Error: too large a number.\n"),
		"rejects values above 1000");

	expectEqual(process(btc, "no_separator.txt", "date | value\n2011-01-03 2\n"),
		std::string("Error: bad input => 2011-01-03 2\n"),
		"rejects lines without a separator");

	expectEqual(process(btc, "bad_value.txt", "date | value\n2011-01-03 | abc\n"),
		std::string("Error: bad input => 2011-01-03 | abc\n"),
		"rejects non numeric values");

	expectEqual(process(btc, "trailing.txt", "date | value\n2011-01-03 | 1 2\n"),
		std::string("Error: bad input => 2011-01-03 | 1 2\n"),
		"rejects values with trailing characters");

	expectEqual(process(btc, "bad_dates.txt",
			"date | value\n"
			"2011-13-01 | 1\n"
			"2011-00-01 | 1\n"
			"2011-01-32 | 1\n"
			"2011-02-29 | 1\n"
			"2011-1-1 | 1\n"
			"20110101 | 1\n"),
		std::string(
			"Error: bad input => 2011-13-01 | 1\n"
			"Error: bad input => 2011-00-01 | 1\n"
			"Error: bad input => 2011-01-32 | 1\n"
			"Error: bad input => 2011-02-29 | 1\n"
			"Error: bad input => 2011-1-1 | 1\n"
			"Error: bad input => 20110101 | 1\n"),
		"rejects malformed and impossible dates");

	expectEqual(process(btc, "leap.txt", "date | value\n2012-02-29 | 1\n2011-01-03 | 1\n"),
		std::string("2012-02-29 => 1 = 7.1\n2011-01-03 => 1 = 0.3\n"),
		"accepts the 29th of February on leap years");

	expectEqual(process(btc, "no_header.txt", "2011-01-03 | 2\n"),
		std::string("2011-01-03 => 2 = 0.6\n"),
		"processes the first line when the file has no header");

	{
		BitcoinExchange copy(btc);
		BitcoinExchange assigned;
		assigned = btc;
		expectEqual(process(copy, "copy.txt", "date | value\n2011-01-03 | 2\n"),
			std::string("2011-01-03 => 2 = 0.6\n"),
			"copy constructed instance keeps the database");
		expectEqual(process(assigned, "assigned.txt", "date | value\n2011-01-03 | 2\n"),
			std::string("2011-01-03 => 2 = 0.6\n"),
			"assigned instance keeps the database");
	}

	return summary("BitcoinExchange");
}
