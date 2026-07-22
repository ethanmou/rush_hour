CXX := g++
CXXFLAGS := -g -Wall --std=c++11

all: rh

board.o : board.cpp board.h vehicle.h stack.h llist.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

heur.o : heur.cpp heur.h board.h vehicle.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

move.o : move.cpp move.h board.h heur.h vehicle.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

solver.o : solver.cpp solver.h move.h board.h heur.h vehicle.h heap.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

rh : rh.cpp board.o heur.o move.o solver.o
	$(CXX) $(CXXFLAGS) $^ -o $@

tests/rush_hour_tests : tests/rush_hour_tests.cpp board.o heur.o move.o solver.o
	$(CXX) $(CXXFLAGS) $^ -o $@

test: tests/rush_hour_tests
	./tests/rush_hour_tests

clean:
	rm -f *.o rh tests/rush_hour_tests *~
	rm -rf *.dSYM tests/*.dSYM

.PHONY: all clean test
