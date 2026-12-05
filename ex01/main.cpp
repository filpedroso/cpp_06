/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fpedroso <fpedroso@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 16:34:04 by fpedroso          #+#    #+#             */
/*   Updated: 2026/12/05 16:34:14 by fpedroso         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"
#include "Data.hpp"
#include <iostream>

int	main()
{
	Data	d;
	d.id	= 4242;
	d.type	= "jacare";

	Data	*ptr = &d;

	std::cout << "Data ID: " << d.id << std::endl;
	std::cout << "Data type: " << d.type << std::endl;
	std::cout << "Data address: " << &d << std::endl;
	std::cout << "Serializing..." << std::endl;

	uintptr_t	rawPtrNbr = Serializer::serialize(ptr);

	std::cout << "Address as int: " << rawPtrNbr << std::endl;

	std::cout << "Deserializing..." << std::endl;
	Data	*newPtr = Serializer::deserialize(rawPtrNbr);

	std::cout << "Int deserialized into address: " << newPtr << std::endl;
	std::cout << "Same address as original: " << (newPtr == ptr ? "yes" : "no") << std::endl;
	std::cout << "Checking members:" << std::endl;
	std::cout << "New object id: " << newPtr->id << std::endl;
	std::cout << "New object type: " << newPtr->type << std::endl;

}
