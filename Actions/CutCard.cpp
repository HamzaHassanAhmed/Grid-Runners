#include "CutCard.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"


CutCard::CutCard(ApplicationManager* pApp) :Action(pApp)
{
	cancelflag = false;
}
void CutCard::getValidCell(CellPosition& pos)
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	bool valid = false;
	while (!valid)
	{
		int x = -1; int y = -1;
		pIn->GetPointClicked(x, y);
		if (pIn->IsCancel(x, y))
		{
			pGrid->PrintErrorMessage("Cancel Clicked.");
			cancelflag = true;
			return;
		}
		CellPosition p(x, y, true);
		if (!p.IsValidCell() || !pGrid->HasCard(p)) {
			pOut->PrintMessage("Error: Please Choose a Cell contains a Card Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		else {
			pos = p;
			valid = true;
		}


	}


}
void CutCard::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	pOut->PrintMessage("Click on a Existing Card.");
	CellPosition pos;
	getValidCell(pos);
	if (!cancelflag) {
		pGrid->SetClipboard(pGrid->HasCard(pos));
		pGrid->setisCut(true);
		pGrid->PrintErrorMessage("Card cut successfully.Click to continue...");
	}
	pOut->ClearStatusBar();
}
void CutCard::Execute()
{
	ReadActionParameters();
}



CutCard::~CutCard()
{
}
