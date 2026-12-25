#include "InputDice.h"
#include "Elevator.h"
#include "Grid.h"
#include "Player.h"
#include "Card.h"
#include "RollDiceAction.h"
InputDice::InputDice(ApplicationManager* pApp) :Action(pApp) {

}
void InputDice::ReadActionParameters() {

}
void InputDice::Execute() {
	Grid* pGrid = pManager->GetGrid();
	if (pGrid->GetEndGame()) {
		//TODO
		pGrid->PrintErrorMessage("Game is ended. Click to continue.");
	}

	else {
		Player* currentPlayer = pGrid->GetCurrentPlayer();
		if (currentPlayer->GetTurnsToSkip()) {
			pGrid->PrintErrorMessage("Player" + to_string(currentPlayer->getPlayerNum()) + " has been skipped from this turn.");
			currentPlayer->SetTurnsToSkip(currentPlayer->GetTurnsToSkip() - 1);
			currentPlayer->Move(pGrid, 0);
		}
		else {
			if (currentPlayer->GetWallet() < 5) {
				pGrid->PrintErrorMessage("you do not have enough coins to perform the action. Click to continue..");
				Action* pAct = new RollDiceAction(pManager);
				pAct->Execute();
				delete pAct;
				return;
			}
			else {
				int inDiceNum = 0;
				Grid* pGrid = pManager->GetGrid();
				Output* pOut = pGrid->GetOutput();
				Input* pIn = pGrid->GetInput();
				int maxDiceNum = currentPlayer->GetWallet() / 5 >= 6 ? 6 : currentPlayer->GetWallet() / 5;

				bool valid = false;
				while (!valid) {
					pOut->PrintMessage("please enter a dice value between 1-" + to_string(maxDiceNum) + " or enter -1 to roll a random number");
					inDiceNum = pIn->GetInteger(pOut);
					pOut->ClearStatusBar();
					if (!(inDiceNum == -1 || (inDiceNum <= maxDiceNum && inDiceNum >= 1))) {
						pGrid->PrintErrorMessage("Error: Your entered number is not between (1-" + to_string(maxDiceNum) + ")!Please enter a number in that range. or -1 to Roll Random Dice");
						continue;
					}
					valid = true;
				}
				if (inDiceNum == -1) {
					Action* pAct = new RollDiceAction(pManager);
					pAct->Execute();
					delete pAct;
					return;

				}
				else {
					currentPlayer->SetWallet(currentPlayer->GetWallet() - inDiceNum * 5);
					currentPlayer->Move(pGrid, inDiceNum);
				}


			}

		}
			pGrid->AdvanceCurrentPlayer();
	}
}
InputDice::~InputDice() {

}