#pragma once
#include "Action.h"
class DeleteObjectAction :public Action {
	bool cancelflag=false;
	CellPosition dCell;
public:
	DeleteObjectAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual void CancelAction();
	void deleteforCut(CellPosition& cell);
	virtual ~DeleteObjectAction();
};
