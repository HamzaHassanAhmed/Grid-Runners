#include "SaveGrid.h"
#include "Grid.h"
#include <windows.h>
#include <commdlg.h>
#include <fstream>
using namespace std;
SaveGrid::SaveGrid(ApplicationManager* pApp):Action(pApp) {

}
string openSaveDialog() {
    char fileName[MAX_PATH] = "SaveGrid.txt"; // Default suggested name

    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = "Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_EXPLORER | OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT| OFN_NOCHANGEDIR;
    ofn.lpstrDefExt = "txt";

    if (GetSaveFileNameA(&ofn)) {
        return string(fileName); // Returns chosen full path + name
    }
    return ""; // User clicked Cancel
}
void SaveGrid::Execute() {
	Grid* pGrid = pManager->GetGrid();
    string chosenPath = openSaveDialog();

    if (!chosenPath.empty()) {
        ofstream outFile(chosenPath);
        pGrid->SaveAll(outFile, ELEVATOR);
        pGrid->SaveAll(outFile, CARD);
        outFile.close();
        pGrid->PrintErrorMessage("File saved at: "+ chosenPath);
    }
    else {
        pGrid->PrintErrorMessage("Save cancelled.");

    }

}
SaveGrid::~SaveGrid(){
}
void SaveGrid::ReadActionParameters() {

}