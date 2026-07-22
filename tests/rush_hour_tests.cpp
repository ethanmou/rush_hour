#include <cassert>
#include <sstream>
#include <iostream>
#include "../board.h"
#include "../heur.h"
#include "../solver.h"

using namespace std;

Board sampleBoard()
{
    stringstream input;
    input << "..b...\n"
          << "..b...\n"
          << "aab...\n"
          << "......\n"
          << "......\n"
          << "......\n";
    return Board(input);
}

void testBoardParsing()
{
    Board board = sampleBoard();
    assert(board.size() == 6);
    assert(board.at(2, 0) == 'a');
    assert(board.at(0, 0) == Vehicle::INVALID_ID);
    assert(board.escapeVehicle().length == 2);
    assert(board.escapeVehicle().direction == Vehicle::HORIZONTAL);
}

void testMovesAndUndo()
{
    Board board = sampleBoard();
    assert(!board.canMove('a', 1));
    assert(board.canMove('b', 3));
    assert(board.move('b', 3));
    assert(board.at(3, 2) == 'b');
    assert(board.canMove('a', 4));
    board.undoLastMove();
    assert(board.at(0, 2) == 'b');
    assert(board.at(2, 2) == 'b');
}

void testHeuristics()
{
    Board board = sampleBoard();
    BFSHeuristic bfs;
    DirectHeuristic direct;
    IndirectHeuristic indirect;
    assert(bfs.compute(board) == 0);
    assert(direct.compute(board) == 1);
    assert(indirect.compute(board) >= direct.compute(board));
}

void testSolver()
{
    Board board = sampleBoard();
    DirectHeuristic heuristic;
    Solver solver(board, &heuristic);
    assert(solver.run());
    assert(!solver.solution().empty());
    assert(solver.numGenerated() >= solver.solution().size());
}

int main()
{
    testBoardParsing();
    testMovesAndUndo();
    testHeuristics();
    testSolver();
    cout << "All Rush Hour tests passed." << endl;
    return 0;
}
