#include "board.h"
#include <iomanip>
#include <string>
#include <stdexcept>
#include <set>
#include <cctype>
#include <algorithm>
#include <iostream>
#include <sstream>
using namespace std;

const Board::VID_T Board::escapeID_ = 'a';

Board::Board()
{
    
}

Board::Board(std::istream& is)
{
    vector<string> boardRows;
    string inputLine;
    while(getline(is, inputLine)) {
        stringstream rowStream(inputLine);
        string rowText;
        if(!(rowStream >> rowText)){
            continue;
        }
        boardRows.push_back(rowText);
    }
    if(boardRows.size() == 0) {
        throw std::logic_error("0 size board");
    }
    unsigned rowIndex = 0;
    while(rowIndex < boardRows.size()) {
        if(boardRows[rowIndex].size() != boardRows.size()) {
            throw std::logic_error("Invalid row size");
        }
        rowIndex++;
    }

    grid_.resize(boardRows.size());

    for(int row = 0; row < (int)boardRows.size(); row++) {
        grid_[row].resize(boardRows[row].size());
        for(int col = 0; col < (int)boardRows[row].size(); col++) {
            VID_T cell = boardRows[row][col];
            if(isalpha(cell)) {
                grid_[row][col] = cell;
                map<char, Vehicle>::iterator vehicleEntry = vehicles_.find(cell);
                if(vehicleEntry == vehicles_.end()) {
                    vehicles_.insert(make_pair(cell, Vehicle(row, col, cell)));
                }
                else {
                    if(vehicleEntry->second.startr == row) {
                        vehicleEntry->second.direction = Vehicle::HORIZONTAL;
                        vehicleEntry->second.length = (col - vehicleEntry->second.startc + 1);
#ifdef DEBUG
                        cout << "Increasing " << vehicleEntry->second.id << " to len "
                             << vehicleEntry->second.length
                             << " and dir=" << vehicleEntry->second.direction << endl;
#endif
                    }
                    else {
                        vehicleEntry->second.direction = Vehicle::VERTICAL;
                        vehicleEntry->second.length = (row - vehicleEntry->second.startr + 1);
#ifdef DEBUG
                        cout << "Increasing " << vehicleEntry->second.id << " to len "
                             << vehicleEntry->second.length
                             << " and dir=" << vehicleEntry->second.direction << endl;
#endif
                    }
                }
            }
            else if(Vehicle::INVALID_ID == cell)
            {
                grid_[row][col] = cell;
            }
            else {
                throw std::logic_error("Invalid character in board");
            }
        }
    }
}

Board::Board(const Board& b) :
    vehicles_(b.vehicles_), grid_(b.grid_), history_()
{
}

Board::~Board()
{
}

int Board::size() const 
{
    return (int) grid_.size();
}

Board::VID_T Board::at(int r, int c) const
{
    if(r < 0 || r >= (int)grid_.size() || c < 0 || c >= (int)grid_[r].size())
    {
        throw std::invalid_argument("Out of bounds index to at()");
    }
    return grid_[r][c];
}

const Vehicle& Board::vehicle(VID_T vid) const
{
    return vehicles_.at(vid);
}

const Vehicle& Board::escapeVehicle() const
{
    return vehicles_.at(escapeID_);
}

bool Board::solved() const
{
    // The escape vehicle wins when every cell to its right is empty.
    const Vehicle& v = vehicles_.at(escapeID_);
    int r = v.startr;
    for(int c = v.startc + v.length; c < (int)grid_[r].size(); c++)
    {
        if(grid_[r][c] != Vehicle::INVALID_ID){
            return false;
        }
    }
    return true;
}

bool Board::isLegalMove(VID_T vid, int amount) const
{
    return canMove(vid, amount);
}

bool Board::canMove(VID_T vid, int amount) const
{
    VehicleMap::const_iterator vehicleEntry = vehicles_.find(vid);
    if(vehicleEntry == vehicles_.end() || amount == 0) {
        return false;
    }

    const Vehicle& vehicle = vehicleEntry->second;
    if(vehicle.direction == Vehicle::VERTICAL) {
        int nextRow = vehicle.startr + amount;
        if( (nextRow < 0) || ((nextRow + vehicle.length) > (int) grid_.size()) ) {
            return false;
        }

        if(amount < 0)
        { 
            for(int row = vehicle.startr - 1; row >= nextRow; row--)
            {
                if(grid_[row][vehicle.startc] != Vehicle::INVALID_ID)
                {
                    return false;
                }
            }
        }
        else 
        {
            for(int row = vehicle.startr + vehicle.length;
                row < vehicle.startr + vehicle.length + amount;
                row++)
            {
                if(grid_[row][vehicle.startc] != Vehicle::INVALID_ID)
                {
                    return false;
                }
            }
        }
    }
    if(vehicle.direction == Vehicle::HORIZONTAL) {
        int nextCol = vehicle.startc + amount;

        if( (nextCol < 0) || ((nextCol + vehicle.length) > (int) grid_.size()) ) {
            return false;
        }

        if(amount < 0)
        { 
            for(int col = vehicle.startc - 1; col >= nextCol; col--)
            {
                if(grid_[vehicle.startr][col] != Vehicle::INVALID_ID)
                {
                    return false;
                }
            }
        }
        else 
        {
            for(int col = vehicle.startc + vehicle.length;
                col < vehicle.startc + vehicle.length + amount;
                col++)
            {
                if(grid_[vehicle.startr][col] != Vehicle::INVALID_ID)
                {
                    return false;
                }
            }
        }
    }
    return true;
}

