# Rush Hour Solver

This project implements an interactive Rush Hour game and an A* solver.

## Build

```sh
make
```

## Run Interactively

```sh
./rh boards/inboard0.in 2
```

Heuristic IDs:

- `0`: BFS, equivalent to a zero heuristic
- `1`: direct blockers in the escape row
- `2`: direct blockers plus selected indirect blockers

Interactive commands:

- `<vehicle> <distance>`: move a vehicle, such as `a 1`
- `?`: print a solver result for the current board
- `Z`: undo the last move
- `Q`: quit

## Solve Without Interaction

```sh
./rh boards/inboard0.in 2 --solve
```

To print every intermediate board in the solution:

```sh
./rh boards/inboard0.in 2 --solve --show-boards
```

## Test

```sh
make test
```

## Clean

```sh
make clean
```
