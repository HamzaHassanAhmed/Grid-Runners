#pragma once


#include "GameObject.h"

// Concrete GameObject representing dynamic multi-node Elevators
class Elevator : public GameObject
{
    Cell** targetElevatorsCells; // Connected target elevator cells (1 to 4)
    int actualNumofConnectedElevators;
    int groupNo;
    int loadNum;
    int loadCells[4];

public:
    Elevator(const CellPosition& elevatorPos);
    virtual ~Elevator();

    void AddTargetElevatorCell(Cell* c);

    /*const*/ Cell** getTargetElevatorsCells() const;
    int getActualNumofConnectedElevators() const;
    //Removes the deleted elevato
    void RemoveElev();
    void RemovefromList(int index);
    bool is1();

    virtual void Draw(Output* pOut) const override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
 

    virtual void Save(ofstream & OutFile) override;
    virtual void Load(ifstream & InFile) override;
    void linkloadedElevators(Grid* pGrid);
    void formElevatorsGroup();  //Update all other elevators in the targetElevatorsCells to have the other elevators cells 
};
