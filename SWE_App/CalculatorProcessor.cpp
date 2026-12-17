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

std::vector<Token> ConvertToRPN(const std::vector<Token>& tokens)
{
	std::vector<Token> output;
	std::stack<Token> operators;

	bool expectingOperand = true;

	for (const Token& token : tokens)
	{
		if (token.vari == TokenVari::Number)
		{
			if (!expectingOperand)
				throw std::runtime_error("Missing Operator");

			output.push_back(token);
			expectingOperand = false;
		}

		else if (token.vari == TokenVari::Function)
		{
			if (!expectingOperand)
				throw std::runtime_error("Missing Operator");

			operators.push(token);
		}

		else if (token.vari == TokenVari::Operator)
		{
			Token current = token;

			if (expectingOperand)
			{
				if (current.text == "-")
					current.text = "neg";
				else if (current.text == "+")
					current.text = "pos";

				else
					throw std::runtime_error("Invalid Operator");
			}

			while (!operators.empty() and operators.top().vari != TokenVari::Function)
			{
				Token top = operators.top();

				bool isFunction = top.vari == TokenVari::Function;
				bool higherPrecedence = top.vari == TokenVari::Operator and GetPrecedence(top.text) > GetPrecedence(current.text);
				bool equalPrecedence = top.vari == TokenVari::Operator and GetPrecedence(top.text) == GetPrecedence(current.text);
				bool lesserPrecedence = top.vari == TokenVari::Operator and GetPrecedence(top.text) < GetPrecedence(current.text);

				bool leftAssociative = current.text != "neg" and current.text != "pos";

				if (isFunction or higherPrecedence or equalPrecedence and leftAssociative)
				{
					output.push_back(top);
					operators.pop();
				}
				else
				{
					break;
				}
			}

			operators.push(current);
			expectingOperand = true;
		}
	}

	if (expectingOperand and !tokens.empty())
		throw std::runtime_error("Incomplete equation");

	while (!operators.empty())
	{
		output.push_back(operators.top());
		operators.pop();
	}

	if (tokens.empty())
		throw std::runtime_error("Empty equation");

	return output;

}

double EvaluateRPN(const std::vector<Token>& tokens)
{
	std::stack<double> numbers;

	for (const Token& token : tokens)
	{
		if (token.vari == TokenVari::Number)
		{
			numbers.push(token.value);
		}

		else if (token.vari == TokenVari::Function or token.vari == TokenVari::Operator and token.text == "pos" or token.text == "neg")
		{
			if (numbers.empty())
				throw std::runtime_error("Missing Operand");

			double number = numbers.top();
			numbers.pop();

			double result = 0;

			if (token.text == "sin")
				result = std::sin(number);
			else if (token.text == "cos")
				result = std::cos(number);
			else if (token.text == "tan")
				result = std::tan(number);
			else if (token.text == "neg")
				result = -number;
			else if (token.text == "pos")
				result = number;

			numbers.push(result);
		}

		else if (token.vari == TokenVari::Operator)
		{
			if (numbers.size() < 2)
				throw std::runtime_error("Missing Operands");

			double second = numbers.top();
			numbers.pop();
			double first = numbers.top();
			numbers.pop();

			double result = 0;

			if (token.text == "+")
				result = first + second;
			else if (token.text == "-")
				result = first - second;
			else if (token.text == "*")
				result = first * second;
			else if (token.text == "/")
			{
				if (second == 0)
					throw std::runtime_error("Divded by zero");
				result = first / second;
			}
			else if (token.text == "%")
			{
				if (second == 0)
					throw std::runtime_error("Modulo by zero");
				result = std::fmod(first, second);
			}

			numbers.push(result);
		}

	}

	if (numbers.size() != 1)
		throw std::runtime_error("Invalid Expression");

	double result = numbers.top();

	if (!std::isfinite(result))
		throw std::runtime_error("Invaild result");

	return result;
}

double CalculatorProcessor::Calculate(const wxString& expression)
{
	std::string input = expression.ToStdString();

	std::vector<Token> tokens = Tokenize(input);
	std::vector<Token> rpn = ConvertToRPN(tokens);

	return EvaluateRPN(rpn);
}