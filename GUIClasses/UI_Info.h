#ifndef UI_INFO_H
#define UI_INFO_H

#include "CMUgraphicsLib\CMUgraphics.h"

// User Interface information file for GridRunners Mainframe.
// Contains layout parameters, grid dimensions, colors, and mode items.

#define NumHorizontalCells 11
#define NumVerticalCells 9
#define MaxPlayerCount 4

enum GUI_MODE		// Graphical user interface mode
{
	MODE_DESIGN,	// Design mode (startup mode)
	MODE_PLAY       // Play mode
};

//TODO -- DONE
enum DESIGN_MODE_ITEMS // Items of Design Mode
{
	ITM_EXIT,              // Exit Application
	ITM_SWITCH_TO_PLAY_MODE,
	ITM_ADD_ELEVATOR,
	ITM_ADD_CARD,
	ITM_COPY_CARD,
	ITM_CUT_CARD,
	ITM_PASTE_CARD,
	ITM_EDIT_CARD,
	ITM_DELETE_OBJECT,
	ITM_SAVE_GRID,
	ITM_OPEN_GRID,
	ITM_Cancel,
	DESIGN_ITM_COUNT	// Number of items in Design Mode
};

//TODO -- DONE
enum PLAY_MODE_ITEMS // Items of Play Mode
{
	ITM_SWITCH_TO_DESIGN_MODE,
	ITM_ROLL_DICE,
	ITM_INPUT_DICE_VAL,
	ITM_NEW_GAME,
	ITM_EXIT_PLAY,

	PLAY_ITM_COUNT		// Number of items in Play Mode
};

__declspec(selectany) // Prevent redefinition error

struct UI_Info	// User Interface Info
{
	GUI_MODE InterfaceMode;

	int	width, height,			// Window width and height
		wx , wy,				// Window starting coordinates
		StatusBarHeight,		// Status Bar Height
		ToolBarHeight,			// Tool Bar Height
		MenuItemWidth;			// Width of each item in toolbar menu
	
	int CellHeight;				// Height of 1 CELL
	int CellWidth;				// Width of 1 CELL
	
	color MsgColor;				// Messages color (statusbar)
	color PlayerInfoColor;		// Players' Info color (toolbar right)

	color CellColor_HasCard;	// Cell color if it has a program card
	color CellColor_NoCard;		// Cell color if empty

	color ToolBarColor;			// Toolbar background color
	color StatusBarColor;		// Statusbar background color

	color GridLineColor;		// Color of mainframe grid lines

	int CellNumFont;			// Font size of cell numbers
	color CellNumColor;			// Cell number color

	int CardNumFont;			// Font size of program card numbers
	color CardNumColor;			// Program card number color

	int ElevatorXOffset;		// Horizontal space offset for elevator
	int ElevatorYOffset;		// Vertical space offset for elevator
	

	color PlayerColors[MaxPlayerCount];	//  colors for GridRunners 1 to 4

} UI ;

#endif
