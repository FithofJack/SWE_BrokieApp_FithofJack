#include "ButtonFactory.h"

wxButton* ButtonFactory::CreateButton(wxWindow* parent, const wxString& label, wxWindowID id)
{
    wxButton* button = new wxButton(parent, id, label);

    button->SetFont(wxFont(12, wxFONTFAMILY_DECORATIVE, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
    button->SetMinSize(wxSize(60, 50));

    return button;
}

//numbers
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
    return CreateButton(parent, "9");
}


//binary
wxButton* ButtonFactory::CreateAddButton(wxWindow* parent)
{
    return CreateButton(parent, "+");
}

wxButton* ButtonFactory::CreateSubButton(wxWindow* parent)
{
    return CreateButton(parent, "-");
}

wxButton* ButtonFactory::CreateMultButton(wxWindow* parent)
{
    return CreateButton(parent, "*");
}

wxButton* ButtonFactory::CreateDivideButton(wxWindow* parent)
{
    return CreateButton(parent, "/");
}

wxButton* ButtonFactory::CreateModuloButton(wxWindow* parent)
{
    return CreateButton(parent, "%");
}


//trig
wxButton* ButtonFactory::CreateSinButton(wxWindow* parent)
{
    return CreateButton(parent, "sin");
}

wxButton* ButtonFactory::CreateCosButton(wxWindow* parent)
{
    return CreateButton(parent, "cos");
}

wxButton* ButtonFactory::CreateTanButton(wxWindow* parent)
{
    return CreateButton(parent, "tan");
}


//other
wxButton* ButtonFactory::CreateEqualsButton(wxWindow* parent)
{
    return CreateButton(parent, "=");
}

wxButton* ButtonFactory::CreateClearButton(wxWindow* parent)
{
    return CreateButton(parent, "C");
}

wxButton* ButtonFactory::CreateDelButton(wxWindow* parent)
{
    return CreateButton(parent, "DEL");
}

wxButton* ButtonFactory::CreateDecimalButton(wxWindow* parent)
{
    return CreateButton(parent, ".");
}

wxButton* ButtonFactory::CreateNegativeButton(wxWindow* parent)
{
    return CreateButton(parent, "+/-");
}
