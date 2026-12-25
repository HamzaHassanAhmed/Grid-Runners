#include "SwitchToDesignModeAction.h"
#include "Grid.h"
#include "NewGame.h"
SwitchToDesignModeAction::SwitchToDesignModeAction(ApplicationManager* pApp) : Action(pApp)
{
}
void SwitchToDesignModeAction::ReadActionParameters() {}
void SwitchToDesignModeAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	pOut->CreateDesignModeToolBar();
	NewGame pAct = NewGame(pManager);
	pAct.Execute();
}
SwitchToDesignModeAction::~SwitchToDesignModeAction() {}