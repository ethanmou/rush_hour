#include <cmath>
#include "heur.h"
#include <vector>
#include <set>
using namespace std;

size_t BFSHeuristic::compute(const Board& b)
{
    return 0U;
}


size_t DirectHeuristic::compute(const Board& b)
{
    // Count distinct vehicles directly blocking the escape row.
    const Vehicle& a = b.escapeVehicle();
    int row = a.startr;
    set<Board::VID_T> seen;

    for(int c = a.startc + a.length; c < b.size(); c++) {
        Board::VID_T id = b.at(row, c);
        if(id != Vehicle::INVALID_ID) {
            seen.insert(id);
        }
    }
    return seen.size();
}

size_t IndirectHeuristic::compute(const Board& b)
{
    // Count direct blockers plus unavoidable blockers that keep them from moving.
    const Vehicle& a = b.escapeVehicle();
    int row = a.startr;

    set<Board::VID_T> direct;
    for(int c = a.startc + a.length; c < b.size(); c++) {
        Board::VID_T id = b.at(row, c);
        if(id != Vehicle::INVALID_ID) {
            direct.insert(id);
        }
    }

    set<Board::VID_T> counted = direct;

    for(set<Board::VID_T>::iterator it = direct.begin(); it != direct.end(); ++it) {
        const Vehicle& v = b.vehicle(*it);

        if(v.direction != Vehicle::VERTICAL) {
            continue;
        }

        int upNeed = v.startr + v.length - row;
        int downNeed = row - v.startr + 1;

        bool canClearUp = (v.startr - upNeed >= 0);
        bool canClearDown = (v.startr + v.length - 1 + downNeed < b.size());

        set<Board::VID_T> upBlockers;
        if(canClearUp) {
            for(int r = v.startr - 1; r >= v.startr - upNeed; r--) {
                Board::VID_T id = b.at(r, v.startc);
                if(id != Vehicle::INVALID_ID && id != v.id) {
                    upBlockers.insert(id);
                }
            }
        }

        set<Board::VID_T> downBlockers;
        if(canClearDown) {
            for(int r = v.startr + v.length; r <= v.startr + v.length + downNeed - 1; r++) {
                Board::VID_T id = b.at(r, v.startc);
                if(id != Vehicle::INVALID_ID && id != v.id) {
                    downBlockers.insert(id);
                }
            }
        }

        bool pathUpClear = canClearUp && upBlockers.empty();
        bool pathDownClear = canClearDown && downBlockers.empty();

        if(pathUpClear || pathDownClear) {
            continue;
        }

        if(canClearUp && !canClearDown) {
            counted.insert(upBlockers.begin(), upBlockers.end());
        }
        else if(!canClearUp && canClearDown) {
            counted.insert(downBlockers.begin(), downBlockers.end());
        }
    }

    return counted.size();
}
