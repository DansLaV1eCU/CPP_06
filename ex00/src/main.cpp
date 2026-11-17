/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 06:56:48 by danslav1e         #+#    #+#             */
/*   Updated: 2026/11/17 14:49:32 by danslav1e        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <iostream>

int main(int argc, char **argv)
{
    if (argc == 2)
    {
        ScalarConverter::convert(argv[1]);
    }
    else
    {
        /* 
        // Uncomment this block to run predefined tests when no arguments are provided
        std::cout << "--- Running Predefined Tests ---" << std::endl;
        
        const char* testValues[] = {
            "0",        // int literal[cite: 10]
            "nan",      // double pseudo-literal[cite: 11, 12]
            "42.0f",    // float literal[cite: 12]
            "'*'",      // char literal[cite: 12]
            "-inff",    // float pseudo-literal[cite: 10]
            "+inf",     // double pseudo-literal[cite: 11]
            "2147483647", // int limits
            "-42.42"    // standard decimal notation[cite: 10]
        };
        
        int numTests = sizeof(testValues) / sizeof(testValues[0]);
        for (int i = 0; i < numTests; ++i)
        {
            std::cout << "\n[ Test " << i + 1 << ": " << testValues[i] << " ]" << std::endl;
            ScalarConverter::convert(testValues[i]);
        }
        return 0;
        */

        std::cerr << "Error: Invalid number of arguments." << std::endl;
        std::cerr << "Usage: ./convert <literal>" << std::endl;
        return 1;
    }

    return 0;
}