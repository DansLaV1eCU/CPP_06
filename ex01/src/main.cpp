/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 19:15:00 by danslav1e         #+#    #+#             */
/*   Updated: 2026/11/25 20:05:55 by danslav1e        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"
#include <iostream>

int main(void)
{
	Data data;
	data.str = "Hello, World!";
	data.n = 42;

	std::cout << "Original data:" << std::endl;
	std::cout << "  str: " << data.str << std::endl;
	std::cout << "  n: " << data.n << std::endl;

	uintptr_t raw = Serializer::serialize(&data);
	std::cout << "\nSerialized: " << raw << std::endl;

	Data* ptr = Serializer::deserialize(raw);
	std::cout << "\nDeserialized data:" << std::endl;
	std::cout << "  str: " << ptr->str << std::endl;
	std::cout << "  n: " << ptr->n << std::endl;

	if (ptr == &data)
		std::cout << "\nPointers match!" << std::endl;
	else
		std::cout << "\nPointers do NOT match!" << std::endl;

	return (0);
}
