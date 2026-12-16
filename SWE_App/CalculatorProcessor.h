#pragma once
#include <wx/wx.h>

class CalculatorProcessor
{
private:
	CalculatorProcessor();

public:

	static CalculatorProcessor* GetInstance();

	double Calculate(const wxString& text);
};

