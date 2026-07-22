#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include "heur.h"
#include "board.h"
#include "solver.h"
using namespace std;

void printUsage(const char* programName);
Heuristic* createHeuristic(int heuristicId);
string heuristicName(int heuristicId);
bool printSolverReport(Board& board, Heuristic* heuristic, const string& name, bool showBoards);
bool runInteractiveGame(Board& board, Heuristic* heuristic, const string& name, bool showBoards);

int main(int argc, char* argv[])
{
    if(argc < 3) {
        printUsage(argv[0]);
        return 1;
    }

    int heuristicId = atoi(argv[2]);
    Heuristic *heuristic = createHeuristic(heuristicId);
    if(heuristic == NULL) {
        cerr << "Heuristic must be in the range 0 to 2...exiting" << endl;
        return 1;
    }

    bool solveOnly = false;
    bool showBoards = false;
    for(int i = 3; i < argc; i++) {
        string option = argv[i];
        if(option == "--solve") {
            solveOnly = true;
        }
        else if(option == "--show-boards") {
            showBoards = true;
        }
        else if(option == "--help") {
            printUsage(argv[0]);
            delete heuristic;
            return 0;
        }
        else {
            cerr << "Unknown option: " << option << endl;
            printUsage(argv[0]);
            delete heuristic;
            return 1;
        }
    }

    ifstream boardFile(argv[1]);
    if(!boardFile) {
        cerr << "Could not open board file: " << argv[1] << endl;
        delete heuristic;
        return 1;
    }

    Board board(boardFile);
    bool solved = false;
    if(solveOnly) {
        solved = printSolverReport(board, heuristic, heuristicName(heuristicId), showBoards);
        delete heuristic;
        return solved ? 0 : 1;
    }
    else {
        runInteractiveGame(board, heuristic, heuristicName(heuristicId), showBoards);
    }

    delete heuristic;
    return 0;
}

void printUsage(const char* programName)
{
    cerr << "Usage: " << programName
         << " <board-file> <heuristic-id> [--solve] [--show-boards]" << endl;
    cerr << "Heuristics: 0 = BFS, 1 = direct blockers, 2 = indirect blockers" << endl;
}

Heuristic* createHeuristic(int heuristicId)
{
    if(heuristicId == 0) {
        return new BFSHeuristic;
    }
    if(heuristicId == 1) {
        return new DirectHeuristic;
    }
    if(heuristicId == 2) {
        return new IndirectHeuristic;
    }
    return NULL;
}

string heuristicName(int heuristicId)
{
    if(heuristicId == 0) {
        return "BFS";
    }
    if(heuristicId == 1) {
        return "direct blockers";
    }
    if(heuristicId == 2) {
        return "indirect blockers";
    }
    return "unknown";
}

bool runInteractiveGame(Board& board, Heuristic* heuristic, const string& name, bool showBoards)
{
    bool won = false;
    cout << board;
    while(!won) {
        Board::VID_T vehicleId;
        int distance;
        cout << "Enter a vehicle and move amount (+ = dn/rt, - = up/lt), 'Q', '?', or 'Z' : ";
        cin >> vehicleId;

        if(vehicleId == 'Q' || vehicleId == 'q')
        {
            break;
        }
        else if(vehicleId == '?') {
            printSolverReport(board, heuristic, name, showBoards);
        }
        else if(vehicleId == 'Z' || vehicleId == 'z')
        {
            try {
                board.undoLastMove();
            }
            catch (std::underflow_error&){
                cout << "No move to undo" << endl;
            }
        }
        else {
            cin >> distance;
            bool moved = board.move(vehicleId, distance);
            if(false == moved) {
                cout << "Illegal move...try again!" << endl;
            }
            else {
                won = board.solved();
            }
        }
        cout << "\n";
        cout << board;
    }
    if(won)
    {
        cout << "You win!" << endl;
    }
    else
    {
        cout << "Don't give up that easily!" << endl;
    }
    return won;
}

bool printSolverReport(Board& board, Heuristic* heuristic, const string& name, bool showBoards)
{
    Solver solver(board, heuristic);
    clock_t startTime = clock();
    bool solved = solver.run();
    clock_t endTime = clock();
    double elapsedSeconds = (double)(endTime - startTime) / CLOCKS_PER_SEC;

    if(solved) {
        Board::MovePairList steps = solver.solution();
        cout << "Solution found" << endl;
        cout << "Heuristic: " << name << endl;
        cout << "Solution length: " << steps.size() << endl;
        cout << "Expanded states: " << solver.numExpansions() << endl;
        cout << "Generated states: " << solver.numGenerated() << endl;
        cout << "Runtime seconds: " << elapsedSeconds << endl;
        for(unsigned i = 0; i < steps.size(); i++) {
            cout << steps[i].first << " " << steps[i].second << endl;
        }

        if(showBoards) {
            Board preview(board);
            cout << "\nInitial board:\n" << preview;
            for(unsigned i = 0; i < steps.size(); i++) {
                preview.move(steps[i].first, steps[i].second);
                cout << "\nAfter move " << i + 1 << " (" << steps[i].first
                     << " " << steps[i].second << "):\n";
                cout << preview;
            }
        }
    }
    else {
        cout << "No Solution exists!" << endl;
    }
    return solved;
}
