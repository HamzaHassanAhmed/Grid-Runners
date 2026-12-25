#include "Grid.h"
#include "Cell.h"
#include "GameObject.h"
#include "Elevator.h"
#include "Card.h"
#include "Player.h"
#include"CardOne.h"
#include"CardTwo.h"
#include"CardThree.h"
#include"CardFour.h"
#include"CardFive.h"
#include"CardSix.h"
#include"CardSeven.h"
Grid::Grid(Input * pIn, Output * pOut) : pIn(pIn), pOut(pOut), currPlayerNumber(0), Clipboard(NULL), endGame(false), someoneHasFinished(false),
winnersCount(0)
{
    for (int i = 0; i < MaxPlayerCount; i++)
    {
        winners[i] = NULL;
    }
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            CellList[i][j] = new Cell(i, j);
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        PlayerList[i] = new Player(CellList[NumVerticalCells - 1][0], i);
        PlayerList[i]->Draw(pOut);
    }
}

Grid::~Grid()
{
    delete pIn;
    delete pOut;

    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            delete CellList[i][j];
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        delete PlayerList[i];
    }
}

Cell* Grid::AddObjectToCell(GameObject * pNewObject)
{
  
    CellPosition pos = pNewObject->GetPosition();
    CellList[pos.VCell()][pos.HCell()]->SetGameObject(pNewObject);
    pNewObject->SetCell(CellList[pos.VCell()][pos.HCell()]);
    return CellList[pos.VCell()][pos.HCell()];
}

void Grid::RemoveObjectFromCell(const CellPosition & pos)
{
    if (pos.IsValidCell())
    {
        CellList[pos.VCell()][pos.HCell()]->SetGameObject(NULL);
    }
}

void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
    player->ClearDrawing(pOut);
    Cell* newCell = CellList[newPosition.VCell()][newPosition.HCell()];
    player->SetCell(newCell);
    player->Draw(pOut);
}

Input* Grid::GetInput() const { return pIn; }
Output* Grid::GetOutput() const { return pOut; }

void Grid::SetClipboard(Card * card) { Clipboard = card; }
Card* Grid::GetClipboard() const { return Clipboard; }

void Grid::setisCut(bool iscut)
{
    isCut = iscut;
}
bool Grid::GetisCut()
{
    return isCut;
}

void Grid::SetEndGame(bool endGame) { this->endGame = endGame; }
bool Grid::GetEndGame() const { return endGame; }

void Grid::AdvanceCurrentPlayer()
{
    currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount;
}

Player* Grid::GetCurrentPlayer() const
{
    return PlayerList[currPlayerNumber];
}

Player* Grid::GetNextPlayer() const
{
    return PlayerList[(currPlayerNumber + 1) % MaxPlayerCount];
}

void Grid::SaveAll(ofstream & OutFile, ObjectType ObT)
{
    int elevatorNum = 0;
    int cardsNum = 0;
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            switch (ObT)
            {
            case ELEVATOR:
            {
                Elevator* pObj = dynamic_cast<Elevator*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    elevatorNum++;
                }
                break;
            }
            case CARD: {
                Card* pObj = dynamic_cast<Card*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    cardsNum++;
                }
                break;
            }
            default:
                break;
            }
        }
    }

    if(ObT== ELEVATOR)OutFile << elevatorNum<<endl;
    else if (ObT== CARD)OutFile << cardsNum<<endl;

    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            switch (ObT)
            {
            case ELEVATOR:
            {
                Elevator* pObj = dynamic_cast<Elevator*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            case CARD: {
                Card* pObj = dynamic_cast<Card*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            default:
                break;
            }
        }
    }
}
void Grid::LoadGrid(ifstream& infile) {
    int elevatorNum = 0;
    infile >> elevatorNum;
    while (elevatorNum--) {
        int cell;
        infile >> cell;
        Elevator* elv = new Elevator(CellPosition(cell));
        elv->Load(infile);
        AddObjectToCell(elv);
        elv->linkloadedElevators(this);
    }
    int CardsNum = 0;
    infile >> CardsNum;
    while (CardsNum--) {
        int cardNumber, cell;
        infile >> cardNumber >> cell;
        Card* pCard = NULL; // will point to the card object type
        CellPosition cardPosition = CellPosition(cell);
        switch (cardNumber)
        {
        case 1:
            pCard = new CardOne(cardPosition);
            break;
        case 2:
            pCard = new CardTwo(cardPosition);
            break;
        case 3:
            pCard = new CardThree(cardPosition);
            break;
        case 4:
            pCard = new CardFour(cardPosition);
            break;
        case 5:
            pCard = new CardFive(cardPosition);
            break;
        case 6:
            pCard = new CardSix(cardPosition);
            break;
        case 7:
            pCard = new CardSeven(cardPosition);
            break;
        default:break;

        }


        if (pCard)
        {
            pCard->Load(infile);
            AddObjectToCell(pCard);
        }
    }

}
Elevator* Grid::GetNextElevator(const CellPosition & position)
{
    int startH = position.HCell();
    for (int i = position.VCell(); i >= 0; i--)
    {
        for (int j = startH; j < NumHorizontalCells; j++)
        {
            GameObject* pObj = CellList[i][j]->GetGameObject();
            Elevator* pElevator = dynamic_cast<Elevator*>(pObj);
            if (pElevator) return pElevator;
        }
        startH = 0;
    }
    return NULL;
}

