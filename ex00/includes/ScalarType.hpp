/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarType.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 19:07:57 by danslav1e         #+#    #+#             */
/*   Updated: 2026/07/01 19:16:50 by danslav1e        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCALAR_TYPE_HPP
#define SCALAR_TYPE_HPP

#include "ScalarConverter.hpp"

class ScalarType
{
	public:
		e_type _type;
		int _intValue;
		float _floatValue;
		double _doubleValue;

};

#endif