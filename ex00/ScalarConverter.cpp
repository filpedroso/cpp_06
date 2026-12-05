/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:23:02 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/04 22:30:05 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "ScalarConverter.hpp"
#include "utils.hpp"

#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>


enum Type	{ TYPE_CHAR, TYPE_INT, TYPE_FLOAT, TYPE_DOUBLE, TYPE_INVALID };
enum Status	{ STATUS_OK, STATUS_IMPOSSIBLE, STATUS_NON_DISPLAYABLE };

struct CharForm
{
	char	data;
	Status	status;		// OK / IMPOSSIBLE / NON_DISPLAYABLE
};

struct IntForm
{
	int		data;
	Status	status;		// OK / IMPOSSIBLE
};

struct FloatForm
{
	float	data;		// nan and inf live in the value itself
	Status	status;		// OK / IMPOSSIBLE
	int		precision;
};

struct DoubleForm
{
	double	data;		// char, int and float always fit: no status
	int		precision;
};

static const char* const	MSG_IMPOSSIBLE = "impossible";
static const char* const	MSG_NON_DISPLAYABLE = "Non displayable";

static Type			detectType( const std::string& s );
static bool			isCharLiteral( const std::string& s );
static CharForm		makeChar( const std::string& s );
static IntForm		makeInt( const std::string& s );
static FloatForm	makeFloat( const std::string& s );
static DoubleForm	makeDouble( const std::string& s );
static void			makeAllOthers( Type type, CharForm& c, IntForm& i, FloatForm& f, DoubleForm& d );
static void			fromChar( const CharForm& c, IntForm& i, FloatForm& f, DoubleForm& d );
static void			fromInt( const IntForm& i, CharForm& c, FloatForm& f, DoubleForm& d );
static void			fromFloat( const FloatForm& f, CharForm& c, IntForm& i, DoubleForm& d );
static void			fromDouble( const DoubleForm& d, CharForm& c, IntForm& i, FloatForm& f );
static Status		displayStatus( char c );
static void			printAll( const CharForm& c, const IntForm& i, const FloatForm& f, const DoubleForm& d );
static void			printImpossible( void );
static int			precisionOf( const std::string& s );
static bool			isNan( float value );
static bool			isNan( double value );
static bool			isInf( float value );
static bool			isInf( double value );
static std::string	formatFixed( float value, int precision );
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
	Type		type = detectType(literal);
	CharForm	charForm = CharForm();
	IntForm		intForm = IntForm();
	FloatForm	floatForm = FloatForm();
	DoubleForm	doubleForm = DoubleForm();

	if (type == TYPE_INVALID)
	{
		printImpossible();
		return ;
	}
	if (type == TYPE_CHAR)
		charForm = makeChar(literal);
	else if (type == TYPE_INT)
		intForm = makeInt(literal);
	else if (type == TYPE_FLOAT)
		floatForm = makeFloat(literal);
	else
		doubleForm = makeDouble(literal);
	makeAllOthers(type, charForm, intForm, floatForm, doubleForm);
	printAll(charForm, intForm, floatForm, doubleForm);
}


/* -------------------------------DETECTION---------------------------------- */

// Syntax AND range: a literal that does not fit its own type is TYPE_INVALID,
// except an integer too big for int, which is still a valid double.
static Type detectType( const std::string& s )
{
	bool	hasDot;
	bool	hasSuffix;
	int		decimals;
	int		i;
	float	f;
	double	d;

	if (s == "nanf" || s == "+inff" || s == "-inff")
		return TYPE_FLOAT;
	if (s == "nan" || s == "+inf" || s == "-inf")
		return TYPE_DOUBLE;
	if (isCharLiteral(s))
		return TYPE_CHAR;
	if (!utils::parseNumberSyntax(s, hasDot, hasSuffix, decimals))
		return TYPE_INVALID;
	if (hasSuffix)
		return utils::parseFloat(s, f) ? TYPE_FLOAT : TYPE_INVALID;
	if (hasDot)
		return utils::parseDouble(s, d) ? TYPE_DOUBLE : TYPE_INVALID;
	if (utils::parseInt(s, i))
		return TYPE_INT;
	return utils::parseDouble(s, d) ? TYPE_DOUBLE : TYPE_INVALID;
}

