/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/26 20:07:19 by danslav1e         #+#    #+#             */
/*   Updated: 2026/07/01 19:11:00 by danslav1e        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCALAR_CONVERTER_HPP
#define SCALAR_CONVERTER_HPP

#include <iostream>
#include <string>

enum e_type { CHAR, INT, FLOAT, DOUBLE, INVALID };

class ScalarConverter {
private:
public:
  ScalarConverter(void);                         // Default constructor
  ScalarConverter(const ScalarConverter &other); // Copy constructor
  ScalarConverter &
  operator=(const ScalarConverter &other); // Copy assignment operator
  ~ScalarConverter(void);                  // Destructor

  static void convert(const std::string &literal);
};

#endif
