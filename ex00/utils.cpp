/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:57:53 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/04 20:00:29 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "utils.hpp"

#include <cerrno>
#include <cstdlib>
#include <limits>


const int			utils::ASCII_MAX = 127;

static bool isDigit( char c );


bool utils::isPrintable( int c )
{
	return c >= ' ' && c < ASCII_MAX;
}

bool utils::parseNumberSyntax( const std::string& s, bool& hasDot, bool& hasSuffix, int& decimals )
{
	std::string::size_type	i = 0;
	int						intDigits = 0;

	hasDot = false;
	hasSuffix = false;
	decimals = 0;
	if (s.empty())
		return false;
	if (s[i] == '+' || s[i] == '-')
		++i;
	while (i < s.size() && isDigit(s[i]))
	{
		++i;
		++intDigits;
	}
	if (i < s.size() && s[i] == '.')
	{
		hasDot = true;
		++i;
		while (i < s.size() && isDigit(s[i]))
		{
			++i;
			++decimals;
		}
	}
	if (intDigits + decimals == 0)
		return false;
	if (i < s.size() && s[i] == 'f' && hasDot)
	{
		hasSuffix = true;
		++i;
	}
	return i == s.size();
}

bool utils::parseInt( const std::string& s, int& out )
{
	long	l;

	errno = 0;
	l = std::strtol(s.c_str(), NULL, 10);
	if (errno == ERANGE
		|| l < static_cast<long>(std::numeric_limits<int>::min())
		|| l > static_cast<long>(std::numeric_limits<int>::max()))
		return false;
	out = static_cast<int>(l);
	return true;
}

// strtof is C++11: parse as double, check float's range, then narrow explicitly.
bool utils::parseFloat( const std::string& s, float& out )
{
	const double	max = static_cast<double>(std::numeric_limits<float>::max());
	double			d;

	if (!parseDouble(s, d) || d > max || d < -max)
		return false;
	out = static_cast<float>(d);
	return true;
}

// strtod stops at the trailing 'f' by itself. Overflow gives +-HUGE_VAL, i.e. beyond double's max.
bool utils::parseDouble( const std::string& s, double& out )
{
	const double	max = std::numeric_limits<double>::max();

	out = std::strtod(s.c_str(), NULL);
	return (out <= max) && (out >= -max);
}

/* -------------------------------HELPERS------------------------------------ */

static bool isDigit( char c )
{
	return c >= '0' && c <= '9';
}
