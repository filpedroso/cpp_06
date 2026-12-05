/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Data.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:36:54 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/05 16:55:33 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Data.hpp"

Data::Data() : id(0), type()
{
}

Data::Data( const Data& other ) : id(other.id), type(other.type)
{
}

Data& Data::operator=( const Data& other )
{
	if (this != &other)
	{
		id = other.id;
		type = other.type;
	}
	return *this;
}

Data::~Data()
{
}
