#pragma once
#include <wx/wx.h>
#include <cmath>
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

		wxString buttons[] = {
			"sin", "cos", "tan", "C",
			"7", "8", "9", "/",
			"4", "5", "6", "*",
			"1", "2", "3", "-",
			"+/-", "0", ".", "+",
			"DEL", "%", "=", ""
		};


		for (int i = 0; i < 24; ++i)
		{
			if (buttons[i].IsEmpty())
			{
				grid->Add(new wxPanel(panel), 1, wxEXPAND);
				continue;
			}

			wxButton* button = new wxButton(panel, wxID_ANY, buttons[i]);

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
	}
};

