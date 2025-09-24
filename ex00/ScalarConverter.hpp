#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP

#include <iostream>
#include <cstdlib>
#include <climits>

enum Type
{
	CHAR,
	INT,
	FLOAT,
	DOUBLE,
	INVALID
};


class ScalarConverter
{
	private:
		ScalarConverter();
		ScalarConverter(const ScalarConverter &copy);
		~ScalarConverter();
		ScalarConverter &operator=(ScalarConverter const &other);

	public:
		static void convert(const std::string& str);
		static Type isWhat(const std::string& input);
};

#endif