void Grid::UpdateInterface() const
{
    if (UI.InterfaceMode == MODE_DESIGN)
    {
        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawCellOrCard(pOut);
            }
        }

        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawElevator(pOut);
            }
        }

        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->Draw(pOut);
        }
    }
    else
    {
        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawElevator(pOut);
            }
        }

        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->Draw(pOut);
        }
        string playersInfo = "";
        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->AppendPlayerInfo(playersInfo);
            if (i < MaxPlayerCount - 1) playersInfo += " | ";
        }
        //playersInfo += " | Turn = P" + to_string(currPlayerNumber);
        pOut->PrintPlayersInfo(playersInfo, currPlayerNumber);
    }
}

void Grid::ClearGrid()
{
    Clipboard = NULL;
    isCut = false;

    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            GameObject* pObj = CellList[i][j]->GetGameObject();
            if (pObj != NULL)
            {
                CellList[i][j]->SetGameObject(NULL);  
                delete pObj;                          
            }
        }
    }
}
 

void Grid::PrintErrorMessage(string msg)
{
    pOut->PrintMessage(msg);
    int x, y;
    pIn->GetPointClicked(x, y);
    pOut->ClearStatusBar();
}
Elevator* Grid::HasElevator(const CellPosition& pos) const {
    //TODO -- DONE
    int cellnum = pos.GetCellNum();
    int vcell = (NumVerticalCells - 1) - ((cellnum - 1) / NumHorizontalCells);
    int hcell = cellnum - 1 - ((NumVerticalCells - 1 - vcell) * NumHorizontalCells);
    Cell* cell = CellList[vcell][hcell];
    return cell->HasElevator();

}
Card* Grid::HasCard(const CellPosition& pos) const {
    //TODO -- DONE
    int cellnum = pos.GetCellNum();
    int vcell = (NumVerticalCells - 1) - ((cellnum - 1) / NumHorizontalCells);
    int hcell = cellnum - 1 - ((NumVerticalCells - 1 - vcell) * NumHorizontalCells);
    Cell* cell = CellList[vcell][hcell];
    return cell->HasCard();

}
void Grid::AddFinishedPlayer(Player* player)
{
    winners[winnersCount] = player;
    winnersCount++;
    someoneHasFinished = true;
}
bool Grid::SomeOneHasFinished() const{
    return someoneHasFinished;
}
void Grid::ResetWinners()
{
    someoneHasFinished = false;
    winnersCount = 0;
    for (int i = 0; i < MaxPlayerCount; i++) {
        winners[i] = NULL;
    }
}
void Grid::CheckForWinner()
{
    Player* best = winners[0];
    for (int i = 1; i < winnersCount; i++)
        if (best->Compare(winners[i]) == -1)
            best = winners[i];
    bool draw = false;
    for (int i = 0; i < winnersCount; i++)
        if (winners[i] != best && best->Compare(winners[i]) == 0)
            draw = true;

    if (draw)
        pOut->PrintMessage("Draw. Multiple players have won");
    else
        pOut->PrintMessage("Player " + to_string(best->getPlayerNum()) + " won!");

    SetEndGame(true);
}