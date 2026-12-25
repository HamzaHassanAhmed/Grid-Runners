#pragma once
#include "Action.h"
class CopyCard:public Action
{
public:
	CopyCard(ApplicationManager* pApp);
	void getValidCell(CellPosition& pos);
	void Execute();
	void ReadActionParameters();
	~CopyCard();
};

