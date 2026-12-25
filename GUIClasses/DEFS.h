#ifndef DEFS_H
#define DEFS_H

#include "CMUgraphicsLib\CMUgraphics.h"

// Global constants and action definitions for GridRunners Phase 1
//TODO -- DONE
enum ActionType // Supported user actions
{
	// [1] Actions of Design Mode
	ADD_ELEVATOR,	// Add Elevator Action (replaces Ladder)
	ADD_CARD,		// Add Program Card Action (Cards 1 - 13)
	EXIT,			// Exit Application
	TO_PLAY_MODE,	// Switch to Mainframe Play Mode
	COPY_CARD,      // Copies a card that already exists in the grid to clipboard
	CUT_CARD,       // Cuts a card that already exists in the grid to clipboard
	PASTE_CARD,		// Pastes a card in the clipboard to the destination cell
	EDIT_CARD,		// Edits the card values in the cell that the user chooses
	DELETE_OBJECT,	// Delete the game object in the cell that the user chooses
	SAVE_GRID,		// Saves the grid
	OPEN_GRID,		// Opens a saved grid from a file and re-draws it
	Cancel,

	// [2] Actions of Play Mode
	ROLL_DICE,		// Roll Execution Dice
	TO_DESIGN_MODE,	// Switch back to Design Mode
	INPUT_DICE_VAL, // User inputs a value from 1-6
	NEW_GAME,		// Restarts the whole game

	// [3] Navigation / Click Areas
	TOOLBAR,        // Toolbar buttons space
	EMPTY,			// Toolbar empty space
	GRID_AREA,		// Mainframe Grid Click Area
	STATUS 			// Status Bar Click Area
};
enum ObjectType
{
	ELEVATOR,
	CARD,
};

#endif
