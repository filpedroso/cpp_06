/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:23:02 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/04 19:16:30 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include "utils.hpp"

#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>


static const char* const	IMPOSSIBLE = "impossible";
static const char* const	NON_DISPLAYABLE = "Non displayable";

static std::string	charToString( double value );
static std::string	intToString( double value );
static std::string	floatToString( double value, int precision );
static std::string	doubleToString( double value, int precision );
static bool			isNan( double value );
static bool			isInf( double value );
static std::string	formatFixed( double value, int precision );



ScalarConverter::ScalarConverter()
{
}

ScalarConverter::ScalarConverter( const ScalarConverter& )
{
}

ScalarConverter& ScalarConverter::operator=( const ScalarConverter& )
{
	return *this;
}

ScalarConverter::~ScalarConverter()
{
}

void ScalarConverter::convert( const std::string& literal )
{
	double	value = 0;
	int		precision = 1;

	if (!utils::parseLiteral(literal, value, precision))
	{
		std::cout << "char: " << IMPOSSIBLE << std::endl;
		std::cout << "int: " << IMPOSSIBLE << std::endl;
		std::cout << "float: " << IMPOSSIBLE << std::endl;
		std::cout << "double: " << IMPOSSIBLE << std::endl;
		return ;
	}
	std::cout << "char: " << charToString(value) << std::endl;
	std::cout << "int: " << intToString(value) << std::endl;
	std::cout << "float: " << floatToString(value, precision) << std::endl;
	std::cout << "double: " << doubleToString(value, precision) << std::endl;
}


/* -------------------------------HELPERS------------------------------------ */


static std::string charToString( double value )
{
	char	c;

	if (isNan(value) || value <= -1.0 || value >= utils::ASCII_MAX + 1.0)
		return IMPOSSIBLE;
	c = static_cast<char>(value);
	if (!utils::isPrintable(c))
		return NON_DISPLAYABLE;
	return std::string("'") + c + "'";
}

static std::string intToString( double value )
{
	std::ostringstream	oss;

	if (isNan(value)
		|| value <= static_cast<double>(std::numeric_limits<int>::min()) - 1.0
		|| value >= static_cast<double>(std::numeric_limits<int>::max()) + 1.0)
		return IMPOSSIBLE;
	oss << static_cast<int>(value);
	return oss.str();
}

static std::string floatToString( double value, int precision )
{
	const double	max = static_cast<double>(std::numeric_limits<float>::max());

	if (isNan(value))
		return "nanf";
	if (isInf(value))
		return value > 0 ? "+inff" : "-inff";
	if (value > max || value < -max)
		return IMPOSSIBLE;
	return formatFixed(static_cast<float>(value), precision) + "f";
}

static std::string doubleToString( double value, int precision )
{
	if (isNan(value))
		return "nan";
	if (isInf(value))
		return value > 0 ? "+inf" : "-inf";
	return formatFixed(value, precision);
}

static bool isNan( double value )
{
	return value != value;
}

static bool isInf( double value )
{
	return value > std::numeric_limits<double>::max() || value < -std::numeric_limits<double>::max();
}

static std::string formatFixed( double value, int precision )
{
	std::ostringstream	oss;

	oss << std::fixed << std::setprecision(precision) << value;
	return oss.str();
}
