#include "CalculatorProcessor.h"
#include <vector>
#include <stack>
#include <string>
#include <cmath>
#include <cctype>
#include <cstdlib>
#include <stdexcept>

enum class TokenVari
{
	Number,
	Operator,
	Function,
};

struct Token
{
	TokenVari vari;
	std::string text;
	double value = 0;
};

CalculatorProcessor::CalculatorProcessor()
{
}

CalculatorProcessor* CalculatorProcessor::GetInstance()
{
	static CalculatorProcessor instance;

	return &instance;
}


//token stuff
std::vector<Token> Tokenize(const std::string& expression)
{
	std::vector<Token> tokens;

	size_t i = 0;

	while (i < expression.length())
	{
		char c = expression[i];

		if (std::isspace(static_cast<unsigned char>(c)))
		{
			++i;
			continue;
		}

		if (std::isdigit(static_cast<unsigned char>(c)) or c == '.')
		{
			const char* start = expression.c_str() + i;

			char* end;

			double number = std::strtod(start, &end);

			if (end == start)
				throw std::runtime_error("Invalid Number.");

			size_t length = end - start;

			tokens.push_back({ TokenVari::Number, expression.substr(i, length), number });

			i += length;
			continue;
		}

		if (std::isalpha(static_cast<unsigned char>(c)))
		{
			size_t start = i;

			while (i < expression.length() and std::isalpha(static_cast<unsigned char>(expression[i])))
			{
				++i;
			}

			std::string full = expression.substr(start, i - start);

			for (char& part : full)
			{
				part = static_cast<char>(std::tolower(static_cast<unsigned char>(part)));
			}

			if (full == "sin" or full == "cos" or full == "tan")
			{
				tokens.push_back({ TokenVari::Function, full });
			}
			else
				throw std::runtime_error("Invalid Function");

			continue;
		}

		if (c == '+' or c == '-' or c == '*' or c == '/' or c == '%')
		{
			tokens.push_back({ TokenVari::Operator, std::string(1, c) });

			++i;
			continue;
		}

	}

	return tokens;
}

int GetPrecedence(const std::string& op)
{
	if (op == "*" or op == "/" or op == "%")
		return 3;
	if (op == "+" or op == "-")
		return 2;

	return 0;
}