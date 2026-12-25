#pragma once
#include "Action.h"
class SaveGrid :public Action
{	
	public:
	SaveGrid(ApplicationManager* pApp);
	void Execute();
	virtual void ReadActionParameters();
	~SaveGrid();
};