bool Board::move(VID_T vid, int amount)
{
    if(canMove(vid, amount)) {
        history_.push(make_pair(vid, amount));
        Vehicle& vehicle = vehicles_[vid];
        if(vehicle.direction == Vehicle::VERTICAL) {
            vehicle.startr += amount;
        }
        else {
            vehicle.startc += amount;
        }
        rebuildGrid();
        return true;
    }
    else {
        return false;
    }

}

void Board::undoLastMove()
{
    if(history_.empty()) {
        throw std::underflow_error("");
    }

    MovePair lastMove = history_.top();
    history_.pop();

    Vehicle& vehicle = vehicles_[lastMove.first];
    if(vehicle.direction == Vehicle::VERTICAL) {
        vehicle.startr -= lastMove.second;
    }
    else {
        vehicle.startc -= lastMove.second;
    }

    rebuildGrid();

}

Board::MovePairList Board::potentialMoves() const
{
    MovePairList moves;
    for(VehicleMap::const_iterator vehicleEntry = vehicles_.begin();
        vehicleEntry != vehicles_.end();
        ++vehicleEntry) {
        VID_T vehicleId = vehicleEntry->first;
        int distance = -1;
        while(canMove(vehicleId, distance)) {
            moves.push_back(make_pair(vehicleId, distance));
            distance--;
        }
        distance = 1;
        while(canMove(vehicleId, distance)) {
            moves.push_back(make_pair(vehicleId, distance));
            distance++;
        }
    }
    return moves;
}

bool Board::operator<(const Board& other) const
{
    VehicleMap::const_iterator left = vehicles_.begin();
    VehicleMap::const_iterator right = other.vehicles_.begin();

    while(left != vehicles_.end() && right != other.vehicles_.end()) {
        if(left->first != right->first) {
            return left->first < right->first;
        }
        const Vehicle& leftVehicle = left->second;
        const Vehicle& rightVehicle = right->second;
        if(leftVehicle.startr != rightVehicle.startr) {
            return leftVehicle.startr < rightVehicle.startr;
        }
        if(leftVehicle.startc != rightVehicle.startc) {
            return leftVehicle.startc < rightVehicle.startc;
        }
        if(leftVehicle.length != rightVehicle.length) {
            return leftVehicle.length < rightVehicle.length;
        }
        if(leftVehicle.direction != rightVehicle.direction) {
            return leftVehicle.direction < rightVehicle.direction;
        }
        ++left;
        ++right;
    }
    return left == vehicles_.end() && right != other.vehicles_.end();
}

std::ostream& operator<<(std::ostream& os, const Board& b)
{
    for(int row = 0; row < (int)b.grid_.size(); row++) {
        for(int col = 0; col < (int)b.grid_[row].size(); col++) {
            os << b.grid_[row][col];
        }
        os << endl;
    }
    return os;
}

void Board::rebuildGrid()
{
    for(int row = 0; row < (int)grid_.size(); row++) {
        for(int col = 0; col < (int)grid_[row].size(); col++) {
            grid_[row][col] = Vehicle::INVALID_ID;
        }
    }
    for(VehicleMap::const_iterator vehicleEntry = vehicles_.begin();
        vehicleEntry != vehicles_.end();
        ++vehicleEntry)
    {
        const Vehicle& vehicle = vehicleEntry->second;
        if(vehicle.direction == Vehicle::VERTICAL)
        {
            for(int rowOffset = 0; rowOffset < vehicle.length; rowOffset++)
            {
                grid_[vehicle.startr + rowOffset][vehicle.startc] = vehicle.id;
            }
        }
        else 
        {
            for(int colOffset = 0; colOffset < vehicle.length; colOffset++)
            {
                grid_[vehicle.startr][vehicle.startc + colOffset] = vehicle.id;
            }
        }
    }
}
