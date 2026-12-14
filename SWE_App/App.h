#pragma once
#include <wx/wx.h>
#include <cmath>
#include "Calc.h"

class App : public wxApp //inherit from wxApp
{
public:
	bool OnInit() override
	{
		Calc* calc = new Calc();
		calc->Show(true);

		return true;
	}
};

wxIMPLEMENT_APP(App);