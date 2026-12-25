#include "NewGame.h"
#include "Grid.h"
#include "Player.h";
NewGame::NewGame(ApplicationManager* pApp) :Action(pApp) {

}
void NewGame::ReadActionParameters() {

 }

void NewGame::Execute() {
	Grid* pGrid = pManager->GetGrid();
	for (int i = 0;i < 4;i++) {
		
	Player* p=pGrid->GetCurrentPlayer();
		p->Reset(pGrid);
		pGrid->AdvanceCurrentPlayer();
	}
	while((pGrid->GetCurrentPlayer())->getPlayerNum() != 0)pGrid->AdvanceCurrentPlayer();
	pGrid->SetEndGame(false);
	pGrid->ResetWinners();
 }
 NewGame::~NewGame() {
 }