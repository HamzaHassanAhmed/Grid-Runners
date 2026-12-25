#pragma once
#include "Card.h"
class CardSeven :
    public Card
{
public:
    CardSeven(const CellPosition& pos);
    virtual ~CardSeven();
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    virtual void Draw(Output* pOut) const override;
};

