#include "AddElevatorAction.h"

#include "Input.h"
#include "Output.h"
#include "Elevator.h"
#include "Grid.h"

AddElevatorAction::AddElevatorAction(ApplicationManager* pApp) : Action(pApp)
{
    // Initializes the pManager pointer of Action via base class constructor
    actualNumberOftargetPositions = 0;
}

AddElevatorAction::~AddElevatorAction()
{}


void AddElevatorAction::CancelAction()
{
    cancelflag = true;
}


//TODO Complete the function, it gets a valid cell for the source or the target elevator --DONE
void AddElevatorAction::getValidCell(CellPosition& pos, bool isTargetCellElevator)
{
    // Get pointers to Input / Output interfaces from Grid
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

    bool valid = false;
    while (!valid)
    {
        int x = -1; int y = -1;
        pIn->GetPointClicked(x, y);
        if (pIn->IsCancel(x, y))
        {
            CancelAction();
            pGrid->PrintErrorMessage("Cancel Pressed");
            return;
        }
        CellPosition p(x,y,true);
    
        //General Validation
        if (!p.IsValidCell())
        {
            pOut->PrintMessage("Error: Elevator cannot be placed out of the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
            continue;
        }

        //Validation of target the same start cell
        if (isTargetCellElevator)
        {
            // Target Validation: Cannot target itself
            if (p.GetCellNum() == startPos.GetCellNum()) {
                pOut->PrintMessage("Error: Elevator cannot be a target of itself! Click on another cell Or Cancel the action by pressing the Cancel Icon ... ");
                continue;
            }
            bool flag = true;
            for (int i = 0; i < actualNumberOftargetPositions; i++) {
                if (p.GetCellNum() == targetPositions[i].GetCellNum()) {
                    pOut->PrintMessage("Error: A Target Elevator already exists on this cell! Click on another cell Or Cancel the action by pressing the Cancel Icon ... ");
                    flag = false;
                    break;
                }
            }
            if (!flag) continue;

        }
        // Validation Source Elevator cannot be on Cell(1) or Cell(99)
        if (p.GetCellNum() == 1 || p.GetCellNum() == 99) {
            pOut->PrintMessage("Error: Elevator cannot be placed on Start Cell (1) or End Cell (99)! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
            continue;
        }
        // Validation Source Elevator cannot be in Row 0 (Cells 1-11) or Row 8 (Cells 89-99)
        // Vertical cell index vCell is 0-indexed (Row 0 is top / Row 8 is bottom)
        if (p.GetCellNum() < 12 || (p.GetCellNum() > 88 && p.GetCellNum() <= 99)) {
            pOut->PrintMessage("Error: Elevator cannot be placed on Row 1 (Cells 1-11) or Row 9 (Cells 89-99)! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
            continue;
        }

        // Validation if there is a card at that position
        if (pGrid->HasCard(p)) {
            pOut->PrintMessage("Error: Cell has a Card! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
            continue;
        }
        // Validation if there is an elevator at that position
        if (pGrid->HasElevator(p)) {
            pOut->PrintMessage("Error: Cell has an Elevator! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
            continue;
        }
        pos = p;
        valid = true;
    }
}
//TODO complete the function -- DONE
void AddElevatorAction::ReadActionParameters()
{
    // Get pointers to Input / Output interfaces from Grid
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

    // 1. Read a correct source cell position
    pOut->PrintMessage("New Elevator: Click on its Source Cell...");
    CellPosition pos;
    getValidCell(pos, false);
    startPos = pos;

    //If action was cancelled, it stops prompting the user from entering the rest of the prompts
    if (!cancelflag) {
        // 2. Read a correct number of connected exit target elevators (1 to 4)
        pOut->PrintMessage("Enter number of connected target exit elevators (1 to 4):");
        int numTargets = 0;
        bool valid = false;
        while (!valid)
        {
            numTargets = pIn->GetInteger(pOut);
            if (numTargets < 1 || numTargets > 4) {
                pGrid->PrintErrorMessage("Error: Please enter the number of targets between 1 and 4");
                continue;
            }
            actualNumberOftargetPositions = numTargets;
            valid = true;
        }

        // 3. Read a correct target cell position for each elevator
        for (int i = 0; i < numTargets; ++i)
        {
            pOut->PrintMessage("Click on Target Exit Elevator #" + to_string(i + 1) + "...");
            CellPosition targetPos;
            getValidCell(targetPos, true);
            if (cancelflag) break;   //If action was cancelled, it stops reading for any action parameters
            targetPositions[i] = targetPos;
        }
    }
    // Clear status bar after reading inputs
    pOut->ClearStatusBar();



}

// Execute the action
void AddElevatorAction::Execute()
{
    // 1. Read parameters first
    ReadActionParameters();
    if (!cancelflag) {

        // 2. Create Source Elevator object and Target Elevator objects with parameters read
        Elevator* pSourceElevator = new Elevator(startPos);
        Elevator** pTargetElevators = new Elevator * [4];
        for (int i = 0; i < actualNumberOftargetPositions; i++)
        {
            pTargetElevators[i] = new Elevator(targetPositions[i]);
        }

        //3. Add them to cells in grid and assign them to the Source Elevator
        Grid* pGrid = pManager->GetGrid();
        pGrid->AddObjectToCell(pSourceElevator);
        for (int i = 0; i < actualNumberOftargetPositions; i++)
        {
            Cell* TargetCell = pGrid->AddObjectToCell(pTargetElevators[i]);
            pSourceElevator->AddTargetElevatorCell(TargetCell);
        }
        //4.Form the elevator group
        pSourceElevator->formElevatorsGroup();

    }
}
