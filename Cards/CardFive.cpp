#include "CardFive.h"

CardFive::CardFive(const CellPosition& pos) :Card(pos), stepstoMove(0) {}


CardFive::~CardFive() {}


void CardFive::ReadCardParameters(Grid* pGrid) {
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("New Card 5: Enter number of steps to move the landing player forward...");
	stepstoMove = pIn->GetInteger(pOut);
	while (stepstoMove <= 0)
	{
		pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
		stepstoMove = pIn->GetInteger(pOut);
	}
	pOut->ClearStatusBar();
}


void CardFive::Apply(Grid* pGrid, Player* pPlayer) {
	pGrid->PrintErrorMessage("You have reached Card 5. Click to continue ...");
	CellPosition pos = pPlayer->GetCell()->GetCellPosition();
	pos.AddCellNum(stepstoMove);
	pGrid->UpdatePlayerCell(pPlayer, pos);
	pGrid->PrintErrorMessage("Card 5 executed: Moved  " + to_string(stepstoMove) + " steps.");
}


void CardFive::Save(ofstream& OutFile)
{
	OutFile << "5" << " " << position.GetCellNum() << " " << stepstoMove << endl;
}


void CardFive::Load(ifstream& InFile)
{
	InFile >> stepstoMove;
}


void CardFive::Draw(Output* pOut) const {
	pOut->DrawCell(position, 5);
}