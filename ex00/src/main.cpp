/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/27 06:56:48 by danslav1e         #+#    #+#             */
/*   Updated: 2026/07/01 18:36:05 by danslav1e        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

int main(int ac, char **av) {
  if (ac != 2) {
    std::cout << "Usage: ./ex00 <value>" << std::endl;
    return (1);
  }
  ScalarConverter::convert(av[1]);
  return (0);
}