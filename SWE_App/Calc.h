#pragma once
#include <wx/wx.h>
#include <cmath>
#include "ButtonFactory.h"

class Calc : public wxFrame
{
private:
	wxTextCtrl* display = nullptr;

	double firstNumber = 0;
	wxString op = "";
	bool newNumber = true;

public:
	Calc() : wxFrame(nullptr, wxID_ANY, "Calc", wxDefaultPosition, wxSize(300, 500))
	{
		//display + local variable init
		wxPanel* panel = new wxPanel(this);

		wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);

		display = new wxTextCtrl(panel, wxID_ANY, "0", wxDefaultPosition, wxDefaultSize, wxTE_RIGHT | wxTE_READONLY);

		display->SetFont(wxFont(20, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));

		sizer->Add(display, 0, wxEXPAND | wxALL, 10);

		//buttons
		wxGridSizer* grid = new wxGridSizer(6, 4, 5, 5);

		wxButton* buttons[] = {
			ButtonFactory::CreateSinButton(panel), ButtonFactory::CreateCosButton(panel), ButtonFactory::CreateTanButton(panel), ButtonFactory::CreateClearButton(panel),
			ButtonFactory::Create7Button(panel), ButtonFactory::Create8Button(panel), ButtonFactory::Create9Button(panel), ButtonFactory::CreateDivideButton(panel),
			ButtonFactory::Create4Button(panel), ButtonFactory::Create5Button(panel), ButtonFactory::Create6Button(panel), ButtonFactory::CreateMultButton(panel),
			ButtonFactory::Create1Button(panel), ButtonFactory::Create2Button(panel), ButtonFactory::Create3Button(panel), ButtonFactory::CreateSubButton(panel),
			ButtonFactory::CreateNegativeButton(panel), ButtonFactory::Create0Button(panel), ButtonFactory::CreateDecimalButton(panel), ButtonFactory::CreateAddButton(panel),
			ButtonFactory::CreateDelButton(panel), ButtonFactory::CreateModuloButton(panel), ButtonFactory::CreateEqualsButton(panel)
		};


		for (wxButton* button : buttons)
		{
			grid->Add(button, 1, wxEXPAND);

			button->Bind(wxEVT_BUTTON, &Calc::ButtonClick, this);
		}

		sizer->Add(grid, 1, wxEXPAND | wxALL, 10);

		panel->SetSizer(sizer);



	}

	void ButtonClick(wxCommandEvent& click)
	{
		wxButton* button = dynamic_cast<wxButton*>(click.GetEventObject());

		wxString value = button->GetLabel();
		wxString current = display->GetValue();

		//button if statements

		//numbers
		if (value.length() == 1 and value[0] >= '0' and value[0] <= '9')
		{
			if (newNumber || current == "0")
			{
				display->SetValue(value);
				newNumber = false;
			}
			else
			{
				display->AppendText(value);
			}
			return;

		}

		//clear
		if (value == "C")
		{
			display->SetValue("0");
			firstNumber = 0;
			op = "";
			newNumber = true;
			return;
		}

		//delete
		if (value == "DEL")
		{
			if (current.Length() > 1)
				current.RemoveLast();
			else
				current = "0";

			if (current == "-")
				current = "0";

			display->SetValue(current);

			return;
		}

		//sign change
		if (value == "+/-")
		{
			if (current.StartsWith("-"))
			{
				current.Remove(0, 1);
			}
			else
				current.Prepend("-");

			display->SetValue(current);
			return;
		}

		//Decimal
		if (value == ".")
		{
			if (newNumber)
			{
				newNumber = false;
			}
			if (!current.Contains("."))
				display->AppendText(".");

			return;
		}

		double douNumber;
		current.ToDouble(&douNumber);

		//Trig
		if (value == "sin" or value == "cos" or value == "tan")
		{
			const double pie = 3.141592653589793;
			double radian = douNumber * pie / 180.0;

			if (value == "sin")
				douNumber = sin(radian);
			else if (value == "cos")
				douNumber = cos(radian);
			else
				douNumber = tan(radian);

			display->SetValue(wxString::Format("%g", douNumber));

			newNumber = false;
			firstNumber = douNumber;
			return;
		}

		//Binary
		if (value == "+" or value == "-" or value == "*" or value == "/" or value == "%")
		{
			firstNumber = douNumber;
			op = value;
			newNumber = true;
		}

		//Equals
		if (value == "=")
		{
			if (op.IsEmpty())
				return;

			double result = 0;

			if (op == "+")
				result = firstNumber + douNumber;
			else if (op == "-")
				result = firstNumber - douNumber;
			else if (op == "*")
				result = firstNumber * douNumber;
			else if (op == "/")
			{
				if (douNumber == 0)
				{
					display->SetValue("Error");
					op = "";
					newNumber = true;
					return;
				}

				result = firstNumber / douNumber;
			}
			else if (op == "%")
			{
				if (douNumber == 0)
				{
					display->SetValue("Error");
					op = "";
					newNumber = true;
					return;
				}

				result = fmod(firstNumber, douNumber);

			}

			display->SetValue(wxString::Format("%g", result));
			op = "";
			newNumber = false;
			firstNumber = result;
			return;
		}
	}
};

