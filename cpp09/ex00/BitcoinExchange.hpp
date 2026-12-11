/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tutku <tutku@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:17:29 by tutku             #+#    #+#             */
/*   Updated: 2026/12/11 22:01:34 by tutku            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOIN_EXCHANGE_HPP
#define BITCOIN_EXCHANGE_HPP

#include <iostream>
#include <map>
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib> // for strtod()
#include <stdexcept>

class BitcoinExchange
{
private:
	std::map<std::string, double> _mDatabase;

public:
	BitcoinExchange();
	BitcoinExchange(const BitcoinExchange &other);
	BitcoinExchange &operator=(const BitcoinExchange &other);
	~BitcoinExchange();

	void	readDatabase();
	void	readInput(char *argv);

	double	getConvertedRate(std::string rate);
	void	checkIfValidDate(std::string date);
	bool	isLeapYear(int year);
	void	calcRate(std::string inputDate, double inputRate);
};

#endif
