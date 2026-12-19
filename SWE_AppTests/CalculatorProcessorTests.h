#pragma once
#include "CalculatorProcessorTests.h"
#include "../SWE_App/CalculatorProcessor.h"
#include "../SWE_App/ButtonFactory.h"
#include <cmath>
#include <iostream>
#include <cassert>

class CalculatorProcessorTests
{
public:

	static void CalculatorTest()
	{
		CalculatorProcessor* calc = CalculatorProcessor::GetInstance();

		//tests

		//addition
		assert(calc->Calculate("5+3") == 8.0);
		//subtraction
		assert(calc->Calculate("5-3") == 2.0);
		//multiplication
		assert(calc->Calculate("5*3") == 15);
		//division
		assert(calc->Calculate("5/5") == 1.0);
		//modulo
		assert(calc->Calculate("10%3") == 1.0);
		//sin
		assert(calc->Calculate("0+sin5") - std::sin(5.0) < 0.000001);
		//cos
		assert(calc->Calculate("0+cos5") - std::cos(5.0) < 0.000001);
		//tan
		assert(calc->Calculate("0+tan5") - std::tan(5.0) < 0.000001);
		//order
		assert(calc->Calculate("5+3*3") == 14.0);
		//expression
		assert(calc->Calculate("2+2.5/sin5") - -0.60708803192 < 0.000001);

		std::cout << "All Calc Processor tests passed\n";
	}
};

