/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:57:53 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/04 17:57:53 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_HPP
# define UTILS_HPP

#include <string>

namespace utils
{
	extern const int			ASCII_MAX;

	bool		isPrintable( int c );

	// string -> value (+ number of decimals to print); false if not a valid literal
	bool		parseLiteral( const std::string& s, double& value, int& precision );
}

#endif
