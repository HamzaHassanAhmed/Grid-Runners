#include "RollDiceAction.h"
#include "Elevator.h"
#include "Grid.h"
#include "Player.h"
#include "Card.h"

#include <time.h> // used to in srand to generate random numbers with different seed

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{
	// no parameters to read from user
}

void RollDiceAction::Execute()
{
		
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Check if the Game is ended (Use the GetEndGame() function of pGrid), if yes, make the appropriate action
	Grid* pGrid = pManager->GetGrid();
	if (pGrid->GetEndGame()) {
		//TODO
		pGrid->PrintErrorMessage("Game has ended. Click to continue.");
	}
	
	// -- If not ended, do the following --:
	else {
		//TODO maybe not completed

		// 2- Generate a random number from 1 to 6 --> This step is done for you
		srand((int)time(NULL)); // time is for different seed each run
		int diceNumber = 1 + rand() % 6; // from 1 to 6 --> should change seed
		// 3- Get the "current" player from pGrid
		Player* currentPlayer = pGrid->GetCurrentPlayer();
		// 4- Move the currentPlayer using function Move of class player
		if (currentPlayer->GetTurnsToSkip()) {
			pGrid->PrintErrorMessage("Player" + to_string(currentPlayer->getPlayerNum()) + " has been skipped from this turn.");
			currentPlayer->SetTurnsToSkip(currentPlayer->GetTurnsToSkip() - 1);
			currentPlayer->Move(pGrid, 0);
		}
		else {
			if (currentPlayer->GetTurnCount() < 3)
				pGrid->PrintErrorMessage("Player" + to_string(currentPlayer->getPlayerNum()) + " rolled A " + to_string(diceNumber) + ". Click to continue...");
			currentPlayer->Move(pGrid, diceNumber);
		}
		// 5- Advance the current player number of pGrid
		pGrid->AdvanceCurrentPlayer();
		if ((pGrid->SomeOneHasFinished()) && (pGrid->GetCurrentPlayer()->getPlayerNum() == 0)) {
			pGrid->CheckForWinner();
		}
		// NOTE: the above guidelines are the main ones but not a complete set (You may need to add more steps).
	}
}

RollDiceAction::~RollDiceAction()
{
}
