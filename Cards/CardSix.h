#pragma once
#include "Card.h"
class CardSix :
    public Card
{
    int stepstoMove;
public:
    CardSix(const CellPosition& pos);
    virtual ~CardSix();
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    virtual void Draw(Output* pOut) const override;
};
