#include "Elevator.h"
#include "Player.h"
#include <cstdlib>

Elevator::Elevator(const CellPosition& elevatorPos)
    : GameObject(elevatorPos)
{
    targetElevatorsCells = new Cell* [4];
    actualNumofConnectedElevators = 0;
    gameObjectCell = NULL;
     loadNum=0;
} 

Elevator::~Elevator()
{
    delete[] targetElevatorsCells;
}

void Elevator::Draw(Output* pOut) const
{
    pOut->DrawElevator(gameObjectCell->GetCellPosition());
}

//TODO for Each elevator in the target elevators add the other Connected Elevators to the target elevator cells--Done
void Elevator::formElevatorsGroup()
{
    for (int i = 0;i < actualNumofConnectedElevators;i++) {
        Elevator* elev = targetElevatorsCells[i]->HasElevator();
        elev->AddTargetElevatorCell(gameObjectCell);
        for (int j = 0;j < actualNumofConnectedElevators;j++) {
            if (j != i)
            elev->AddTargetElevatorCell(targetElevatorsCells[j]);
        }
    }
}

void Elevator::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached an Elevator. Click to continue ...");
    int random = rand() % actualNumofConnectedElevators;
    Cell* targetCell = targetElevatorsCells[random];
    int current = gameObjectCell->GetCellPosition().GetCellNum();
    int target = targetCell->GetCellPosition().GetCellNum();
    if (target < current && pPlayer->GetWallet() >= 20)
    {
        Input* pIn = pGrid->GetInput();
        Output* pOut = pGrid->GetOutput();

        pOut->PrintMessage("Elevator goes down to " + to_string(target) + ". Pay 20 coins to stay? y/n");
        string answer = pIn->GetSrting(pOut);
        while (answer != "y" && answer != "n")
        {
            pOut->PrintMessage("Invalid answer! Type y or n");
            answer = pIn->GetSrting(pOut);
        }
        if (answer == "y")
        {
            pPlayer->SetWallet(pPlayer->GetWallet() - 20);
            pGrid->UpdateInterface();
            return;
        }
    }
    pGrid->UpdatePlayerCell(pPlayer, targetCell->GetCellPosition());
}
int Elevator::getActualNumofConnectedElevators() const
{
    return actualNumofConnectedElevators;
}

/*const*/ Cell** Elevator::getTargetElevatorsCells() const
{
    return targetElevatorsCells;
}

//TODO: Complete all other class functions
void Elevator::Save(ofstream& OutFile) {
    //TODO
    string connectedElevators="";
    for (int i = 0;i < actualNumofConnectedElevators;i++) {
        connectedElevators += to_string((targetElevatorsCells[i]->GetCellPosition()).GetCellNum());
        if (i != actualNumofConnectedElevators-1)connectedElevators += " ";
    }
    OutFile << (gameObjectCell->GetCellPosition()).GetCellNum()<<" " << actualNumofConnectedElevators<<" " << connectedElevators << endl;


}
void Elevator::Load(ifstream& InFile) {
    //TODO
    InFile >> loadNum;
    for (int i = 0;i < loadNum;i++) {
        InFile >> loadCells[i];
    }

 }
void Elevator::linkloadedElevators(Grid* pGrid) {
    for (int i = 0;i < loadNum;i++) {
        Elevator* ele = pGrid->HasElevator(CellPosition(loadCells[i]));
        if (ele != NULL) {
            AddTargetElevatorCell(ele->GetCell());
            ele->AddTargetElevatorCell(gameObjectCell);
        }
    }
}

void Elevator::AddTargetElevatorCell(Cell* c) {
    targetElevatorsCells[actualNumofConnectedElevators] = c;
    actualNumofConnectedElevators++;
}
void Elevator::RemoveElev() {
    for (int i = 0;i < actualNumofConnectedElevators;i++) {
        Elevator* connectedElev = targetElevatorsCells[i]->HasElevator();
        Cell** c = connectedElev->getTargetElevatorsCells();
        for (int j = 0;j < connectedElev->actualNumofConnectedElevators;j++) {
            Elevator* e = c[j]->HasElevator();
            if (this == e)
            {
                connectedElev->RemovefromList(j);
                break;
            }
        }
    }
}
void Elevator::RemovefromList(int index) {
    targetElevatorsCells[index] = targetElevatorsCells[actualNumofConnectedElevators - 1];
    targetElevatorsCells[actualNumofConnectedElevators - 1] = NULL;
    actualNumofConnectedElevators--;
}
bool Elevator::is1() {
    if (actualNumofConnectedElevators == 1)
        return true;
    else return false;
}