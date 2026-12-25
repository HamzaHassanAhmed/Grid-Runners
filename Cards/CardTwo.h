#pragma once
#include "Card.h"

// CardTwo Summary: Add bonus Coins to the gridrunner's wallet
class CardTwo :
    public Card
{
    int walletAmount; // Amount of coins to increase
    public:
        CardTwo(const CellPosition& pos);
        virtual ~CardTwo();

        virtual void ReadCardParameters(Grid* pGrid) override;
        virtual void Apply(Grid* pGrid, Player* pPlayer) override;
        virtual void Draw(Output* pOut) const override;
        virtual void Save(ofstream& OutFile) override;
        virtual void Load(ifstream& InFile) override;

};

