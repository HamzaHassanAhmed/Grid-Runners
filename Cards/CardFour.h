#pragma once
#include "Card.h"
class CardFour :
    public Card
{
public:
    CardFour(const CellPosition& pos);
    ~CardFour();
    void ReadCardParameters(Grid * pGrid);
    void Draw(Output* pOut) const;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};

