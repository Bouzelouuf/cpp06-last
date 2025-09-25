#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter()
{
}

ScalarConverter::ScalarConverter(ScalarConverter const &copy)
{
	*this = copy;
}

ScalarConverter::~ScalarConverter()
{
}

ScalarConverter &ScalarConverter::operator=(ScalarConverter const &other)
{
	(void) other;
	return *this;
}

static void convertFromChar(const std::string &input)
{
	size_t len = input.length();
	char c = 0;
	if (len == 1)
		c = input[0];
	else
		c = input[1];
	if (isprint(c))
	{
		std::cout << "char: '" << c << "'" << std::endl;
		std::cout << "int: " << static_cast<int>(c) << std::endl;
		std::cout << "float: " << static_cast<float>(c) << ".0f" << std::endl;
		std::cout << "double: " << static_cast<double>(c) << ".0" << std::endl;
	}
	else
		std::cout << "char: Non displayable" << std::endl;
}

static void convertFromInt(const std::string &input)
{
	long l = std::atol(input.c_str());

	if (l < 0 || l > 255)
		std::cout << "char: impossible" << std::endl;
	else
	{
		if (isprint(l))
			std::cout << "char: '" << static_cast<char>(l) << "'" << std::endl;
		else
			std::cout << "char: Non displayable" << std::endl;
	}
	if (l < INT_MIN || l > INT_MAX)
		std::cout << "int: impossible" << std::endl;
	else
		std::cout << "int: " << static_cast<int>(l) << std::endl;
	std::cout << "float: " << static_cast<float>(l) << ".0f" << std::endl;
	std::cout << "double: " << static_cast<double>(l) << ".0" << std::endl;
}

static void convertFromFloat(const std::string& input)
{
	float f;

	if (input == "nanf")
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: nanf" << std::endl;
		std::cout << "double: nan" << std::endl;
		return;
	}
	if (input == "+inff")
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: +inff" << std::endl;
		std::cout << "double: +inf" << std::endl;
		return;
	}
	if (input == "-inff")
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: -inff" << std::endl;
		std::cout << "double: -inf" << std::endl;
		return;
	}
	f = static_cast<float>(std::atof(input.c_str()));
	if (f < 0 || f > 255)
		std::cout << "char: impossible" << std::endl;
	else if (!isprint(static_cast<char>(f)))
		std::cout << "char: Non displayable" << std::endl;
	else
		std::cout << "char: '" << static_cast<char>(f) << "'" << std::endl;
	if (f > INT_MAX || f < INT_MIN)
		std::cout << "int: impossible" << std::endl;
	else
		std::cout << "int: " << static_cast<int>(f) << std::endl;
	std::cout << "float: " << f;
	if (f == static_cast<int>(f))
		std::cout << ".0";
	std::cout << "f" << std::endl;

	std::cout << "double: " << static_cast<double>(f);
	if (f == static_cast<int>(f))
		std::cout << ".0";
	std::cout << std::endl;
}

static void convertFromDouble(const std::string &input)
{
	double d;

	if (input == "nan")
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: nanf" << std::endl;
		std::cout << "double: nan" << std::endl;
		return;
	}
	if (input == "+inf")
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: +inff" << std::endl;
		std::cout << "double: +inf" << std::endl;
		return;
	}
	if (input == "-inf")
	{
		std::cout << "char: impossible" << std::endl;
		std::cout << "int: impossible" << std::endl;
		std::cout << "float: -inff" << std::endl;
		std::cout << "double: -inf" << std::endl;
		return;
	}
	
	d = std::atof(input.c_str());
	
	if (d < 0 || d > 255)
		std::cout << "char: impossible" << std::endl;
	else if (!isprint(static_cast<char>(d)))
		std::cout << "char: Non displayable" << std::endl;
	else
		std::cout << "char: '" << static_cast<char>(d) << "'" << std::endl;

	if (d > INT_MAX || d < INT_MIN)
		std::cout << "int: impossible" << std::endl;
	else
		std::cout << "int: " << static_cast<int>(d) << std::endl;

	std::cout << "float: " << static_cast<float>(d);
	if (d == static_cast<int>(d))
		std::cout << ".0";
	std::cout << "f" << std::endl;

	std::cout << "double: " << d;
	if (d == static_cast<int>(d))
		std::cout << ".0";
	std::cout << std::endl;
}

void ScalarConverter::convert(const std::string& input)
{
	//std::cout << "Converting: " << input << std::endl;
	Type type = isWhat(input);
	//std::cout << "Detected type: " << type << std::endl;
	switch(type)
	{
		case INVALID:
			std::cout << "char: impossible" << std::endl;
			std::cout << "int: impossible" << std::endl;
			std::cout << "float: impossible" << std::endl;
			std::cout << "double: impossible" << std::endl;
			break;
		case CHAR:
			convertFromChar(input);
			break;
		case INT:
			convertFromInt(input);
			break;
		case FLOAT:
			convertFromFloat(input);
			break;
		case DOUBLE:
			convertFromDouble(input);
			break;
	}
}

static bool isChar(const std::string &input)
{
	if (input.length() == 3 && input[0] == '\'' && input[2] == '\'')
		return true;
	if (input.length() == 1 && !isdigit(input[0]))
		return true;
	return false;
}

static bool isInt(const std::string &input)
{
	if (input.empty())
		return (false);
	size_t flag_len = 0;
	if (input[0] == '-' || input[0] == '+')
		flag_len = 1;
	if (flag_len >= input.length())
		return (false);
	for (size_t i = flag_len; i < input.length() ; i++)
	{
		if (!std::isdigit(input[i]))
			return false;
	}
	return (true);
}

static bool isFloat(const std::string &input)
{
	if (input.empty())
		return false;
	size_t dot = input.find('.');
	if (dot == std::string::npos)
		return false;
	size_t len = input.length();
	for (int i = dot - 1; i >= 0; i--)
	{
		if (!isdigit(input[i]) && i != 0)
			return false;
		if (!isdigit(input[i]) && i == 0 && input[i] != '-' && input[i] != '+')
			return false;
	}
	for (size_t j = dot + 1; j < len; j++)
	{
		if(!isdigit(input[j]) && input[j] != 'f')
			return (false);
		if (input[j] == 'f' && j != len - 1)
			return false;
	}
	return true;
}

Type ScalarConverter::isWhat(const std::string& input)
{
	if (input == "nanf" || input == "+inff" || input == "-inff")
		return FLOAT;
	if (input == "nan" || input == "+inf" || input == "-inf")
		return DOUBLE;
	if ( input.find('.') == std::string::npos)
	{
		if (isChar(input) == true)
			return CHAR;
		if (isInt(input) == true)
			return INT;
	}
	if (input.find('f') != std::string::npos  && input.find('.') != std::string::npos)
	{
		if (isFloat(input) == true)
			return FLOAT;
	}
	else if (input.find('f') == std::string::npos && input.find('.') != std::string::npos)
	{
		if (isFloat(input) == true)
			return DOUBLE;
	}
	return INVALID;
}
