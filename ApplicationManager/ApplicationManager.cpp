#include "ApplicationManager.h"
#include "Grid.h"

// Actions Includes
#include "AddElevatorAction.h"
#include "AddCardAction.h"
#include "SwitchToPlayModeAction.h"
#include "SwitchToDesignModeAction.h"
#include "RollDiceAction.h"
#include "SaveGrid.h"
#include "NewGame.h"
#include "DeleteObjectAction.h"
#include"LoadGrid.h"
#include "InputDice.h"
#include"CopyCard.h"
#include "PasteCard.h"
#include"CutCard.h"
ApplicationManager::ApplicationManager()
{
    pOut = new Output();
    pIn = pOut->CreateInput();
    pGrid = new Grid(pIn, pOut);
}

ApplicationManager::~ApplicationManager()
{
    delete pGrid;
}

Input* ApplicationManager::GetInput() const
{
    return pIn;
}
Output* ApplicationManager::GetOutput() const
{
    return pOut;
}

Grid* ApplicationManager::GetGrid() const
{
    return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
    pGrid->UpdateInterface();
}

ActionType ApplicationManager::GetUserAction() const
{
    return pIn->GetUserAction();
}

void ApplicationManager::ExecuteAction(ActionType ActType)
{
    Action* pAct = NULL;

    //TODO: Add a case for EACH Action type in the Design mode or Play mode, Do not add the "Cancel" action
    switch (ActType)
    {
    case ADD_ELEVATOR:
        pAct = new AddElevatorAction(this);
        break;

    case ADD_CARD:
        pAct = new AddCardAction(this);
        break;
    case COPY_CARD:
        pAct = new CopyCard(this);
        break;
    case CUT_CARD:
        pAct = new CutCard(this);
        break;
    case PASTE_CARD:
        pAct = new PasteCard(this);
        break;
    case SAVE_GRID:
        pAct = new SaveGrid(this);
        break;
    case OPEN_GRID:
        pAct = new LoadGrid(this);
        break;
    case TO_PLAY_MODE:
        pAct = new SwitchToPlayModeAction(this);
        break;

    case TO_DESIGN_MODE:
        pAct = new SwitchToDesignModeAction(this);
        break;
    case NEW_GAME:
        pAct = new NewGame(this);
        break;
    case EXIT:
        break;


    case STATUS:
        return;
    case ROLL_DICE:
        pAct = new RollDiceAction(this);
        break;
    case INPUT_DICE_VAL:
        pAct = new InputDice(this);
        break;
    case DELETE_OBJECT:
        pAct = new DeleteObjectAction(this);
        break;
    }

    if (pAct != NULL)
    {
        pAct->Execute();
        delete pAct;
        pAct = NULL;
    }
}
