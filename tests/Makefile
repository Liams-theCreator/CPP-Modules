CPP = c++
FLAGS = -Werror -Wall -Wextra -std=c++98

BINARIES = test_scalarconverter test_rpn test_bitcoinexchange test_pmergeme

all: $(BINARIES)

test_scalarconverter: test_scalarconverter.cpp ../CPP-Module-06/ex00/ScalarConverter.cpp
	$(CPP) $(FLAGS) $^ -o $@

test_rpn: test_rpn.cpp ../CPP-Module-09/ex01/RPN.cpp
	$(CPP) $(FLAGS) $^ -o $@

test_bitcoinexchange: test_bitcoinexchange.cpp ../CPP-Module-09/ex00/BitcoinExchange.cpp
	$(CPP) $(FLAGS) $^ -o $@

test_pmergeme: test_pmergeme.cpp ../CPP-Module-09/ex02/PmergeMe.cpp
	$(CPP) $(FLAGS) $^ -o $@

test: all
	@status=0; \
	for binary in $(BINARIES); do ./$$binary || status=1; done; \
	exit $$status

clean:
	rm -f $(BINARIES)

fclean: clean

re: fclean all

.PHONY: all test clean fclean re
