/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Data.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:36:54 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/05 16:55:33 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DATA_HPP
# define DATA_HPP

#include <string>

struct Data
{
	int			id;
	std::string	type;

	Data();
	Data( const Data& other );
	Data& operator=( const Data& other );
	~Data();
};


#endif
