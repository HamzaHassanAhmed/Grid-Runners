#include "Output.h"
#include "Input.h"

Output::Output()
{
	UI.InterfaceMode = MODE_DESIGN;

	UI.StatusBarHeight = 60;
	UI.ToolBarHeight = 55;
	UI.MenuItemWidth = 55;

	UI.width = 1310; 
	UI.height = 610; 
	UI.wx = 20;
	UI.wy = 20;

	UI.CellWidth = (UI.width - 10) / NumHorizontalCells;
	UI.CellHeight = (UI.height - UI.ToolBarHeight - UI.StatusBarHeight) / NumVerticalCells;

	// Dark Cyberpunk Theme Palette
	UI.MsgColor = GOLD;
	UI.PlayerInfoColor = LIGHTBLUE;

	UI.ToolBarColor = BLACK;
	UI.StatusBarColor = DARKGRAY; 

	UI.GridLineColor = DARKCYAN;

	UI.CellColor_NoCard = BLACK;
	UI.CellNumFont = 12;
	UI.CellNumColor = LIGHTCYAN;

	UI.CellColor_HasCard = DARKBLUE;
	UI.CardNumFont = 24;
	UI.CardNumColor = YELLOW;

	

	UI.ElevatorXOffset = UI.CellWidth - 10;
	UI.ElevatorYOffset = UI.CellHeight-5;

	// 4 Netrunner Avatar Colors
	UI.PlayerColors[0] = GREEN;
	UI.PlayerColors[1] = RED;
	UI.PlayerColors[2] = YELLOW;
	UI.PlayerColors[3] = MAGENTA;

	pWind = CreateWind(UI.width, UI.height, UI.wx, UI.wy); 
	pWind->ChangeTitle("GridRunner Mainframe");

	CreateDesignModeToolBar();
	ClearGridArea();
	ClearStatusBar();
}

window* Output::CreateWind(int w, int h, int x, int y) const
{ 
	return new window(w, h, x, y);
}

Input* Output::CreateInput() const
{
	return new Input(pWind);
}

//TODO -- DONE
int Output::GetCellStartX(const CellPosition & cellPos) const
{
	return  cellPos.HCell() * UI.CellWidth;
}

//TODO -- DONE
int Output::GetCellStartY(const CellPosition & cellPos) const
{
	return UI.CellHeight * cellPos.VCell() + UI.ToolBarHeight;
}

//TODO -- DONE
void Output::DrawCardNumber(const CellPosition & cellPos, int cardNum) const
{
	pWind->SetPen(UI.CardNumColor);
	pWind->SetFont(UI.CardNumFont, BOLD, BY_NAME, "Consolas");
	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cardNum);
	int x = GetCellStartX(cellPos) + ((UI.CellWidth - w) / 2);
	int y = GetCellStartY(cellPos) + ((UI.CellHeight - h) / 2);
	pWind->DrawInteger(x, y, cardNum);
}

void Output::ClearToolBar() const
{
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(0, 0, UI.width, UI.ToolBarHeight);
}

void Output::ClearStatusBar() const
{
	pWind->SetPen(UI.StatusBarColor, 1);
	pWind->SetBrush(UI.StatusBarColor);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight, UI.width, UI.height);
}

void Output::ClearGridArea() const
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++) 
		{
			CellPosition cellPos(i, j);
			DrawCell(cellPos);
		}
	}
}

