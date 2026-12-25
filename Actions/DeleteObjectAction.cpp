#include "DeleteObjectAction.h"
#include "Input.h"
#include "Output.h"
#include "Elevator.h"
#include "Grid.h"
#include<iostream>
using namespace std;
DeleteObjectAction::DeleteObjectAction(ApplicationManager* pApp) :Action(pApp) {}
DeleteObjectAction::~DeleteObjectAction() {}
void DeleteObjectAction::CancelAction()
{
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    pOut->ClearStatusBar();
    cancelflag = true;
}
void DeleteObjectAction::ReadActionParameters() {
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();
    pOut->PrintMessage("Delete Object: Click on the object you want to delete...");
    int x = -1;
    int y = -1;
    while (true) {
        pIn->GetPointClicked(x, y);
        if (pIn->IsCancel(x, y)) {
            CancelAction();
            return;
        }
        else {
            CellPosition pos(x, y,false);
            if (!pos.IsValidCell()) {
                pOut->PrintMessage("Invalid cell! Select a valid cell");
                continue;
            }
            else {
                Elevator* iselev = pGrid->HasElevator(pos);
                Card* iscard = pGrid->HasCard(pos);
                if (iscard == NULL && iselev == NULL) {
                    pOut->PrintMessage("Plese select an object");
                    continue;
                }
                else {
                    dCell = pos;
                    break;
                }
            }
        }
    }
    pOut->ClearStatusBar();
}
void DeleteObjectAction::Execute() {
    ReadActionParameters();
    if (!cancelflag) {
        Grid* pGrid = pManager->GetGrid();
        Output* pOut = pGrid->GetOutput();
        Elevator* iselev = pGrid->HasElevator(dCell);
        Card* iscard = pGrid->HasCard(dCell);
        if (iselev != NULL) {
            if (iselev->is1()) {
                Cell** televs = iselev->getTargetElevatorsCells();
                pGrid->RemoveObjectFromCell(televs[0]->GetCellPosition());
                pOut->DrawCell(televs[0]->GetCellPosition());
                pGrid->UpdateInterface();
            }
            else iselev->RemoveElev();
        }
        pGrid->RemoveObjectFromCell(dCell);
        pOut->DrawCell(dCell);
        pGrid->UpdateInterface();
    }
}
void DeleteObjectAction::deleteforCut(CellPosition& cell) {
    dCell = cell;
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Elevator* iselev = pGrid->HasElevator(dCell);
    Card* iscard = pGrid->HasCard(dCell);
    if (iselev != NULL) {
        if (iselev->is1()) {
            Cell** televs = iselev->getTargetElevatorsCells();
            pGrid->RemoveObjectFromCell(televs[0]->GetCellPosition());
            pOut->DrawCell(televs[0]->GetCellPosition());
            pGrid->UpdateInterface();
        }
        else iselev->RemoveElev();
    }
    pGrid->RemoveObjectFromCell(dCell);
    pOut->DrawCell(dCell);
    pGrid->UpdateInterface();
}