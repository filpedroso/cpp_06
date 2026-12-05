/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:54:45 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/05 17:54:45 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include "functions.hpp"
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

static void	runCase(int n, const std::string &title, const std::string &expected, Base *obj);

int	main(void)
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));

	A		a;
	B		b;
	C		c;
	Base	base;

	runCase(1, "identify(A)",
		"identify(Base*): A\n"
		"identify(Base&): A", &a);
	runCase(2, "identify(B)",
		"identify(Base*): B\n"
		"identify(Base&): B", &b);
	runCase(3, "identify(C)",
		"identify(Base*): C\n"
		"identify(Base&): C", &c);
	runCase(4, "identify(plain Base)",
		"identify(Base*): an informative message, not A, B or C\n"
		"identify(Base&): an informative message, not A, B or C", &base);
	runCase(5, "identify(NULL pointer)",
		"identify(Base*): an informative message, no crash", NULL);

	for (int i = 6; i <= 12; i++)
	{
		Base	*generated = generate();

		runCase(i, "generate()",
			"identify(Base*) and identify(Base&) print the same letter, A, B or C",
			generated);
		delete generated;
	}
	return (0);
}

static void	runCase(int n, const std::string &title, const std::string &expected, Base *obj)
{
	std::cout << "===== [" << n << "] | " << title << " =====" << std::endl;
	std::cout << "EXPECTED:" << std::endl;
	std::cout << expected << std::endl;
	std::cout << "ACTUAL:" << std::endl;
	std::cout << "identify(Base*): ";
	identify(obj);
	if (obj != NULL)
	{
		std::cout << "identify(Base&): ";
		identify(*obj);
	}
	std::cout << std::endl;
}
