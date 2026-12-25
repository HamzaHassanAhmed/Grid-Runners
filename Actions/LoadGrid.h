#pragma once
#include "Action.h"
class LoadGrid :public Action
{
public:
	LoadGrid(ApplicationManager* pApp);
	void Execute();
	virtual void ReadActionParameters();
	~LoadGrid();
};
