#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : data(other.data) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
		data = other.data;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

static std::string trim(const std::string &s)
{
	std::string::size_type a = s.find_first_not_of(" \t\r\n");
	std::string::size_type b = s.find_last_not_of(" \t\r\n");
	if (a == std::string::npos)
		return "";
	return s.substr(a, b - a + 1);
}

static bool validDate(const std::string &d)
{
	if (d.size() != 10 || d[4] != '-' || d[7] != '-')
		return false;
	for (int i = 0; i < 10; ++i)
		if (i != 4 && i != 7 && (d[i] < '0' || d[i] > '9'))
			return false;

	int year = std::atoi(d.substr(0, 4).c_str());
	int month = std::atoi(d.substr(5, 2).c_str());
	int day = std::atoi(d.substr(8, 2).c_str());
	if (month < 1 || month > 12 || day < 1)
		return false;

	int maxDay[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	int limit = maxDay[month - 1];
	if (month == 2 && (year % 400 == 0 || (year % 100 != 0 && year % 4 == 0)))
		limit = 29;
	return day <= limit;
}

static bool isDataLine(const std::string &line)
{
	std::string::size_type bar = line.find('|');
	if (bar == std::string::npos)
		return false;
	return validDate(trim(line.substr(0, bar)));
}

static bool rateFor(const std::map<std::string, double> &data, const std::string &date, double &rate)
{
	std::map<std::string, double>::const_iterator it = data.lower_bound(date);
	if (it == data.end() || it->first != date)
	{
		if (it == data.begin())
			return false;
		--it;
	}
	rate = it->second;
	return true;
}

bool BitcoinExchange::GetDB(const std::string &path)
{
	std::ifstream file(path.c_str());
	if (!file.is_open())
	{
		std::cerr << "Error: could not open database " << path << "." << std::endl;
		return false;
	}

	std::string line;
	std::getline(file, line);
	while (std::getline(file, line))
	{
		if (trim(line).empty())
			continue;

		std::string::size_type c = line.find(',');
		std::string date = c == std::string::npos ? "" : trim(line.substr(0, c));
		std::istringstream iss;
		double rate;
		char extra;

		if (c != std::string::npos)
			iss.str(trim(line.substr(c + 1)));
		if (c == std::string::npos || !validDate(date) || !(iss >> rate) || (iss >> extra))
		{
			std::cerr << "Error: malformed database line => " << line << std::endl;
			return false;
		}
		data[date] = rate;
	}
	if (file.bad())
	{
		std::cerr << "Error: could not read database " << path << "." << std::endl;
		return false;
	}
	if (data.empty())
	{
		std::cerr << "Error: database " << path << " holds no exchange rate." << std::endl;
		return false;
	}
	return true;
}

bool BitcoinExchange::ProcessDB(const std::string &path) const
{
	std::ifstream file(path.c_str());
	if (!file.is_open())
	{
		std::cerr << "Error: could not open file." << std::endl;
		return false;
	}
	std::string line;
	std::getline(file, line);
	if (isDataLine(line))
	{
		file.clear();
		file.seekg(0);
	}

	while (std::getline(file, line))
	{
		std::string::size_type bar = line.find('|');
		std::string date = "";
		std::istringstream iss;
		double value;
		char extra;

		if (bar != std::string::npos)
		{
			date = trim(line.substr(0, bar));
			iss.str(trim(line.substr(bar + 1)));
		}

		double rate;

		if (bar == std::string::npos || !validDate(date) || !(iss >> value) || (iss >> extra))
			std::cout << "Error: bad input => " << line << std::endl;
		else if (value < 0)
			std::cout << "Error: not a positive number." << std::endl;
		else if (value > 1000)
			std::cout << "Error: too large a number." << std::endl;
		else if (!rateFor(data, date, rate))
			std::cout << "Error: no exchange rate known before " << date << "." << std::endl;
		else
			std::cout << date << " => " << value << " = " << value * rate << std::endl;
	}
	if (file.bad())
	{
		std::cerr << "Error: could not read " << path << "." << std::endl;
		return false;
	}
	return true;
}
