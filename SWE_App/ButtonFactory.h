#pragma once
#include <wx/wx.h>

class ButtonFactory
{
public:

	static wxButton* CreateButton(wxWindow* parent, const wxString& label, wxWindowID id = wxID_ANY); //standard

	//numbers
	static wxButton* Create0Button(wxWindow* parent);
	static wxButton* Create1Button(wxWindow* parent);
	static wxButton* Create2Button(wxWindow* parent);
	static wxButton* Create3Button(wxWindow* parent);
	static wxButton* Create4Button(wxWindow* parent);
	static wxButton* Create5Button(wxWindow* parent);
	static wxButton* Create6Button(wxWindow* parent);
	static wxButton* Create7Button(wxWindow* parent);
	static wxButton* Create8Button(wxWindow* parent);
	static wxButton* Create9Button(wxWindow* parent);

	//binary
	static wxButton* CreateAddButton(wxWindow* parent);
	static wxButton* CreateSubButton(wxWindow* parent);
	static wxButton* CreateMultButton(wxWindow* parent);
	static wxButton* CreateDivideButton(wxWindow* parent);
	static wxButton* CreateModuloButton(wxWindow* parent);

	//trig
	static wxButton* CreateSinButton(wxWindow* parent);
	static wxButton* CreateCosButton(wxWindow* parent);
	static wxButton* CreateTanButton(wxWindow* parent);

	//other
	static wxButton* CreateEqualsButton(wxWindow* parent);
	static wxButton* CreateClearButton(wxWindow* parent);
	static wxButton* CreateDelButton(wxWindow* parent);
	static wxButton* CreateDecimalButton(wxWindow* parent);
	static wxButton* CreateNegativeButton(wxWindow* parent);
};

