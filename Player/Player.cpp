#include "Player.h"

#include "GameObject.h"

Player::Player(Cell * pCell, int playerNum) : stepCount(0), wallet(100), playerNum(playerNum), turnstoskip(0)
{
	this->pCell = pCell;
	this->turnCount = 0;

	// Make all the needed initialization or validations
}

// ====== Setters and Getters ======

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetWallet(int wallet)
{
	if (wallet >= 0)
		this->wallet = wallet;
}

int Player::GetWallet() const
{
	return wallet;
}
int Player::GetStepCount() const
{
	return stepCount;
}
int Player::GetTurnCount() const
{
	return turnCount;
}

int Player::GetTurnsToSkip() const
{
	return turnstoskip;
}

void Player::SetTurnsToSkip(int n)
{
	turnstoskip = n;
}


int Player::getPlayerNum() const
{
	return playerNum;
}

// ====== Drawing Functions ======

void Player::Draw(Output* pOut) const
{
	color playerColor = UI.PlayerColors[playerNum];
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);
}

void Player::ClearDrawing(Output* pOut) const
{
	color cellColor = pCell->HasCard() ? UI.CellColor_HasCard : UI.CellColor_NoCard;
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);
}

// ====== Game Functions ======

void Player::Move(Grid * pGrid, int diceNumber)
{
	if (pCell->GetCellPosition().GetCellNum() == 99)
		return;

	Output* pOut = pGrid->GetOutput();
	if (diceNumber == 0) {
		turnCount++;
		if (turnCount == 4) {
			pGrid->PrintErrorMessage("Turn Skipped. 0 Coins Added");
			turnCount = 0;
		}
		return;
	}


		turnCount++;
		if (turnCount == 4)
		{
			wallet += 10 * diceNumber;
			turnCount = 0;
			pGrid->PrintErrorMessage("Coins Added");
			return;
		}
		if (wallet == 0)
		{
			pGrid->PrintErrorMessage("No enough coins");
			return;
		}
		justRolledDiceNum = diceNumber;
		CellPosition pos = pCell->GetCellPosition();
		pos.AddCellNum(diceNumber);
		stepCount += diceNumber;
		pGrid->UpdatePlayerCell(this, pos);
		GameObject* pGObj = pCell->GetGameObject();
		if (pGObj != NULL)
			pGObj->Apply(pGrid, this);
		if (pCell->GetCellPosition().GetCellNum() == 99) {
			pGrid->AddFinishedPlayer(this);
		}
}

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(wallet) + ", ";
	playersInfo += to_string(turnCount) + ", ";
	playersInfo += to_string(stepCount) + ")";
}

void Player::Reset(Grid* pGrid) {
	CellPosition pos(8, 0);
	pGrid->UpdatePlayerCell(this, pos);
	stepCount=0;		   
	wallet=100;		       
	justRolledDiceNum=0; 
	turnCount=0;         
	turnstoskip=0;
}
int Player::Compare(Player* other) const
{
	if (wallet > other->wallet)
		return 1;
	if (wallet < other->wallet)
		return -1;
	if (wallet == other->wallet) {
		if (stepCount < other->stepCount)
			return 1;
		if (stepCount > other->stepCount)
			return -1;
	}

	return 0;
}