/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/26 20:30:13 by danslav1e         #+#    #+#             */
/*   Updated: 2026/12/17 18:33:09 by danslav1e        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

#include <cctype>
#include <cerrno>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>

ScalarConverter::ScalarConverter(void) {}
ScalarConverter::ScalarConverter(const ScalarConverter &other) { *this = other; }
ScalarConverter &ScalarConverter::operator=(const ScalarConverter &other) { (void)other; return *this; }
ScalarConverter::~ScalarConverter(void) {}

namespace
{
	enum e_type { CHAR, INT, FLOAT, DOUBLE, INVALID };

	bool isNanFloat(float f) { return f != f; }
	bool isInfFloat(float f) {
		return f == std::numeric_limits<float>::infinity()
			|| f == -std::numeric_limits<float>::infinity();
	}

	bool isNanDouble(double d) { return d != d; }
	bool isInfDouble(double d) {
		return d == std::numeric_limits<double>::infinity()
			|| d == -std::numeric_limits<double>::infinity();
	}

	void printAllImpossible(void) {
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: impossible" << std::endl;
		std::cout << "double: impossible" << std::endl;
	}

	void printFloatValue(float f) {
		if (isNanFloat(f))
			std::cout << "float: nanf" << std::endl;
		else if (isInfFloat(f))
			std::cout << "float: " << (f > 0 ? "+inff" : "-inff") << std::endl;
		else if (f == std::floor(f))
			std::cout << "float: " << std::fixed << std::setprecision(1) << f << "f" << std::endl;
		else
			std::cout << "float: " << f << "f" << std::endl;
		std::cout.unsetf(std::ios::floatfield);
		std::cout.precision(6);
	}

	void printDoubleValue(double d) {
		if (isNanDouble(d))
			std::cout << "double: nan" << std::endl;
		else if (isInfDouble(d))
			std::cout << "double: " << (d > 0 ? "+inf" : "-inf") << std::endl;
		else if (d == std::floor(d))
			std::cout << "double: " << std::fixed << std::setprecision(1) << d << std::endl;
		else
			std::cout << "double: " << d << std::endl;
		std::cout.unsetf(std::ios::floatfield);
		std::cout.precision(6);
	}

	void convertFromChar(char c) {
		std::cout << "char: '" << c << "'" << std::endl;
		std::cout << "int: " << static_cast<int>(c) << std::endl;
		printFloatValue(static_cast<float>(c));
		printDoubleValue(static_cast<double>(c));
	}

	void convertFromInt(int i) {
		if (i < 0 || i > 127)
			std::cout << "char: impossible" << std::endl;
		else if (!std::isprint(static_cast<unsigned char>(i)))
			std::cout << "char: Non displayable" << std::endl;
		else
			std::cout << "char: '" << static_cast<char>(i) << "'" << std::endl;

		std::cout << "int: " << i << std::endl;
		printFloatValue(static_cast<float>(i));
		printDoubleValue(static_cast<double>(i));
	}

	void convertFromFloat(float f) {
		if (isNanFloat(f) || isInfFloat(f) || f < 0.0f || f > 127.0f)
			std::cout << "char: impossible" << std::endl;
		else if (!std::isprint(static_cast<unsigned char>(static_cast<int>(f))))
			std::cout << "char: Non displayable" << std::endl;
		else
			std::cout << "char: '" << static_cast<char>(f) << "'" << std::endl;

		if (isNanFloat(f) || isInfFloat(f)
			|| static_cast<double>(f) > static_cast<double>(INT_MAX)
			|| static_cast<double>(f) < static_cast<double>(INT_MIN))
			std::cout << "int: impossible" << std::endl;
		else
			std::cout << "int: " << static_cast<int>(f) << std::endl;

		printFloatValue(f);
		printDoubleValue(static_cast<double>(f));
	}

	void convertFromDouble(double d) {
		if (isNanDouble(d) || isInfDouble(d) || d < 0.0 || d > 127.0)
			std::cout << "char: impossible" << std::endl;
		else if (!std::isprint(static_cast<unsigned char>(static_cast<int>(d))))
			std::cout << "char: Non displayable" << std::endl;
		else
			std::cout << "char: '" << static_cast<char>(d) << "'" << std::endl;

		if (isNanDouble(d) || isInfDouble(d)
			|| d > static_cast<double>(INT_MAX)
			|| d < static_cast<double>(INT_MIN))
			std::cout << "int: impossible" << std::endl;
		else
			std::cout << "int: " << static_cast<int>(d) << std::endl;

		printFloatValue(static_cast<float>(d));
		printDoubleValue(d);
	}

	e_type detectType(const std::string &literal) {
		if (literal.empty())
			return INVALID;

		if (literal == "nan" || literal == "+inf" || literal == "-inf")
			return DOUBLE;
		if (literal == "nanf" || literal == "+inff" || literal == "-inff")
			return FLOAT;

		if (literal.length() == 1) {
			unsigned char ch = static_cast<unsigned char>(literal[0]);
			if (std::isdigit(ch))
				return INT;
			if (std::isprint(ch))
				return CHAR;
			return INVALID;
		}
		if (literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'') {
			if (std::isprint(static_cast<unsigned char>(literal[1])))
				return CHAR;
			return INVALID;
		}

		bool isFloat = (literal[literal.length() - 1] == 'f');
		std::string toCheck = isFloat ? literal.substr(0, literal.length() - 1) : literal;

		bool hasDecimal = false;
		std::string::size_type decimalPos = 0;
		bool hasDigits = false;

		for (std::string::size_type i = 0; i < toCheck.length(); ++i) {
			if (i == 0 && (toCheck[i] == '+' || toCheck[i] == '-'))
				continue;
			if (toCheck[i] == '.') {
				if (hasDecimal)
					return INVALID;
				hasDecimal = true;
				decimalPos = i;
			} else if (!std::isdigit(static_cast<unsigned char>(toCheck[i]))) {
				return INVALID;
			} else {
				hasDigits = true;
			}
		}

		if ((isFloat && !hasDecimal) || !hasDigits)
			return INVALID;

		if (hasDecimal) {
			if (decimalPos == 0 || decimalPos == toCheck.length() - 1)
				return INVALID;
			return isFloat ? FLOAT : DOUBLE;
		}
		return INT;
	}
}

void ScalarConverter::convert(const std::string &literal) {
	e_type type = detectType(literal);

	switch (type) {
		case CHAR: {
			char c = (literal.length() == 3) ? literal[1] : literal[0];
			convertFromChar(c);
			break;
		}
		case INT: {
			char *end = 0;
			errno = 0;
			long val = std::strtol(literal.c_str(), &end, 10);
			if (errno == ERANGE || *end != '\0' || val < INT_MIN || val > INT_MAX) {
				printAllImpossible();
				return;
			}
			convertFromInt(static_cast<int>(val));
			break;
		}
		case FLOAT: {
			if (literal == "nanf") {
				convertFromFloat(std::numeric_limits<float>::quiet_NaN());
				return;
			}
			if (literal == "+inff") {
				convertFromFloat(std::numeric_limits<float>::infinity());
				return;
			}
			if (literal == "-inff") {
				convertFromFloat(-std::numeric_limits<float>::infinity());
				return;
			}
			std::string numStr = literal.substr(0, literal.length() - 1);
			char *end = 0;
			errno = 0;
			double val = std::strtod(numStr.c_str(), &end);
			if (errno == ERANGE || *end != '\0') {
				printAllImpossible();
				return;
			}
			convertFromFloat(static_cast<float>(val));
			break;
		}
		case DOUBLE: {
			if (literal == "nan") {
				convertFromDouble(std::numeric_limits<double>::quiet_NaN());
				return;
			}
			if (literal == "+inf") {
				convertFromDouble(std::numeric_limits<double>::infinity());
				return;
			}
			if (literal == "-inf") {
				convertFromDouble(-std::numeric_limits<double>::infinity());
				return;
			}
			char *end = 0;
			errno = 0;
			double val = std::strtod(literal.c_str(), &end);
			if (errno == ERANGE || *end != '\0') {
				printAllImpossible();
				return;
			}
			convertFromDouble(val);
			break;
		}
		default:
			printAllImpossible();
			break;
	}
}