#pragma once
#include "Action.h"
class InputDice :public Action
{
public:
	InputDice(ApplicationManager* pApp);
	virtual void ReadActionParameters();

	virtual void Execute();
	~InputDice();
};