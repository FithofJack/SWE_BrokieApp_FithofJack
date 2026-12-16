#include "ButtonFactory.h"

wxButton* ButtonFactory::CreateButton(wxWindow* parent, const wxString& label, wxWindowID id)
{
    wxButton* button = new wxButton(parent, id, label);

    button->SetFont(wxFont(12, wxFONTFAMILY_DECORATIVE, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    button->SetMinSize(wxSize(60, 50));

    return button;
}

wxButton* ButtonFactory::Create0Button(wxWindow* parent)
{
    return CreateButton(parent, "0");
}
wxButton* ButtonFactory::Create1Button(wxWindow* parent)
{
    return CreateButton(parent, "1");
}
wxButton* ButtonFactory::Create2Button(wxWindow* parent)
{
    return CreateButton(parent, "2");
}
wxButton* ButtonFactory::Create3Button(wxWindow* parent)
{
    return CreateButton(parent, "3");
}
wxButton* ButtonFactory::Create4Button(wxWindow* parent)
{
    return CreateButton(parent, "4");
}
wxButton* ButtonFactory::Create5Button(wxWindow* parent)
{
    return CreateButton(parent, "5");
}
wxButton* ButtonFactory::Create6Button(wxWindow* parent)
{
    return CreateButton(parent, "6");
}
wxButton* ButtonFactory::Create7Button(wxWindow* parent)
{
    return CreateButton(parent, "7");
}
wxButton* ButtonFactory::Create8Button(wxWindow* parent)
{
    return CreateButton(parent, "8");
}
wxButton* ButtonFactory::Create9Button(wxWindow* parent)
{
    return CreateButton(parent, "");
}
