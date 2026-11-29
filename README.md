# The Last Train

C++17 console simulation for the PF project.

## Build
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train

## Run
./last_train
(or with the sample input: ./last_train < data/test_input.txt)

## Check determinism
Run the sample input twice and compare the outputs:

./last_train < data/test_input.txt > run1.txt
./last_train < data/test_input.txt > run2.txt
diff run1.txt run2.txt

No output from diff means both runs are identical. The game also writes
out/savegame.txt and out/game_summary.txt.

## Folders
- include: header files
- src/core: source files
- data: building.txt, initial-state.txt, test_input.txt
- out: sample run output (savegame.txt, game_summary.txt)
- docs: diagrams and console screenshot
