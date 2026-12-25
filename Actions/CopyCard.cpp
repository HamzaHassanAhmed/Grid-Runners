#include "CopyCard.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"

CopyCard::CopyCard(ApplicationManager* pApp):Action(pApp)
{
	cancelflag = false;

}
void CopyCard::getValidCell(CellPosition& pos)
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
		else{
			pos = p;
			valid = true;
		}


	}


}
void CopyCard::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	pOut->PrintMessage("Click on a Existing Card.");
	CellPosition pos;
	getValidCell(pos);
	if (!cancelflag) {
		pGrid->SetClipboard(pGrid->HasCard(pos));
		pGrid->setisCut(false);
		pGrid->PrintErrorMessage("Card copied successfully. Click to continue...");
	}
	pOut->ClearStatusBar();
}
void CopyCard::Execute()
{
	ReadActionParameters();
}



CopyCard::~CopyCard()
{
}
