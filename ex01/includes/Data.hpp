/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Data.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 19:15:00 by danslav1e         #+#    #+#             */
/*   Updated: 2026/08/08 12:27:24 by danslav1e        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DATA_HPP
#define DATA_HPP

#include <string>
#include <stdint.h>

struct Data
{
	std::string str;
	int n;
};

uintptr_t serialize(Data* ptr);
Data* deserialize(uintptr_t raw);

#endif
