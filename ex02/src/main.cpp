/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danslav1e <danslav1e@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/01 19:40:00 by danslav1e         #+#    #+#             */
/*   Updated: 2026/11/25 21:53:32 by danslav1e        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main()
{
    std::srand(static_cast<unsigned int>(std::time(NULL)));

    std::cout << "--- Random Generation Tests ---" << std::endl;
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "Test " << i + 1 << ":" << std::endl;
        
        Base* randomObj = generate();
        
        std::cout << "Pointer identify:   ";
        identify(randomObj);
        
        std::cout << "Reference identify: ";
        identify(*randomObj);
        
        delete randomObj;
        std::cout << std::endl;
    }

    std::cout << "--- Explicit Allocation Tests ---" << std::endl;
    
    // Base* a = new A();
	Base* a = NULL;
    Base* b = new B();
    Base* c = new C();
    
    std::cout << "Expected A | ";
    std::cout << "Ptr: "; identify(a); 
    std::cout << "           | Ref: "; identify(*a);
    
    std::cout << "Expected B | ";
    std::cout << "Ptr: "; identify(b);
    std::cout << "           | Ref: "; identify(*b);
    
    std::cout << "Expected C | ";
    std::cout << "Ptr: "; identify(c);
    std::cout << "           | Ref: "; identify(*c);

    delete a;
    delete b;
    delete c;

    return 0;
}
