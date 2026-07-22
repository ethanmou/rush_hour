#include <iostream>
#include <map>
#include <set>
#include <algorithm>
#include "solver.h"

using namespace std;

Solver::Solver(const Board& b, Heuristic *heur)
    : startBoard_(b),
      solutionMoves_(),
      expandedCount_(0),
      generatedCount_(0),
      heuristic_(heur),
      ownedMoves_()
{

}

Solver::~Solver()
{
    for(size_t i = 0; i < ownedMoves_.size(); i++) {
        delete ownedMoves_[i];
    }

}

bool Solver::run()
{
    solutionMoves_.clear();
    expandedCount_ = 0;
    generatedCount_ = 0;

    for(size_t i = 0; i < ownedMoves_.size(); i++) {
        delete ownedMoves_[i];
    }
    ownedMoves_.clear();

    MoveHeap openQueue(2, MoveScoreComp());
    MoveSet closedStates((MoveBoardComp()));
    map<Board, int> bestCost;

    Move* startNode = new Move(new Board(startBoard_));
    startNode->score(heuristic_);
    ownedMoves_.push_back(startNode);

    openQueue.push(startNode);
    bestCost[*(startNode->board)] = startNode->costSoFar;

    Move* goalNode = NULL;

    while(!openQueue.empty()) {
        Move* currentNode = openQueue.top();
        openQueue.pop();

        map<Board, int>::const_iterator knownCost = bestCost.find(*(currentNode->board));
        if(knownCost != bestCost.end() && currentNode->costSoFar > knownCost->second) {
            continue;
        }

        if(closedStates.find(currentNode) != closedStates.end()) {
            continue;
        }

        if(currentNode->board->solved()) {
            goalNode = currentNode;
            break;
        }

        closedStates.insert(currentNode);
        expandedCount_++;

        Board::MovePairList nextActions = currentNode->board->potentialMoves();
        for(size_t i = 0; i < nextActions.size(); i++) {
            Board* nextBoard = new Board(*(currentNode->board));
            nextBoard->move(nextActions[i].first, nextActions[i].second);

            Move* nextNode = new Move(nextActions[i], nextBoard, currentNode);
            generatedCount_++;

            map<Board, int>::const_iterator oldCost = bestCost.find(*nextBoard);
            if(closedStates.find(nextNode) == closedStates.end() &&
               (oldCost == bestCost.end() || nextNode->costSoFar < oldCost->second)) {
                nextNode->score(heuristic_);
                openQueue.push(nextNode);
                bestCost[*(nextNode->board)] = nextNode->costSoFar;
                ownedMoves_.push_back(nextNode);
            }
            else {
                delete nextNode;
            }
        }
    }

    if(goalNode == NULL) {
        return false;
    }

    vector<Board::MovePair> reversedSolution;
    while(goalNode->previous != NULL) {
        reversedSolution.push_back(goalNode->action);
        goalNode = goalNode->previous;
    }

    for(vector<Board::MovePair>::reverse_iterator step = reversedSolution.rbegin();
        step != reversedSolution.rend();
        ++step) {
        solutionMoves_.push_back(*step);
    }

    return true;
}

Board::MovePairList Solver::solution() const
{
    return solutionMoves_;
}

size_t Solver::numExpansions() const
{
    return expandedCount_;
}

size_t Solver::numGenerated() const
{
    return generatedCount_;
}
