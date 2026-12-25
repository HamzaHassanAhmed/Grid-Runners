#include "CardTwo.h"

CardTwo::CardTwo(const CellPosition& pos) : Card(pos), walletAmount(0)
{}

CardTwo::~CardTwo()
{}

void CardTwo::ReadCardParameters(Grid * pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardOne: Enter amount of coins to add to landing player's wallet...");
    walletAmount = pIn->GetInteger(pOut);

    while (walletAmount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        walletAmount = pIn->GetInteger(pOut);
    }
    pOut->ClearStatusBar();
}
void CardTwo::Draw(Output* pOut) const {
    pOut->DrawCell(position, 2);
}
void CardTwo::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 2. Click to continue ...");
    int currentWallet = pPlayer->GetWallet();
    pPlayer->SetWallet(currentWallet + walletAmount);
    pGrid->PrintErrorMessage("Card 2 executed: Added Bonus " + to_string(walletAmount) + " coins from your wallet.");
}

void CardTwo::Save(ofstream& OutFile)
{
    OutFile << "2" << " " << position.GetCellNum() << " " << walletAmount << endl;

}
void CardTwo::Load(ifstream& InFile)
{
    InFile >> walletAmount;
}



