/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 20:11:17 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/04 20:47:08 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

#include <iostream>

struct TestCase
{
	const char*	input;
	const char*	expected;
};

static void	runTests( void );
static void	printCase( int number, const TestCase& test );

// ./convert <literal>  -> what the subject asks
// ./convert            -> prints EXPECTED then ACTUAL for some cases

int main( int argc, char** argv )
{
	if (argc == 1)
	{
		runTests();
		return 0;
	}
	if (argc > 2)
	{
		std::cerr << "Usage: " << argv[0] << " <literal>" << std::endl;
		return 1;
	}
	ScalarConverter::convert(argv[1]);
	return 0;
}

static void runTests( void )
{
	const TestCase	tests[] = {
		// subject examples
		{ "0",
			"char: Non displayable\n"
			"int: 0\n"
			"float: 0.0f\n"
			"double: 0.0" },
		{ "nan",
			"char: impossible\n"
			"int: impossible\n"
			"float: nanf\n"
			"double: nan" },
		{ "42.0f",
			"char: '*'\n"
			"int: 42\n"
			"float: 42.0f\n"
			"double: 42.0" },
		// char, int, float, double
		{ "'a'",
			"char: 'a'\n"
			"int: 97\n"
			"float: 97.0f\n"
			"double: 97.0" },
		{ "-42",
			"char: impossible\n"
			"int: -42\n"
			"float: -42.0f\n"
			"double: -42.0" },
		{ "128",
			"char: impossible\n"
			"int: 128\n"
			"float: 128.0f\n"
			"double: 128.0" },
		{ "4.2f",
			"char: Non displayable\n"
			"int: 4\n"
			"float: 4.2f\n"
			"double: 4.2" },
		{ "-0.0f",
			"char: Non displayable\n"
			"int: 0\n"
			"float: -0.0f\n"
			"double: -0.0" },
		// overflows
		{ "2147483647",
			"char: impossible\n"
			"int: 2147483647\n"
			"float: 2147483648.0f\n"
			"double: 2147483647.0" },
		{ "2147483648",
			"char: impossible\n"
			"int: impossible\n"
			"float: 2147483648.0f\n"
			"double: 2147483648.0" },
		// pseudo-literals
		{ "+inff",
			"char: impossible\n"
			"int: impossible\n"
			"float: +inff\n"
			"double: +inf" },
		{ "-inf",
			"char: impossible\n"
			"int: impossible\n"
			"float: -inff\n"
			"double: -inf" },
		// invalid input
		{ "abc",
			"char: impossible\n"
			"int: impossible\n"
			"float: impossible\n"
			"double: impossible" },
		{ "42f",
			"char: impossible\n"
			"int: impossible\n"
			"float: impossible\n"
			"double: impossible" }
	};
	const int		count = sizeof(tests) / sizeof(tests[0]);

	for (int i = 0; i < count; ++i)
		printCase(i + 1, tests[i]);

	// Must NOT compile (private constructor): ScalarConverter s;
}

static void printCase( int number, const TestCase& test )
{
	std::cout << "===== [" << number << "] | convert(\"" << test.input << "\") =====" << std::endl;
	std::cout << "EXPECTED:" << std::endl << test.expected << std::endl;
	std::cout << "ACTUAL:" << std::endl;
	ScalarConverter::convert(test.input);
	std::cout << std::endl;
}
