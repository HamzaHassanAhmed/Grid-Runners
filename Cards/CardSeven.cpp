#include "CardSeven.h"
CardSeven::CardSeven(const CellPosition& pos) : Card(pos) {

}

CardSeven::~CardSeven()
{}

void CardSeven::ReadCardParameters(Grid * pGrid)
{}

void CardSeven::Apply(Grid * pGrid, Player * pPlayer)
{
	Player* nextPlayer = pGrid->GetNextPlayer();
	pGrid->PrintErrorMessage("Player" + to_string(pPlayer->getPlayerNum()) + " has swapped positions with Player" + to_string(nextPlayer->getPlayerNum()));
	CellPosition currentPlayerCellPosition = pPlayer->GetCell()->GetCellPosition();
	CellPosition nextPlayerCellPosition = nextPlayer->GetCell()->GetCellPosition();
	pGrid->UpdatePlayerCell(pPlayer, nextPlayerCellPosition);
	pGrid->UpdatePlayerCell(nextPlayer, currentPlayerCellPosition);
}

void CardSeven::Save(ofstream& OutFile)
{
	OutFile << "7" << " " << position.GetCellNum() << endl;
}

void CardSeven::Load(ifstream& InFile)
{}

void CardSeven::Draw(Output * pOut) const
{
	pOut->DrawCell(position, 7);
}

