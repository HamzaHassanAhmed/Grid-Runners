#include "CardSix.h"

CardSix::CardSix(const CellPosition& pos) :Card(pos), stepstoMove(0) {}
CardSix::~CardSix() {}
void CardSix::ReadCardParameters(Grid* pGrid) {
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("New Card 6: Enter number of steps to move the landing player backward...");
	stepstoMove = pIn->GetInteger(pOut);
	while (stepstoMove <= 0)
	{
		pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
		stepstoMove = pIn->GetInteger(pOut);
	}
	pOut->ClearStatusBar();
}
void CardSix::Apply(Grid* pGrid, Player* pPlayer) {
	pGrid->PrintErrorMessage("You have reached Card 6. Click to continue ...");
	CellPosition pos = pPlayer->GetCell()->GetCellPosition();
	int negSteps = -stepstoMove;
	pos.AddCellNum(negSteps);
	pGrid->UpdatePlayerCell(pPlayer, pos);
	pGrid->PrintErrorMessage("Card 6 executed: Moved " + to_string(stepstoMove) + " steps backward.");
}
void CardSix::Save(ofstream& OutFile)
{
	OutFile << "6" << " " << position.GetCellNum() << " " << stepstoMove << endl;
}
void CardSix::Load(ifstream& InFile)
{
	InFile >> stepstoMove;
}
void CardSix::Draw(Output* pOut) const {
	pOut->DrawCell(position, 6);
}