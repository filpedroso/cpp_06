/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   functions.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 17:54:24 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/05 19:47:59 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "functions.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstddef>
#include <cstdlib>
#include <iostream>

Base	*generate(void)
{
	int	rand = std::rand() % 3;

	if (rand == 0)	return new A();
	if (rand == 1)	return new B();
	else			return new C();
}

void	identify(Base *p)
{
	if		(dynamic_cast<A*>(p))	std::cout << "A" << std::endl;
	else if	(dynamic_cast<B*>(p))	std::cout << "B" << std::endl;
	else if	(dynamic_cast<C*>(p))	std::cout << "C" << std::endl;
	else
		std::cout << "UNKNOWN" << std::endl;
}

void	identify(Base &p)
{
	try
	{
		(void)dynamic_cast<A&>(p);
		std::cout << "A" << std::endl;
		return ;
	}
	catch(...) {}

	try
	{
		(void)dynamic_cast<B&>(p);
		std::cout << "B" << std::endl;
		return ;
	}
	catch(...) {}

	try
	{
		(void)dynamic_cast<C&>(p);
		std::cout << "C" << std::endl;
		return ;
	}
	catch(...) {}
	std::cout << "UNKNOWN" << std::endl;
}