//TODO -- DONE
void Output::CreateDesignModeToolBar() const
{
	UI.InterfaceMode = MODE_DESIGN;
	ClearToolBar();

	string MenuItemImages[DESIGN_ITM_COUNT];

	MenuItemImages[ITM_EXIT] = "images\\Menu_Exit.jpg";
	MenuItemImages[ITM_SWITCH_TO_PLAY_MODE] = "images\\Menu_SwitchToGame.jpg";
	MenuItemImages[ITM_ADD_ELEVATOR] = "images\\ADD_ELEVATOR.jpg";
	MenuItemImages[ITM_ADD_CARD] = "images\\ADD_CARD.jpg";
	MenuItemImages[ITM_COPY_CARD] = "images\\COPY_CARD.jpg";
	MenuItemImages[ITM_CUT_CARD] = "images\\CUT_CARD.jpg";
	MenuItemImages[ITM_PASTE_CARD] = "images\\PASTE_CARD.jpg";
	MenuItemImages[ITM_EDIT_CARD] = "images\\EDIT_CARD.jpg";
	MenuItemImages[ITM_DELETE_OBJECT] = "images\\DELETE_OBJECT.jpg";
	MenuItemImages[ITM_SAVE_GRID] = "images\\SAVE_GRID.jpg";
	MenuItemImages[ITM_OPEN_GRID] = "images\\OPEN_GRID.jpg";
	MenuItemImages[ITM_Cancel] = "images\\Cancel.jpg";

	for (int i = 0; i < DESIGN_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

//TODO -- DONE
void Output::CreatePlayModeToolBar() const
{
	UI.InterfaceMode = MODE_PLAY;
	ClearToolBar();

	string MenuItemImages[PLAY_ITM_COUNT];

	MenuItemImages[ITM_SWITCH_TO_DESIGN_MODE] = "images\\Menu_SwitchToGrid.jpg";
	MenuItemImages[ITM_ROLL_DICE] = "images\\Menu_Dice.jpg";
	MenuItemImages[ITM_INPUT_DICE_VAL] = "images\\INPUT_DICE_VAL.jpg";
	MenuItemImages[ITM_NEW_GAME] = "images\\NEW_GAME.jpg";
	MenuItemImages[ITM_EXIT_PLAY] = "images\\Menu_Exit.jpg";


	for (int i = 0; i < PLAY_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

void Output::PrintMessage(string msg) const	
{
	ClearStatusBar();
	pWind->SetPen(UI.MsgColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");   
	pWind->DrawString(10, UI.height - (int)(UI.StatusBarHeight / 1.4), msg);
}

//TODO -- DONE
void Output::PrintPlayersInfo(string info, int PlayerNum)
{
	if (PlayerNum < 0 || PlayerNum >= MaxPlayerCount)return;


	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(PLAY_ITM_COUNT * UI.MenuItemWidth, 0, UI.width, UI.ToolBarHeight);
	info += "  ";
	int start = info.find("P" + to_string(PlayerNum));
	int end = info.find("P" + to_string(PlayerNum + 1));
	if (end != info.length() - 1&& end != string::npos)end-=4;
	if (end == string::npos)end = info.length() - 3;
	int w, h, x, fw;
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");
	pWind->GetStringSize(w, h, info.substr(start, end - start));
	pWind->GetStringSize(x, h, info.substr(0, start));
	pWind->GetStringSize(fw, h, info);

	pWind->SetPen(BLUE, 2);
	pWind->DrawRectangle(UI.width - fw - 23 + x, 10, UI.width - fw + x + w, UI.ToolBarHeight - 10, FRAME);
	pWind->SetPen(UI.PlayerInfoColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");
	pWind->DrawString(UI.width - fw - 15, (UI.ToolBarHeight - h) / 2, info);
}

void Output::DrawCell(const CellPosition & cellPos, int cardNum) const
{
	int cellNum = cellPos.GetCellNum();
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	pWind->SetPen(UI.GridLineColor, 1);
	if (cardNum == -1)
		pWind->SetBrush(UI.CellColor_NoCard);
	else
		pWind->SetBrush(UI.CellColor_HasCard);

	pWind->DrawRectangle(cellStartX, cellStartY, cellStartX + UI.CellWidth, cellStartY + UI.CellHeight);

	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CellNumFont, BOLD, BY_NAME, "Consolas");

	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cellNum);

	int x = cellStartX + (UI.CellWidth - w - 3);
	int y = cellStartY + (UI.CellHeight - h - 3);

	pWind->DrawInteger(x, y, cellNum);

	//TODO uncomment the code -- DONE
	if (cardNum != -1)
		DrawCardNumber(cellPos, cardNum);
	
}
//TODO DrawPlayer as small circle -- DONE
void Output::DrawPlayer(const CellPosition & cellPos, int playerNum, color playerColor) const
{
	if (playerNum < 0 || playerNum >= MaxPlayerCount)return;
	int x, y;
	if (playerNum == 0) {
		x = GetCellStartX(cellPos) + 15;
		y = GetCellStartY(cellPos) + 15;
	}
	else if (playerNum == 1) {
		x = GetCellStartX(cellPos) + 35;
		y = GetCellStartY(cellPos) + 15;
	}
	else if (playerNum == 2) {
		x = GetCellStartX(cellPos) + 15;
		y = GetCellStartY(cellPos) + 35;
	}
	else if (playerNum == 3) {
		x = GetCellStartX(cellPos) + 35;
		y = GetCellStartY(cellPos) + 35;
	}
	pWind->SetPen(playerColor);
	pWind->SetBrush(playerColor);
	pWind->DrawCircle(x, y, 8, FILLED);
}

//TODO DrawElevator using an image -- DONE
void Output::DrawElevator(const CellPosition & elevCell) const
{
	int x = GetCellStartX(elevCell);
	int y = GetCellStartY(elevCell);
	pWind->DrawImage("images\\Menu_Elevator.jpg", x, y, UI.CellWidth, UI.CellHeight);
}

Output::~Output()
{
	delete pWind;
}
