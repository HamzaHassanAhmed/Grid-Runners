#include "Action.h"

Action::Action(ApplicationManager *pApp) : pManager(pApp)
{
	cancelflag = false;
	// The constructor initializes the ApplicationManager pointer data member
}

Action::~Action()
{
}

