#include "CardThree.h"

CardThree::CardThree(const CellPosition& pos) : Card(pos)
{}

CardThree::~CardThree()
{}
// Reads no parameters as Card Three only skips 2 turns and does not take any parameters from the user
void CardThree::ReadCardParameters(Grid * pGrid)
{}

// Draws Card Three on the grid
void CardThree::Draw(Output* pOut) const
{
	pOut->DrawCell(position, 3);
}

// Sets the TurnsToSkip for the player to 2
void CardThree::Apply(Grid * pGrid, Player * pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card 3. Click to continue...");
	pPlayer->SetTurnsToSkip(2);
	pGrid->PrintErrorMessage("Card 3 Applied! You won't play the next 2 turns.");

}

void CardThree::Save(ofstream& OutFile)
{
	OutFile << "3" << " " << position.GetCellNum() << endl;
}
void CardThree::Load(ifstream& InFile)
{}
