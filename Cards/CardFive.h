#pragma once
#include "Card.h"
class CardFive :
    public Card
{
    int stepstoMove;
public:
    CardFive(const CellPosition& pos);
    virtual ~CardFive();
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    virtual void Draw(Output* pOut) const override;
};

