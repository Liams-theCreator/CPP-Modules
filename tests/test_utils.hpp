#ifndef TEST_UTILS_HPP
#define TEST_UTILS_HPP

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace testing
{
	inline int &failures()
	{
		static int count = 0;
		return count;
	}

	inline int &checks()
	{
		static int count = 0;
		return count;
	}

	inline void report(bool ok, const std::string &name, const std::string &detail)
	{
		checks()++;
		if (ok)
			std::cout << "  [ ok ] " << name << std::endl;
		else
		{
			failures()++;
			std::cout << "  [FAIL] " << name << std::endl;
			std::cout << "         " << detail << std::endl;
		}
	}

	template <typename T>
	std::string toString(const T &value)
	{
		std::ostringstream oss;
		oss << value;
		return oss.str();
	}

	template <typename T>
	void expectEqual(const T &actual, const T &expected, const std::string &name)
	{
		report(actual == expected, name,
			"expected <" + toString(expected) + "> but got <" + toString(actual) + ">");
	}

	inline void expectTrue(bool value, const std::string &name)
	{
		report(value, name, "expected true but got false");
	}

	inline void expectFalse(bool value, const std::string &name)
	{
		report(!value, name, "expected false but got true");
	}

	// Redirects std::cout into a buffer for the lifetime of the object.
	class CoutCapture
	{
		private:
			std::ostringstream buffer;
			std::streambuf *previous;

			CoutCapture(const CoutCapture &other);
			CoutCapture &operator=(const CoutCapture &other);
		public:
			CoutCapture() : previous(std::cout.rdbuf(buffer.rdbuf())) {}
			~CoutCapture() { std::cout.rdbuf(previous); }

			std::string str() const { return buffer.str(); }
	};

	// Creates a file that is removed again when the object goes out of scope.
	class TempFile
	{
		private:
			std::string path_;

			TempFile(const TempFile &other);
			TempFile &operator=(const TempFile &other);
		public:
			TempFile(const std::string &name, const std::string &content) : path_("/tmp/cppmodules_tests_" + name)
			{
				std::ofstream out(path_.c_str());
				out << content;
			}

			~TempFile() { std::remove(path_.c_str()); }

			const std::string &path() const { return path_; }
	};

	inline void suite(const std::string &name)
	{
		std::cout << name << std::endl;
	}

	inline int summary(const std::string &name)
	{
		std::cout << name << ": " << (checks() - failures()) << "/" << checks() << " checks passed" << std::endl;
		return failures() == 0 ? 0 : 1;
	}
}

#endif
