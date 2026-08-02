# Unit tests

Dependency-free C++98 unit tests for the exercises whose `main.cpp` demo exercised
the least of their own code.

## Running

```sh
cd tests
make test
```

Each binary prints one line per check and exits non-zero if any check failed.

## Coverage analysis

Line coverage was measured by building every exercise with `g++ --coverage` and
running its demo `main` with no arguments and no stdin, then aggregating `gcov`
output. The lowest results (excluding exercises whose `main` only prints a usage
message) were:

| Exercise | Line coverage from the demo `main` |
| --- | --- |
| CPP-Module-06/ex00 (`ScalarConverter`) | 3.1% |
| CPP-Module-09/ex00 (`BitcoinExchange`) | 11.8% |
| CPP-Module-09/ex01 (`RPN`) | 19.0% |
| CPP-Module-09/ex02 (`PmergeMe`) | 26.1% |

Those four are covered here. Measured on the class source files alone, the test
suites reach 92% (`ScalarConverter`), 76% (`BitcoinExchange`), 65% (`RPN`) and
70% (`PmergeMe`).

## Harness

`test_utils.hpp` provides the assertions (`expectEqual`, `expectTrue`,
`expectFalse`), a `CoutCapture` RAII helper that redirects `std::cout` so output
of classes that print can be asserted on, and a `TempFile` helper for fixtures.
