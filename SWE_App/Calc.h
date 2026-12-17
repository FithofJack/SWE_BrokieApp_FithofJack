#pragma once
#include <wx/wx.h>
#include <cmath>
#include "ButtonFactory.h"
#include "CalculatorProcessor.h"
#include <exception>
#include <string>

class Calc : public wxFrame
{
private:
	wxTextCtrl* display = nullptr;

	//double firstNumber = 0; //Outdated
	//wxString op = "";
	//bool newNumber = true;
	bool expectingOperand = true;
	bool resultShown = false;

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
			if (resultShown)
			{
				display->SetValue("0");
				resultShown = false;
				expectingOperand = true;
			}

			current = display->GetValue();

			if (current == "0" and expectingOperand)
				display->SetValue(value);
			else
				display->AppendText(value);

			expectingOperand = false;

			return;

		}

		//clear
		if (value == "C")
		{
			display->SetValue("0");
			expectingOperand = true;
			resultShown = false;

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
			resultShown = false;

			std::string expression = current.ToStdString();

			if (!expression.empty())
			{
				char last = expression.back();

				expectingOperand = last == '+' or last == '-' or last == '*' or last == '/' or last == '%';
			}
			else
				expectingOperand = true;

			return;
		}

		//sign change
		if (value == "+/-")
		{
			if (resultShown)
			{
				current = "-" + current;
				display->SetValue(current);
				resultShown = false;
				expectingOperand = false;
			}
			else if (expectingOperand)
			{
				if (current == "0")
					display->SetValue("-");
				else
					display->AppendText("-");
			}
			else
			{
				display->AppendText("*-");
				expectingOperand = true;
			}

			return;
		}

		//Decimal
		if (value == ".")
		{
			if (resultShown)
			{
				display->SetValue("0.");
				resultShown = false;
				expectingOperand = false;
				return;
			}

			std::string expression = current.ToStdString();
			size_t position = expression.find_last_of("+-*/%");
			std::string lastNumber = expression.substr(position == std::string::npos ? 0 : position + 1);

			if (lastNumber.find('.') == std::string::npos)
			{
				if (expectingOperand)
					display->AppendText("0.");
				else
					display->AppendText(".");

				expectingOperand = false;
			}

			return;
		}

		double douNumber;
		current.ToDouble(&douNumber);

		//Trig
		if (value == "sin" or value == "cos" or value == "tan")
		{
			if (resultShown)
			{
				display->SetValue(value + "(" + current + ")");
				resultShown = false;
				expectingOperand = false;
			}
			else
			{
				if (!expectingOperand)
					display->AppendText("*");
				display->AppendText(value);
				expectingOperand = true;
			}

			return;
		}

		//Binary
		if (value == "+" or value == "-" or value == "*" or value == "/" or value == "%")
		{
			if (resultShown)
				resultShown = false;
			if (expectingOperand)
			{
				if (value == "-")
				{
					display->AppendText("-");
					return;
				}
				return;
			}
			display->AppendText(value);

			expectingOperand = true;
		}

		//Equals
		if (value == "=")
		{
			try
			{
				double result = CalculatorProcessor::GetInstance()->Calculate(display->GetValue());
				display->SetValue(wxString::Format("%.12g", result));
				resultShown = true;
				expectingOperand = true;
			}
			catch (const std::exception&)
			{
				display->SetValue("Error");
				resultShown = true;
				expectingOperand = true;
			}

			return;
		}

	}
};

