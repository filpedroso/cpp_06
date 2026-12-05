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

static bool parsePseudoLiteral( const std::string& s, double& value );
static bool parseCharLiteral( const std::string& s, double& value );
static bool isDigit( char c );
static bool parseNumberSyntax( const std::string& s, bool& hasDot, bool& hasSuffix, int& decimals );
static bool parseFloat( const std::string& s, double& value );
static bool parseDouble( const std::string& s, double& value );
static bool parseInt( const std::string& s, double& value );


bool utils::parseLiteral( const std::string& s, double& value, int& precision )
{
	bool	hasDot;
	bool	hasSuffix;
	int		decimals;

	precision = 1;
	if (parsePseudoLiteral(s, value) || parseCharLiteral(s, value))
		return true;
	if (!parseNumberSyntax(s, hasDot, hasSuffix, decimals))
		return false;
	if (decimals > precision)
		precision = decimals;
	if (hasSuffix)
		return parseFloat(s, value);
	if (hasDot)
		return parseDouble(s, value);
	return parseInt(s, value);
}

bool utils::isPrintable( int c )
{
	return c >= ' ' && c < ASCII_MAX;
}

/* ---- Detection and parsing: string -> value of the literal's type ---- */

static bool parsePseudoLiteral( const std::string& s, double& value )
{
	if (s == "nan" || s == "nanf")
		value = std::numeric_limits<double>::quiet_NaN();
	else if (s == "+inf" || s == "+inff")
		value = std::numeric_limits<double>::infinity();
	else if (s == "-inf" || s == "-inff")
		value = -std::numeric_limits<double>::infinity();
	else
		return false;
	return true;
}

// 'c' (as typed with quotes) or a lone non-digit character (the shell strips the quotes of 'c').
static bool parseCharLiteral( const std::string& s, double& value )
{
	char	c;

	if (s.size() == 3 && s[0] == '\'' && s[2] == '\'')
		c = s[1];
	else if (s.size() == 1 && !isDigit(s[0]) && utils::isPrintable(s[0]))
		c = s[0];
	else
		return false;
	value = static_cast<double>(c);
	return true;
}

static bool isDigit( char c )
{
	return c >= '0' && c <= '9';
}

// Strict decimal syntax
static bool parseNumberSyntax( const std::string& s, bool& hasDot, bool& hasSuffix, int& decimals )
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

// strtof is C++11: parse as double, check float's range, then narrow explicitly.
static bool parseFloat( const std::string& s, double& value )
{
	const double	max = static_cast<double>(std::numeric_limits<float>::max());
	double			d;

	if (!parseDouble(s, d) || d > max || d < -max)
		return false;
	value = static_cast<double>(static_cast<float>(d));
	return true;
}

// strtod stops at the trailing 'f' by itself. Overflow gives +-HUGE_VAL, i.e. beyond double's max.
static bool parseDouble( const std::string& s, double& value )
{
	const double	max = std::numeric_limits<double>::max();

	value = std::strtod(s.c_str(), NULL);
	return (value <= max) && (value >= -max);
}

// An integer too big for int is still a number: it goes through double so float/double lines work.
static bool parseInt( const std::string& s, double& value )
{
	long	l;

	errno = 0;
	l = std::strtol(s.c_str(), NULL, 10);
	if (errno == ERANGE
		|| l < static_cast<long>(std::numeric_limits<int>::min())
		|| l > static_cast<long>(std::numeric_limits<int>::max()))
		return parseDouble(s, value);
	value = static_cast<double>(static_cast<int>(l));
	return true;
}
