#include "SwitchToPlayModeAction.h"
#include "Grid.h"
#include "NewGame.h"
SwitchToPlayModeAction::SwitchToPlayModeAction(ApplicationManager* pApp) : Action(pApp)
{
}
void SwitchToPlayModeAction::ReadActionParameters() {}
void SwitchToPlayModeAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	pOut->CreatePlayModeToolBar();
	pGrid->SetClipboard(NULL);
	
}
SwitchToPlayModeAction::~SwitchToPlayModeAction() {}