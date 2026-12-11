/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tutku <tutku@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:17:55 by tutku             #+#    #+#             */
/*   Updated: 2026/12/11 21:56:12 by tutku            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

// tar -xvf filename.tgz
int main(int argc, char* argv[])
{
	if (argc != 2)
	{
		std::cout << "Error: could not open file.";
		return 1;
	}
	try
	{
		BitcoinExchange test;

		test.readInput(argv[1]);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	
}

/*

things to validate

*file can be opened
*file contains usable data
*correct seperator
*value is numeric
*date format
*calendar valiidity(leap year)
*value is not negative
*not greater than 1000 (input.txt, bitcoinare)

*/
