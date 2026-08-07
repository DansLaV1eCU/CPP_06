/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/26 20:30:13 by danslav1e         #+#    #+#             */
/*   Updated: 2026/08/07 21:30:20 by danslav1e        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include "ScalarType.hpp"
#include <cstddef>
#include <cctype>
#include <cstdlib>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <limits>

// Default constructor
ScalarConverter::ScalarConverter(void) {}

// Copy constructor
ScalarConverter::ScalarConverter(const ScalarConverter &other) {
  *this = other;
}

// Copy assignment operator
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other) {
  if (this != &other) {
  }
  return *this;
}

// Destructor
ScalarConverter::~ScalarConverter(void) {}

static e_type detectType(const std::string &literal) {
	if (literal.length() == 0)
		return INVALID;
	
	// Check for special float/double values
	if (literal == "nan" || literal == "nanf" || 
		literal == "+inf" || literal == "+inff" || 
		literal == "-inf" || literal == "-inff")
		return DOUBLE;
	if (literal == "nanf" || literal == "+inff" || literal == "-inff")
		return FLOAT;
	
	// Single character - could be char or digit
	if (literal.length() == 1) {
		if (std::isdigit(literal[0]))
			return INT;
		else if (std::isprint(literal[0]))
			return CHAR;
		else
			return INVALID;
	}
	
	// Check for float suffix 'f'
	bool isFloat = (literal[literal.length() - 1] == 'f');
	std::string toCheck = isFloat ? literal.substr(0, literal.length() - 1) : literal;
	
	// Look for decimal point
	bool hasDecimal = false;
	size_t decimalPos = 0;
	bool hasDigits = false;
	
	for (size_t i = 0; i < toCheck.length(); i++) {
		if (i == 0 && (toCheck[i] == '+' || toCheck[i] == '-')) {
			if ( toCheck[i + 1] && !std::isdigit(toCheck[i + 1])) {
				return INVALID;
			}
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

	if (!hasDigits)
		return INVALID;

	// If it has decimal point, it's float or double
	if (hasDecimal) {
		// Must have at least one digit before and after decimal
		if (decimalPos == 0 || decimalPos == toCheck.length() - 1)
			return INVALID;
		return isFloat ? FLOAT : DOUBLE;
	}
	
	// No decimal point - it's an integer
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
	if (std::isnan(d))
		std::cout << "float: nanf" << std::endl;
	else if (std::isinf(d)) {
		if (d > 0)
			std::cout << "float: +inff" << std::endl;
		else
			std::cout << "float: -inff" << std::endl;
	} else {
		if (d == static_cast<int>(d)) {
			std::cout << "float: " << d << ".0f" << std::endl;
		} else {
			std::cout << "float: " << static_cast<float>(d) << "f" << std::endl;
		}
	}
}

static void printDouble(double d) {
	if (std::isnan(d))
		std::cout << "double: nan" << std::endl;
	else if (std::isinf(d)) {
		if (d > 0)
			std::cout << "double: +inf" << std::endl;
		else
			std::cout << "double: -inf" << std::endl;
	} else {
		if (d == static_cast<int>(d)) {
			std::cout << "double: " << d << ".0" << std::endl;
		} else {
			std::cout << "double: " << d << std::endl;
		}
	}
}

void ScalarConverter::convert(const std::string &literal) {
	e_type type = detectType(literal);
	double value = 0.0;
	
	if (type == INVALID) {
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: nanf" << std::endl;
		std::cout << "double: nan" << std::endl;
		return;
	}
	
	// Parse the value based on type
	if (type == CHAR) {
		// For char type, use the ASCII value
		value = static_cast<double>(static_cast<unsigned char>(literal[0]));
	} else {
		// For numeric types, use stringstream
		std::stringstream ss(literal);
		ss >> value;
	}
	
	// Handle special cases
	if (literal == "nan" || literal == "nanf")
		value = std::numeric_limits<double>::quiet_NaN();
	else if (literal == "+inf" || literal == "+inff")
		value = std::numeric_limits<double>::infinity();
	else if (literal == "-inf" || literal == "-inff")
		value = -std::numeric_limits<double>::infinity();
	
	// Print all conversions
	printChar(value);
	printInt(value);
	printFloat(value);
	printDouble(value);
}