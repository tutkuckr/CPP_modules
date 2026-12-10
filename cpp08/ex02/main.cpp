/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tutku <tutku@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:21:36 by tutku             #+#    #+#             */
/*   Updated: 2026/12/11 00:25:28 by tutku            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "MutantStack.hpp"
#include <list>

void check(bool condition, const std::string &message)
{
	if (condition)
		std::cout << "\033[32m[PASS]\033[0m ";
	else
		std::cout << "\033[31m[FAIL]\033[0m ";

	std::cout << message << std::endl;
}

static void testEmptyStack()
{
	std::cout << "\n===== EMPTY STACK =====\n";

	MutantStack<int> ms;

	check(ms.empty(), "Stack is empty");
	check(ms.size() == 0, "Size is 0");
	check(ms.begin() == ms.end(), "begin() equals end()");
}

static void testSingleElement()
{
	std::cout << "\n===== SINGLE ELEMENT =====\n";

	MutantStack<int> ms;

	ms.push(5);

	MutantStack<int>::iterator it = ms.begin();
	check(*it == 5, "Iterator points to the single element in stack");

	++it;
	check(it == ms.end(), "Iterator points to the end of stack");

	ms.pop();
	check(ms.begin() == ms.end(), "Empty after pop()");
}

void testStackOperations()
{
	std::cout << "\n===== STACK OPERATIONS =====\n";

	MutantStack<int> ms;

	ms.push(10);
	ms.push(20);
	ms.push(30);

	check(ms.size() == 3, "Size after push() is 3");
	check(ms.top() == 30, "Last pushed element is on top");

	ms.pop();

	check(ms.top() == 20, "Correct top after pop()");
	check(ms.size() == 2, "Correct size(2) after pop()");
	check(!ms.empty(), "Stack is not empty");
}

static void testIterator()
{
	std::cout << "\n===== ITERATOR =====\n";
	MutantStack<int> ms;

	ms.push(10);
	ms.push(20);
	ms.push(30);

	MutantStack<int>::iterator it = ms.begin();

	check(*it == 10, "Iterator points to the first element");

	++it;
	check(*it == 20, "Iterator increment");

	--it;
	check(*it == 10, "Iterator decrement");

	it = ms.end() - 1;
	*it = 100;
	check(ms.top() == 100, "Iterator modifies an element");
	
}

static void testStringStack()
{
	std::cout << "\n===== STRING STACK =====\n";

	MutantStack<std::string> ms;

	ms.push("Hello");
	ms.push("World");

	MutantStack<std::string>::iterator it = ms.begin();

	check(*it == "Hello", "String iterator works");

	++it;

	check(*it == "World", "String iterator increment works");
}

int main()
{
	testEmptyStack();
	testSingleElement();
	testStackOperations();
	testIterator();
	testStringStack();

	return 0;
}

// PASTED FROM SUBJECT
// int main()
// {
// 	MutantStack<int> mstack;
	
// 	mstack.push(5);
// 	std::cout << "Pushed 5" << std::endl;

// 	mstack.push(17);
// 	std::cout << "Pushed 17" << std::endl;

// 	std::cout << "Top of the stack: " << mstack.top() << std::endl;
// 	std::cout << "Removing top (17)" << std::endl;
// 	mstack.pop();

// 	std::cout << "Size of the stack: " << mstack.size() << std::endl;
// 	std::cout << "Pushed 3" << std::endl;
// 	mstack.push(3);
// 	std::cout << "Pushed 5" << std::endl;
// 	mstack.push(5);
// 	std::cout << "Pushed 737" << std::endl;
// 	mstack.push(737);
// 	std::cout << "Pushed 0" << std::endl;
// 	mstack.push(0);

// 	MutantStack<int>::iterator it = mstack.begin();
// 	MutantStack<int>::iterator ite = mstack.end();

// 	std::cout << "\nSecond value: " << *++it << std::endl;
// 	std::cout << "First value: " << *--it << std::endl;
// 	std::cout << "Elements of the stack, bottom to top" << std::endl;
// 	while (it != ite)
// 	{
// 		std::cout << *it << std::endl;
// 		++it;
// 	}
// 	std::stack<int> s(mstack);


// 	return 0;
// }
