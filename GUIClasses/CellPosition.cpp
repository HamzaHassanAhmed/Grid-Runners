#include "CellPosition.h"
#include "UI_Info.h"

CellPosition::CellPosition () 
{
	vCell = -1; 
	hCell = -1; 
}

CellPosition::CellPosition (int v, int h)
{ 
	vCell = -1; 
	hCell = -1; 

	SetVCell(v);
	SetHCell(h);
}
//new
CellPosition::CellPosition (int x, int y,bool isXY)
{
	vCell = -1;
	hCell = -1;
	if (y >= UI.ToolBarHeight && y <= (UI.height - UI.StatusBarHeight))
	{
		int v = (y - UI.ToolBarHeight) / UI.CellHeight;
		int h = x / UI.CellWidth;
		SetVCell(v);
		SetHCell(h);
	}

	
}
//new
CellPosition::CellPosition(const CellPosition& other)
{
	this->SetHCell(other.hCell);
	this->SetVCell(other.vCell);
}

CellPosition::CellPosition (int cellNum)
{
	(*this) = GetCellPositionFromNum(cellNum);
}

//TODO -- DONE
bool CellPosition::SetVCell(int v) 
{
	if (v >= 0 && v <= NumVerticalCells - 1) {
		vCell = v;
		return true;
	}
	return false;
	
}

//TODO -- DONE
bool CellPosition::SetHCell(int h) 
{
	if (h >= 0 && h <= NumHorizontalCells - 1) {
		hCell = h;
		return true;
	}
	return false;

	
}

int CellPosition::VCell() const 
{
	return vCell;
}

int CellPosition::HCell() const 
{
	return hCell;
}

//TODO -- DONE
bool CellPosition::IsValidCell() const 
{
	if (VCell() < 0 || VCell() > (NumVerticalCells - 1) || HCell() < 0 || HCell() > (NumHorizontalCells - 1)) return false;
	return true;
}

int CellPosition::GetCellNum() const
{
	return GetCellNumFromPosition(*this);
}

//TODO -- DONE
int CellPosition::GetCellNumFromPosition(const CellPosition & cellPosition)
{
	if (cellPosition.IsValidCell()) {
		return (NumVerticalCells - 1 - cellPosition.VCell()) * NumHorizontalCells + cellPosition.HCell() + 1;
	}
	return -1;
}

//TODO -- DONE
CellPosition CellPosition::GetCellPositionFromNum(int cellNum)
{
	int vcell = (NumVerticalCells - 1) - ((cellNum - 1) / NumHorizontalCells);
	int hcell = cellNum - 1 - ((NumVerticalCells - 1 - vcell) * NumHorizontalCells);
	return CellPosition(vcell, hcell);
}

//TODO -- DONE
void CellPosition::AddCellNum (int addedNum)
{
	int cellnum = GetCellNum() + addedNum;
	if (cellnum < 99 && cellnum > 0) {
		SetVCell(GetCellPositionFromNum(cellnum).VCell());
		SetHCell(GetCellPositionFromNum(cellnum).HCell());
	}
	else if (cellnum >= 99) {
		SetVCell(0);
		SetHCell(NumHorizontalCells - 1);
	}
	else {
		SetVCell(NumVerticalCells - 1);
		SetHCell(0);
	}
}
