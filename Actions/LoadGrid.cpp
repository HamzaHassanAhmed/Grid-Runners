#include "LoadGrid.h"
#include "SaveGrid.h"
#include "Grid.h"
#include <windows.h>
#include <commdlg.h>
#include <fstream>
using namespace std;
LoadGrid::LoadGrid(ApplicationManager* pApp) :Action(pApp) {

}







string openLoadDialog() {
    char fileName[MAX_PATH] = ""; // Start empty so the user picks an existing file

    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFilter = "Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_EXPLORER | OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR; // Ensures file exists
    ofn.lpstrDefExt = "txt";

    if (GetOpenFileNameA(&ofn)) {
        return string(fileName);
    }
    return "";
}
void LoadGrid::Execute() {
    Grid* pGrid = pManager->GetGrid();
    string filePath = openLoadDialog();
    ifstream inFile(filePath.c_str());
    if (inFile.is_open()) {
        pGrid->ClearGrid();
        pGrid->LoadGrid(inFile);
        inFile.close();
        pGrid->PrintErrorMessage("Grid loaded.");
    }
    else {
        pGrid->PrintErrorMessage("Error: Could not open the file.");

    }

}



LoadGrid::~LoadGrid() {
}
void LoadGrid::ReadActionParameters() {

}