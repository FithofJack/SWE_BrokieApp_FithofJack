#include "../SWE_App/CalculatorProcessor.h"
#include "../SWE_App/ButtonFactory.h"
#include <iostream>
#include <cassert>
#include <wx/wx.h>
#include "CalculatorProcessorTests.h"

class TestApp : public wxApp
{
public:
	bool OnInit() override
	{
		CalculatorProcessorTests::CalculatorTest();

		wxFrame parent(nullptr, wxID_ANY, "test");

		//tests
		//generic test
		wxButton* button = ButtonFactory::CreateButton(&parent, "Test");
		assert(button->GetLabel() == "Test");
		//test 0
		button = ButtonFactory::Create0Button(&parent);
		assert(button->GetLabel() == "0");
		//test 1
		button = ButtonFactory::Create1Button(&parent);
		assert(button->GetLabel() == "1");
		//test 2
		button = ButtonFactory::Create2Button(&parent);
		assert(button->GetLabel() == "2");
		//test Add
		button = ButtonFactory::CreateAddButton(&parent);
		assert(button->GetLabel() == "+");
		//test Sub
		button = ButtonFactory::CreateSubButton(&parent);
		assert(button->GetLabel() == "-");
		//test Mult
		button = ButtonFactory::CreateMultButton(&parent);
		assert(button->GetLabel() == "*");
		//random tests
		//bleh
		button = ButtonFactory::CreateButton(&parent, "RAH");
		assert(button->GetLabel() == "RAH");
		//bleh
		button = ButtonFactory::CreateButton(&parent, "lippity-doo");
		assert(button->GetLabel() == "lippity-doo");
		//bleh
		button = ButtonFactory::CreateButton(&parent, "uhhh");
		assert(button->GetLabel() == "uhhh");

		std::cout << "All ButtonFactory tests passed, yippie\n";

		return false;
	}
};


wxIMPLEMENT_APP_NO_MAIN(TestApp);

int main(int gc, char** gv)
{
	wxEntryStart(gc, gv);
	wxTheApp->CallOnInit();
	wxTheApp->OnExit();
	wxEntryCleanup();

	return 0;
}