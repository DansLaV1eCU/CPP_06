/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: llupache <llupache@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/26 20:30:13 by danslav1e         #+#    #+#             */
/*   Updated: 2026/12/14 19:00:39 by llupache         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <cstddef>
#include <cctype>
#include <cstdlib>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <limits>

// Default constructor
ScalarConverter::ScalarConverter( void ) {
}

// Copy constructor
ScalarConverter::ScalarConverter( const ScalarConverter &other ) {
  *this = other;
}

// Copy assignment operator
ScalarConverter &ScalarConverter::operator=( const ScalarConverter &other ) {
  if ( this != &other ) {
  }
  return ( *this );
}

// Destructor
ScalarConverter::~ScalarConverter( void ) {
}

static e_type detectType(const std::string &literal) {
	if (literal.length() == 0)
		return INVALID;
	
	if (literal == "nan"  || literal == "+inf" ||  literal == "-inf")
		return DOUBLE;
	if (literal == "nanf" || literal == "+inff" || literal == "-inff")
		return FLOAT;
	
	if (literal.length() == 1) {
		if (std::isdigit(literal[0]))
			return INT;
		else if (std::isprint(literal[0]))
			return CHAR;
		else
			return INVALID;
	}
	if (literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'') {
		if (std::isprint(literal[1]))
			return CHAR;
		else
			return INVALID;
	}
	
	bool isFloat = (literal[literal.length() - 1] == 'f');
	std::string toCheck = isFloat ? literal.substr(0, literal.length() - 1) : literal;

	bool hasDecimal = false;
	size_t decimalPos = 0;
	bool hasDigits = false;
	
	for (size_t i = 0; i < toCheck.length(); i++) {
		if (i == 0 && (toCheck[i] == '+' || toCheck[i] == '-')) {
			continue;
		}
		if (toCheck[i] == '.') {
			if (hasDecimal)
				return INVALID;
			hasDecimal = true;
			decimalPos = i;
		} else if (!std::isdigit(toCheck[i])) {
			return INVALID;
		} else {
			hasDigits = true;
		}
	}
	if (isFloat && !hasDecimal)
		return INVALID;

	if (!hasDigits)
		return INVALID;

	if (hasDecimal) {
		if (decimalPos == 0 || decimalPos == toCheck.length() - 1)
			return INVALID;
		return isFloat ? FLOAT : DOUBLE;
	}
	
	return INT;
}

static void printChar(double d) {
	if (d < 0 || d > 127 || std::isnan(d) || std::isinf(d))
		std::cout << "char: impossible" << std::endl;
	else if (!std::isprint(static_cast<int>(d)))
		std::cout << "char: Non displayable" << std::endl;
	else
		std::cout << "char: '" << static_cast<char>(d) << "'" << std::endl;
}

static void printInt(double d) {
	if (std::isnan(d) || std::isinf(d))
		std::cout << "int: impossible" << std::endl;
	else if (d > std::numeric_limits<int>::max() || d < std::numeric_limits<int>::min())
		std::cout << "int: impossible" << std::endl;
	else
		std::cout << "int: " << static_cast<int>(d) << std::endl;
}

static void printFloat(double d) {
	float f = static_cast<float>(d);
	if (std::isnan(f))
		std::cout << "float: nanf" << std::endl;
	else if (std::isinf(f))
		std::cout << "float: " << (f > 0 ? "+inff" : "-inff") << std::endl;
	else if (f == std::floor(f))
		std::cout << "float: " << std::fixed << std::setprecision(1) << f << "f" << std::endl;
	else
		std::cout << "float: " << f << "f" << std::endl;

	std::cout.unsetf(std::ios::floatfield);
	std::cout.precision(6);
}

static void printDouble(double d) {
	if (std::isnan(d))
		std::cout << "double: nan" << std::endl;
	else if (std::isinf(d))
		std::cout << "double: " << (d > 0 ? "+inf" : "-inf") << std::endl;
	else if (d == std::floor(d))
		std::cout << "double: " << std::fixed << std::setprecision(1) << d << std::endl;
	else
		std::cout << "double: " << d << std::endl;
	std::cout.unsetf(std::ios::floatfield);
	std::cout.precision(6);
}

void ScalarConverter::convert(const std::string &literal) {
	e_type type = detectType(literal);
	double value = 0.0;
	
	if (type == INVALID) {
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: impossible" << std::endl;
		std::cout << "double: impossible" << std::endl;
		return;
	}

	if (literal == "nan" || literal == "nanf")
		value = std::numeric_limits<double>::quiet_NaN();
	else if (literal == "+inf" || literal == "+inff")
		value = std::numeric_limits<double>::infinity();
	else if (literal == "-inf" || literal == "-inff")
		value = -std::numeric_limits<double>::infinity();
	else if (type == CHAR) {
		if (literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'') {
			value = static_cast<double>(static_cast<unsigned char>(literal[1]));
		} else {
			value = static_cast<double>(static_cast<unsigned char>(literal[0]));
		}
	} else {
		std::stringstream ss(literal);
		ss >> value;
	}

	printChar(value);
	printInt(value);
	printFloat(value);
	printDouble(value);
}