// 'c' as typed with quotes, or a lone non-digit character (the shell strips the quotes of 'c').
static bool isCharLiteral( const std::string& s )
{
	if (s.size() == 3 && s[0] == '\'' && s[2] == '\'')
		return true;
	return s.size() == 1 && !(s[0] >= '0' && s[0] <= '9') && utils::isPrintable(s[0]);
}


/* ------------------------STRING -> ACTUAL TYPE----------------------------- */

static CharForm makeChar( const std::string& s )
{
	CharForm	c;

	c.data = (s.size() == 3) ? s[1] : s[0];
	c.status = STATUS_OK;
	return c;
}

static IntForm makeInt( const std::string& s )
{
	IntForm	i;

	utils::parseInt(s, i.data);
	i.status = STATUS_OK;
	return i;
}

static FloatForm makeFloat( const std::string& s )
{
	FloatForm	f;

	f.status = STATUS_OK;
	f.precision = 1;
	if (s == "nanf")
		f.data = std::numeric_limits<float>::quiet_NaN();
	else if (s == "+inff")
		f.data = std::numeric_limits<float>::infinity();
	else if (s == "-inff")
		f.data = -std::numeric_limits<float>::infinity();
	else
	{
		utils::parseFloat(s, f.data);
		f.precision = precisionOf(s);
	}
	return f;
}

static DoubleForm makeDouble( const std::string& s )
{
	DoubleForm	d;

	d.precision = 1;
	if (s == "nan")
		d.data = std::numeric_limits<double>::quiet_NaN();
	else if (s == "+inf")
		d.data = std::numeric_limits<double>::infinity();
	else if (s == "-inf")
		d.data = -std::numeric_limits<double>::infinity();
	else
	{
		utils::parseDouble(s, d.data);
		d.precision = precisionOf(s);
	}
	return d;
}


/* ---------------------ACTUAL TYPE -> THE THREE OTHERS---------------------- */

static void makeAllOthers( Type type, CharForm& c, IntForm& i, FloatForm& f, DoubleForm& d )
{
	switch (type)
	{
		case TYPE_CHAR:
			fromChar(c, i, f, d);
			break ;
		case TYPE_INT:
			fromInt(i, c, f, d);
			break ;
		case TYPE_FLOAT:
			fromFloat(f, c, i, d);
			break ;
		case TYPE_DOUBLE:
			fromDouble(d, c, i, f);
			break ;
		default:
			break ;
	}
}

// A char fits in every other type.
static void fromChar( const CharForm& c, IntForm& i, FloatForm& f, DoubleForm& d )
{
	i.data = static_cast<int>(c.data);
	i.status = STATUS_OK;
	f.data = static_cast<float>(c.data);
	f.status = STATUS_OK;
	f.precision = 1;
	d.data = static_cast<double>(c.data);
	d.precision = 1;
}

static void fromInt( const IntForm& i, CharForm& c, FloatForm& f, DoubleForm& d )
{
	if (i.data < 0 || i.data > utils::ASCII_MAX)
		c.status = STATUS_IMPOSSIBLE;
	else
	{
		c.data = static_cast<char>(i.data);
		c.status = displayStatus(c.data);
	}
	f.data = static_cast<float>(i.data);
	f.status = STATUS_OK;
	f.precision = 1;
	d.data = static_cast<double>(i.data);
	d.precision = 1;
}

// Range checks come before each cast: casting an out-of-range float to char/int is undefined.
static void fromFloat( const FloatForm& f, CharForm& c, IntForm& i, DoubleForm& d )
{
	const float	asciiLimit = static_cast<float>(utils::ASCII_MAX + 1);
	const float	intMin = static_cast<float>(std::numeric_limits<int>::min());	// -2^31, exact
	const float	intLimit = -intMin;		// 2^31, exact (INT_MAX itself is not a float)

	if (isNan(f.data) || f.data <= -1.0f || f.data >= asciiLimit)
		c.status = STATUS_IMPOSSIBLE;
	else
	{
		c.data = static_cast<char>(f.data);
		c.status = displayStatus(c.data);
	}
	if (isNan(f.data) || f.data < intMin || f.data >= intLimit)
		i.status = STATUS_IMPOSSIBLE;
	else
	{
		i.data = static_cast<int>(f.data);
		i.status = STATUS_OK;
	}
	d.data = static_cast<double>(f.data);
	d.precision = f.precision;
}

