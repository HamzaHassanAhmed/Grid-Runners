#pragma once
#include "Action.h"
class PasteCard :public Action
{
public:
	PasteCard(ApplicationManager* pApp);
	void getValidCell(CellPosition& pos);
	void Execute();
	void ReadActionParameters();
	~PasteCard();
};