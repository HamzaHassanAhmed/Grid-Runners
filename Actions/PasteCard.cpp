#include "PasteCard.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include"CardOne.h"
#include"CardTwo.h"
#include"CardThree.h"
#include"CardFour.h"
#include"CardFive.h"
#include"CardSix.h"
#include"CardSeven.h"
#include "DeleteObjectAction.h"
PasteCard::PasteCard(ApplicationManager* pApp) :Action(pApp)
{

}
void PasteCard::getValidCell(CellPosition& pos)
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
			cancelflag = 1;
			return;
		}
		CellPosition p(x, y, true);
		// General Validation
		if (!p.IsValidCell()) {
			pOut->PrintMessage("Error: Card cannot be placed out of the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		// Validation if there is a card at that position
		if (pGrid->HasCard(p)) {
			pOut->PrintMessage("Error: Cell already has a card! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		// Validation if there is an elevator at that position
		if (pGrid->HasElevator(p)) {
			pOut->PrintMessage("Error: Cell has an Elevator! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		// Validation , Cannot place card at start cell or end cell
		if (p.GetCellNum() == 1 || p.GetCellNum() == 99) {
			pOut->PrintMessage("Error: Card cannot be placed on Start Cell (1) or End Cell (99)! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
			continue;
		}
		pos = p;
		valid = true;
	}


}
void PasteCard::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	Card* clip = pGrid->GetClipboard();
	if (clip == NULL) {
		pGrid->PrintErrorMessage("Clipboard is empty. Click to continue ...");
		pOut->ClearStatusBar();
		return;
	}
	pOut->PrintMessage("Click on Card Cell.");
	CellPosition pos;
	getValidCell(pos);
	if (!cancelflag) {
		
		bool isCut =pGrid->GetisCut();
		Card* newCard = NULL;
		CellPosition oldCell = clip->GetPosition();
		if (dynamic_cast<CardOne*>(clip))
			newCard = new CardOne(*dynamic_cast<CardOne*>(clip));
		else if (dynamic_cast<CardTwo*>(clip))
			newCard = new CardTwo(*dynamic_cast<CardTwo*>(clip));
		else if (dynamic_cast<CardThree*>(clip))
			newCard = new CardThree(*dynamic_cast<CardThree*>(clip));
		else if (dynamic_cast<CardFour*>(clip))
			newCard = new CardFour(*dynamic_cast<CardFour*>(clip));
		else if (dynamic_cast<CardFive*>(clip))
			newCard = new CardFive(*dynamic_cast<CardFive*>(clip));
		else if (dynamic_cast<CardSix*>(clip))
			newCard = new CardSix(*dynamic_cast<CardSix*>(clip));
		else if (dynamic_cast<CardSeven*>(clip))
			newCard = new CardSeven(*dynamic_cast<CardSeven*>(clip));
		
		if (newCard)
		{
			newCard->setCardPosition(pos);
			pGrid->AddObjectToCell(newCard);
			if (isCut) {
				pGrid->setisCut(false);
				pGrid->SetClipboard(newCard);
				DeleteObjectAction d(pManager);
				d.deleteforCut(oldCell);

			}
		}

		
		pGrid->PrintErrorMessage("Card Pasted successfully.Click to continue...");

	}
	pOut->ClearStatusBar();
}
void PasteCard::Execute()
{
	ReadActionParameters();
}



PasteCard::~PasteCard()
{
}