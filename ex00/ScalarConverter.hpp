/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 13:44:15 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/05 15:30:05 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCALARCONVERTER_HPP
# define SCALARCONVERTER_HPP

#include <string>


class ScalarConverter
{
    private:
        ScalarConverter();
        ~ScalarConverter();
        ScalarConverter( const ScalarConverter& other );
        ScalarConverter& operator=( const ScalarConverter& s );

    public:
        static void convert( const std::string& literal );
};


enum Type	
{
	TYPE_CHAR,
	TYPE_INT,
	TYPE_FLOAT,
	TYPE_DOUBLE,
	TYPE_INVALID
};

enum Status
{
	STATUS_OK,
	STATUS_IMPOSSIBLE,
	STATUS_NON_DISPLAYABLE
};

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

static const char* const	MSG_IMPOSSIBLE		= "impossible";
static const char* const	MSG_NON_DISPLAYABLE	= "Non displayable";

#endif
