#include "AddCardAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"
#include "CardSeven.h"


AddCardAction::AddCardAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

void AddCardAction::CancelAction()
{
	cancelflag = true;
}

AddCardAction::~AddCardAction()
{}
// Complete the function with all Card validation DONE
void AddCardAction::getValidCell(CellPosition& pos)
{
	// Get pointers to Input / Output interfaces from Grid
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
			CancelAction();
			return;
		}
		CellPosition p (x,y,true);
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
void AddCardAction::ReadActionParameters()
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below -- DONE


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	// 2- Read a correct "cardPosition" parameter (its cell position) and set its data member, of course you have to use AddCardAction::getValidCell()
	pOut->PrintMessage("Click on Card Cell.");
	CellPosition cardpos;
	getValidCell(cardpos);
	cardPosition = cardpos;
	if (!cancelflag) {
		// 3- Read a correct "cardNumber" parameter and set its data member
		bool valid = false;
		while (!valid) {
			pOut->PrintMessage("Enter a card number (1-7)");
			int cardnum = pIn->GetInteger(pOut);
			if (cardnum < 1 || cardnum > 7) {
				pGrid->PrintErrorMessage("Error: Your entered number is not between (1-7)! Please enter a number in that range.");
				continue;
			}
			cardNumber = cardnum;
			valid = true;
		}
	}

	// 4- Clear status bar
	pOut->ClearStatusBar();
}

void AddCardAction::Execute()
{
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below -- DONE


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- The first line of any Action Execution is to read its parameter first
	ReadActionParameters();
	if (!cancelflag) {

		// 2- Switch case on cardNumber data member and create the appropriate card object type
		Card* pCard = NULL; // will point to the card object type
		switch (cardNumber)
		{
		case 1:
			pCard = new CardOne(cardPosition);
			break;
		case 2:
			pCard = new CardTwo(cardPosition);
			break;
		case 3:
			pCard = new CardThree(cardPosition);
			break;
		case 4:
			pCard = new CardFour(cardPosition);
			break;
		case 5:
			pCard = new CardFive(cardPosition);
			break;
		case 6:
			pCard = new CardSix(cardPosition);
		break;
		case 7:
			pCard = new CardSeven(cardPosition);
			break;
		default:break;


		}
		// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)
		if (pCard)
		{
			// A- We get a pointer to the Grid from the ApplicationManager
			Grid* pGrid = pManager->GetGrid();

			// B- Make the "pCard" reads its card parameters: ReadCardParameters(), It is virtual and depends on the card type
			pCard->ReadCardParameters(pGrid);

			// C- Add the card object to the GameObject of its Cell:

			pGrid->AddObjectToCell(pCard);
		}
		// Here, the card is created and added to the GameObject of its Cell, so we finished executing the AddCardAction
	}



}
