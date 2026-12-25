#include "CardFour.h"


CardFour::CardFour(const CellPosition& pos) : Card(pos)
{}
CardFour::~CardFour()
{}

void CardFour::ReadCardParameters(Grid * pGrid)
{}

void CardFour::Draw(Output * pOut) const
{
	pOut->DrawCell(position, 4);
}

void CardFour::Apply(Grid * pGrid, Player * pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card Four! Click to continue...");
	pGrid->PrintErrorMessage("Card 4 Applied! You get an extra turn. Click to continue...");
	int diceNumber = 1 + rand() % 6;
	pGrid->PrintErrorMessage("Player" + to_string(pPlayer->getPlayerNum()) + " rolled a " + to_string(diceNumber) + ". Click to continue...");
	pPlayer->Move(pGrid, diceNumber);
}
void CardFour::Save(ofstream& OutFile)
{
	OutFile << "4" << " " << position.GetCellNum() << endl;
}
void CardFour::Load(ifstream& InFile)
{}

