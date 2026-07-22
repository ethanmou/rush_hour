#ifndef SOLVER_H
#define SOLVER_H
#include <vector>
#include <map>
#include <set>
#include "board.h"
#include "move.h"
#include "heur.h"
#include "heap.h"

class Solver
{
public:
    typedef Heap<Move*, MoveScoreComp > MoveHeap;
    typedef std::set<Move*, MoveBoardComp> MoveSet;

    /**
     * @brief Constructs a solver object
     * 
     * @param[in] b Board from which to start the A* search 
     * @param[in] heur Pointer to derived Heuristic implementation 
     *                 that will be used to score Boards. 
     */
    Solver(const Board& b, Heuristic *heur);

    /**
     * @brief Destroy the Solver object
     * 
     */
    ~Solver();

    /**
     * @brief Runs the A* algorithm on the board passed to the constructor
     * 
     * @return true if a solution was found
     * @return false if no solution was found
     */
    bool run();

    /**
     * @brief Returns the solution produce by the LAST call to run().
     *        Should return the moves required to solve the puzzle
     *        in order from the first move to the last move needed to
     *        solve the board
     * 
     * @return Board::MovePairList 
     */
    Board::MovePairList solution() const;


    /**
     * @brief Return how many expansions were performed by the last call
     * to run()
     * 
     * @return int 
     */
    size_t numExpansions() const;
    size_t numGenerated() const;

private:
    Board startBoard_;
    Board::MovePairList solutionMoves_;
    size_t expandedCount_;
    size_t generatedCount_;
    Heuristic *heuristic_;
    std::vector<Move*> ownedMoves_;
};

#endif
