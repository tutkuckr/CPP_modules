/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tutku <tutku@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:17:52 by tutku             #+#    #+#             */
/*   Updated: 2026/12/11 22:45:45 by tutku            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange()
{
	readDatabase();
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other)
{
	*this = other;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange &other)
{
	if (this != &other)
	{
		this->_mDatabase = other._mDatabase;
	}
	return (*this);
}

BitcoinExchange::~BitcoinExchange()
{
}

double BitcoinExchange::getConvertedRate(std::string rate)
{
	char *end;
	double convertedRate = std::strtod(rate.c_str(), &end);

	// std::cout << "Rate: [" << rate << "]" << std::endl;
	// std::cout << "Remaining character: " << (int)*end << std::endl;
	
	if (*end != '\0' || end == rate.c_str())
		throw std::runtime_error("Error: invalid exchange rate.");

	if (convertedRate < 0)
		throw std::runtime_error("Error: not a positive number.");
	return (convertedRate);
}

/*
- Divisible by 4 → leap year.
- Divisible by 100 → not a leap year.
- Divisible by 400 → leap year.
*/
bool BitcoinExchange::isLeapYear(int year)
{
	return (year % 4 == 0
		&& (year % 100 != 0 
		|| year % 400 == 0));
}

/*
- The string length is exactly 10.
- Index 4 and index 7 contain '-'.
- Every other character is a digit.
*/
void BitcoinExchange::checkIfValidDate(std::string date)
{
	if (date.size() != 10 || (date[4] != '-') || (date[7] != '-'))
		throw std::runtime_error("Error: invalid date. -> " + date);

	for (size_t i = 0; i < date.size(); i++)
	{
		if (i == 4 || i == 7)
			continue;
		if (date[i] < '0' || date[i] > '9')
			throw std::runtime_error("Error: invalid date format. ->" + date);
	}

	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());

	if ((year < 1) || !(month >= 1 && month <= 12) || (day < 1))
		throw std::runtime_error("Error: invalid date entered. ->" + date);

	int daysInMonth[12] = {
		31, 28, 31, 30, 31, 30,
		31, 31, 30, 31, 30, 31};

	if (isLeapYear(year))
		daysInMonth[1] = 29;

	if ((day > daysInMonth[month - 1]) )
		throw std::runtime_error("Error: invalid day." + date);

}

void BitcoinExchange::readDatabase()
{
	std::string line;
	std::ifstream dataFile("data.csv");
	std::string date, rate;

	while (std::getline(dataFile, line))
	{
		if (line == "date,exchange_rate")
			continue;

		std::stringstream ss(line);

		std::getline(ss, date, ',');
		std::getline(ss, rate);

		// // Debugging
		// std::cout << "Line: [" << line << "]" << std::endl;
		// std::cout << "Date: [" << date << "]" << std::endl;
		// std::cout << "Rate: [" << rate << "]" << std::endl;
		_mDatabase[date] = getConvertedRate(rate);
	}
}

/*
inputDate > dbDate  // Input date is later
inputDate < dbDate  // Input date is earlier
inputDate == dbDate // Same date
*/
void BitcoinExchange::calcRate(std::string inputDate, double inputRate)
{
	std::map<std::string, double>::iterator it;
	std::map<std::string, double>::iterator prev;

	it = _mDatabase.begin();
	std::string dbDate;

	for (it = _mDatabase.begin(); it != _mDatabase.end(); it++)
	{
		dbDate = it->first;
		if (inputDate == dbDate)
		{
			prev = it;
			break;
		}
		else if (inputDate > dbDate)
		{
			prev = it;
			
		}
		else if (inputDate < dbDate)
		{
			break;
		}
	}
	if (prev == _mDatabase.end())
		throw std::runtime_error("Error: no earlier date available.");
	std::cout << inputDate << " => " << inputRate
			  << " = " << (prev->second * inputRate) << std::endl;
}

void BitcoinExchange::readInput(char *argv)
{
	std::string line;
	std::ifstream dataFile(argv);
	std::string date, rate;

	if (!dataFile.is_open())
		throw std::runtime_error("Error: could not open file.");

	while (std::getline(dataFile, line))
	{
		if (line == "date | value")
			continue;

		try
		{
			if (line.size() < 14 || line.substr(10, 3) != " | ")
				throw std::runtime_error("Error: bad input => " + line);

			date = line.substr(0, 10);
			rate = line.substr(13);

			checkIfValidDate(date);
			double convertedRate = getConvertedRate(rate);

			if (convertedRate > 1000)
				throw std::runtime_error("Error: too large a number.");

			calcRate(date, convertedRate);
		}
		catch (const std::exception &e)
		{
			std::cout << e.what() << std::endl;
		}
	}
}
