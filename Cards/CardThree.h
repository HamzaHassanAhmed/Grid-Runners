#pragma once

#include "Card.h"

// CardOne Summary: Deducts coins from the passing GridRunner's wallet.
class CardThree : public Card
{

public:
    CardThree(const CellPosition& pos);
    virtual ~CardThree();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    void Draw(Output* pOut) const;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
