/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 06:56:48 by danslav1e         #+#    #+#             */
/*   Updated: 2026/11/25 19:54:52 by danslav1e        ###   ########.fr       */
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
        
        // // Tests for predefined literals
        // std::cout << "--- Running Predefined Tests ---" << std::endl;
        
        // const char* testValues[] = {
        //     "0",        // int literal
        //     "nan",      // double pseudo-literal
        //     "42.0f",    // float literal
        //     "'*'",      // char literal
        //     "-inff",    // float pseudo-literal
        //     "+inf",     // double pseudo-literal
        //     "2147483647", // int limits
        //     "-42.42"    // standard decimal notation
        // };
        
        // int numTests = sizeof(testValues) / sizeof(testValues[0]);
        // for (int i = 0; i < numTests; ++i)
        // {
        //     std::cout << "\n[ Test " << i + 1 << ": " << testValues[i] << " ]" << std::endl;
        //     ScalarConverter::convert(testValues[i]);
        // }
        // return 0;
        

        std::cerr << "Error: Invalid number of arguments." << std::endl;
        std::cerr << "Usage: ./convert <literal>" << std::endl;
        return 1;
    }

    return 0;
}