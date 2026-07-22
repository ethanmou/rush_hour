#include "move.h"


Move::Move(Board* board)
{
    action.first = Vehicle::INVALID_ID;
    action.second = 0;
    this->board = board;
    costSoFar = 0;
    estimateToGoal = 0;
    previous = NULL;
}

Move::Move(const Board::MovePair& move, Board* b,  Move *parent)
{
    action = move;
    board = b;
    previous = parent;
    costSoFar = parent->costSoFar + 1;
    estimateToGoal = 0;
}

Move::~Move()
{
    delete board;
}

bool Move::operator<(const Move& rhs) const
{
    int priority = costSoFar + estimateToGoal;
    int rhsPriority = rhs.costSoFar + rhs.estimateToGoal;

    if(priority != rhsPriority) {
        return priority < rhsPriority;
    }
    if(estimateToGoal != rhs.estimateToGoal) {
        return estimateToGoal < rhs.estimateToGoal;
    }
    return (*board) < (*(rhs.board));
}

void Move::score(Heuristic *heur) 
{
    estimateToGoal = heur->compute(*board);
}
