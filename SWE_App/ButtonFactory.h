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
};

