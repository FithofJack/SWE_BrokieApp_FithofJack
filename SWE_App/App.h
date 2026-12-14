#pragma once
#include <wx/wx.h>
#include <cmath>

class App : public wxFrame
{
private:
	wxTextCtrl* display;

	double number = 0;
	wxString op = "";
	bool newNumber = true;

public:
	
};