static void fromDouble( const DoubleForm& d, CharForm& c, IntForm& i, FloatForm& f )
{
	const double	asciiLimit = static_cast<double>(utils::ASCII_MAX) + 1.0;
	const double	intMin = static_cast<double>(std::numeric_limits<int>::min());
	const double	intMax = static_cast<double>(std::numeric_limits<int>::max());
	const double	floatMax = static_cast<double>(std::numeric_limits<float>::max());

	if (isNan(d.data) || d.data <= -1.0 || d.data >= asciiLimit)
		c.status = STATUS_IMPOSSIBLE;
	else
	{
		c.data = static_cast<char>(d.data);
		c.status = displayStatus(c.data);
	}
	if (isNan(d.data) || d.data <= intMin - 1.0 || d.data >= intMax + 1.0)
		i.status = STATUS_IMPOSSIBLE;
	else
	{
		i.data = static_cast<int>(d.data);
		i.status = STATUS_OK;
	}
	// nan and inf convert to float as they are; only a finite double beyond float's range cannot.
	if (!isNan(d.data) && !isInf(d.data) && (d.data > floatMax || d.data < -floatMax))
		f.status = STATUS_IMPOSSIBLE;
	else
	{
		f.data = static_cast<float>(d.data);
		f.status = STATUS_OK;
	}
	f.precision = d.precision;
}

static Status displayStatus( char c )
{
	return utils::isPrintable(c) ? STATUS_OK : STATUS_NON_DISPLAYABLE;
}


/* ---------------------------------DISPLAY---------------------------------- */

static void printAll( const CharForm& c, const IntForm& i, const FloatForm& f, const DoubleForm& d )
{
	std::cout << "char: ";
	if (c.status == STATUS_OK)
		std::cout << "'" << c.data << "'";
	else if (c.status == STATUS_NON_DISPLAYABLE)
		std::cout << MSG_NON_DISPLAYABLE;
	else
		std::cout << MSG_IMPOSSIBLE;
	std::cout << std::endl;

	std::cout << "int: ";
	if (i.status == STATUS_OK)
		std::cout << i.data;
	else
		std::cout << MSG_IMPOSSIBLE;
	std::cout << std::endl;

	std::cout << "float: ";
	if (f.status == STATUS_IMPOSSIBLE)
		std::cout << MSG_IMPOSSIBLE;
	else if (isNan(f.data))
		std::cout << "nanf";
	else if (isInf(f.data))
		std::cout << (f.data > 0 ? "+inff" : "-inff");
	else
		std::cout << formatFixed(f.data, f.precision) << "f";
	std::cout << std::endl;

	std::cout << "double: ";
	if (isNan(d.data))
		std::cout << "nan";
	else if (isInf(d.data))
		std::cout << (d.data > 0 ? "+inf" : "-inf");
	else
		std::cout << formatFixed(d.data, d.precision);
	std::cout << std::endl;
}

static void printImpossible( void )
{
	std::cout << "char: " << MSG_IMPOSSIBLE << std::endl;
	std::cout << "int: " << MSG_IMPOSSIBLE << std::endl;
	std::cout << "float: " << MSG_IMPOSSIBLE << std::endl;
	std::cout << "double: " << MSG_IMPOSSIBLE << std::endl;
}


/* -------------------------------HELPERS------------------------------------ */

// As many decimals as the literal has (at least one), so 4.25 prints 4.25 and 42.0f prints 42.0f.
static int precisionOf( const std::string& s )
{
	bool	hasDot;
	bool	hasSuffix;
	int		decimals;

	utils::parseNumberSyntax(s, hasDot, hasSuffix, decimals);
	return decimals > 1 ? decimals : 1;
}

static bool isNan( float value )
{
	return value != value;
}

static bool isNan( double value )
{
	return value != value;
}

static bool isInf( float value )
{
	return value > std::numeric_limits<float>::max() || value < -std::numeric_limits<float>::max();
}

static bool isInf( double value )
{
	return value > std::numeric_limits<double>::max() || value < -std::numeric_limits<double>::max();
}

// A local stream, so std::cout's formatting flags are never changed.
static std::string formatFixed( float value, int precision )
{
	std::ostringstream	oss;

	oss << std::fixed << std::setprecision(precision) << value;
	return oss.str();
}

static std::string formatFixed( double value, int precision )
{
	std::ostringstream	oss;

	oss << std::fixed << std::setprecision(precision) << value;
	return oss.str();
}
