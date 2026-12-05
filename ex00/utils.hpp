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

	// Strict decimal syntax: [+-] digits [. digits] [f, only after a dot]
	bool		parseNumberSyntax( const std::string& s, bool& hasDot, bool& hasSuffix, int& decimals );

	// s must have passed parseNumberSyntax. false when the value does not fit the type.
	bool		parseInt( const std::string& s, int& out );
	bool		parseFloat( const std::string& s, float& out );
	bool		parseDouble( const std::string& s, double& out );
}

#endif
