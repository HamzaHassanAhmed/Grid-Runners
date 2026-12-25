#pragma once
#include "Action.h"
class CutCard :public Action
{
public:
	CutCard(ApplicationManager* pApp);
	void getValidCell(CellPosition& pos);
	void Execute();
	void ReadActionParameters();
	~CutCard();
};