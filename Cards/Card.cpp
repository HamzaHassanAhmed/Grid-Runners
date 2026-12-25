#include "Card.h"

Card::Card(const CellPosition & pos) : GameObject(pos)
{
}

Card::~Card()
{
}
void Card::ReadCardParameters(Grid* pGrid) {
	//TODO NOT sure
}

void Card::setCardPosition(CellPosition pos)
{
	position = pos;
}
