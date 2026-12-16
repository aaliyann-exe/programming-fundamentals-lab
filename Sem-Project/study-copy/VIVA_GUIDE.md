# Viva Guide - Dungeon Crawler (CS111L) - Aaliyan Amjad (2603005)

Read `DungeonCrawler_annotated.cpp` once top to bottom. Same code as `submission/DungeonCrawler.cpp` (build: `g++ -std=c++17 -Wall -Wextra DungeonCrawler.cpp -o DungeonCrawler.exe`), plus comments.

## 1. Member division (say this first)

| Section | Member | What it owns |
|---|---|---|
| 1 | **Aaliyan Amjad 2603005** (~40% of code, the largest share) | enums, structs, ANSI colours, input validation (`isWholeNumber`, `getValidInt`, `getValidString`), dynamic grids, combat + overloaded `performAttack`, `drawGameScreen`, `createHero`, `playGame`, `showHowToPlay`, `main` |
| 2 | Pirthvi Raj 2603013 | bubble/insertion sort, binary/linear search, table printing, `bestiaryMenu`, `hallOfFameMenu` |
| 3 | Yamna Khan Afridi 2602971 | Map Studio: `validateMapPlayable` (BFS), `displayMapPreview`, `linearSearchMapByName`, `editMapTiles`, `mapStudioMenu` |
| 4 | Hadia Eman 2603007 | file handling (`splitLine`, `load/save` Monsters, Maps, Scores), `initDefaultData` (default data tables live in Section 1) |

File order: Section 1 (Aaliyan: types, prototypes, helpers, game, `main`) -> 2 (Pirthvi) -> 3 (Yamna) -> 4 (Hadia). The function prototypes at the top of Section 1 declare every function first, so `main` can call code written later. Member order: Aaliyan -> Pirthvi -> Yamna -> Hadia.

## 2. Program flow in 20 seconds

`main` -> `initDefaultData` (load 3 files, create defaults if missing) -> menu loop: Play / Map Studio / Bestiary / Hall of Fame / How to play / Exit -> on exit `freeAllMaps` then quit. Data is saved right after every change.

## 3. Likely questions and answers

**Why structs and not classes?**
Course scope: structs are plain data bundles (`Hero`, `Monster`, `DungeonMap`, `ScoreRecord`). Behaviour lives in ordinary functions that take the struct as a parameter, e.g. `runCombat(hero, m)`.

**What is `char** grid`? Why not `char grid[10][20]`?**
A pointer to pointers: a 2-D array whose size is decided at run time. Maps have different sizes (user can create 5-20 rows, 5-40 cols), and a normal array needs a size known at compile time. `grid[r]` is a row, `grid[r][c]` a tile.

**How do you allocate it?** (`allocateGrid`)
`new char*[rows]` for the row pointers, then `new char[cols]` for each row.

**How do you free it?** (`freeGrid`)
Reverse order: `delete[] grid[r]` for every row, then `delete[] grid`. Skipping this leaks memory. `main` calls `freeAllMaps` before exit; delete-map and edit-undo also free grids.

**Why `copyGrid` (deep copy)?**
When you play, gold pickups and killed monsters change tiles. We play on a copy so the saved map is untouched. Copying only the pointer would make both names point to the same memory.

**What is pass-by-reference (`&`)?**
The function gets the original variable, not a copy. `performAttack(Hero& hero, Monster& m)` lowers the real monster's HP. `string& reason` in `validateMapPlayable` is how it returns an error message along with the bool result. `const &` = no copy and no changes allowed.

**Explain function overloading.**
Same name, different parameters. `performAttack(hero, m)` = normal attack; `performAttack(hero, m, 6)` = heavy attack (bonus damage, 35% miss chance). The compiler picks by the argument list.

**Why do you use `getline` for input instead of `cin >>`?**
`cin >> int` goes into a fail state on letters and leaves junk in the buffer. We read the whole line, then validate it ourselves (digits only, range check). Empty input, `abc`, and huge numbers are all rejected with a message. `readLine` handles EOF (exit instead of infinite loop) and `isWholeNumber` checks the digits. Names are limited to 40 characters so long names like `PF (Prisoner's Farmland) Lab` and `Fear-of-Repeating-Semester` fit; tables use `setw(30)` for map names and `setw(28)` for monster names.

**What does `_getch()` do?**
Reads one key immediately, no Enter needed, nothing echoed. That is what makes real-time W/A/S/D movement possible. It comes from `<conio.h>` (Windows only).

**What are the `\033[...m` strings?**
ANSI escape codes that change terminal colour. `enableAnsiColors()` calls `SetConsoleMode(... ENABLE_VIRTUAL_TERMINAL_PROCESSING)` so Windows consoles render them. That is the only use of `<windows.h>`. `\033[2J\033[H` clears the screen and moves the cursor home.

**Why are there enums?**
`TileType` gives readable names to the map characters (`WALL` is literally `'#'`). `Difficulty` is EASY=1, MEDIUM=2, HARD=3, so the typed menu number can be cast: `(Difficulty)getValidInt(...)`.

**How does combat work?**
`runCombat` loops until someone hits 0 HP. Each round you choose Attack / Heavy / Potion / Flee, then the monster hits back for `attack - rand()%3` (minimum 1). Returns 1 won, 0 died, 2 fled. Monster stats are scaled by difficulty (100%, 130%, 160%) in `playGame` before the fight.

**What happens when I step on each tile?**
`T` damage 6 + 4 x level. `G` 10-25 gold, then the tile becomes floor. `P` +1 potion (H key or combat menu heals 30). `M` fight a random monster from the Bestiary. `E` win. HP <= 0 = "Fallen". `Q` = "Quit". All outcomes are saved to scores.txt.

**How are files stored?**
Plain text, `|` separated, one record per line: `3|Frieza|40|8|15`. `maps.txt` is name line, `rows cols` line, then the grid rows. Loading: `ifstream`, check `is_open()`, `getline` each line, `splitLine` (a plain loop that cuts the line at every `'|'`), `atoi` to convert. Saving: `ofstream` rewrites the whole file. `'|'` is banned in typed names so it cannot break the format.

**What if the files are missing or damaged?**
`load*` returns false when the file is missing/empty, and `initDefaultData` creates defaults (3 maps: `PF (Prisoner's Farmland) Lab`, `Munchies' Sitting`, `FAST ka Classroom`; 5 monsters from `Crazy Dave` to `Fear-of-Repeating-Semester`; 5 scores) and saves them. If the `.txt` files exist they are loaded and never overwritten at start-up. A line with too few fields is skipped. A map with wrong row length stops loading. No crash.

**Bubble sort vs insertion sort?**
Bubble: compare neighbours, swap if out of order; the largest value "bubbles" to the end each pass; early exit when no swaps. Insertion: take the next element and slide it left into place like sorting cards. Both O(n^2). We use bubble for ID (monsters) and gold (scores), insertion for strength (monsters) and turns (scores). Hand-written, no `std::sort`.

**Binary search - what must be true first?**
The list MUST be sorted by the key. That is why the Bestiary calls `bubbleSortMonstersById` before `binarySearchMonsterById` (search by ID, duplicate-ID check, update, delete). It halves the range each step: O(log n). Wrong results on an unsorted list.

**Why linear search for names (scores and maps)?**
The lists are not sorted by name (scores are sorted by gold/turns), so binary search cannot be used. Linear search checks each element, O(n). It is a case-insensitive "contains" match, with a `startIndex` so the caller can find the next match.

**How is a map checked as playable?** (Yamna)
`validateMapPlayable`: legal size, only valid tile chars, exactly one S and one E, then a BFS flood fill from S over non-wall cells (queue in two vectors `queueRow`/`queueCol`, `visited` grid) must reach E. Map edits are tested and undone from a backup if they break the map.

**Which STL parts did you use?**
`vector` for lists of monsters/maps/scores (`push_back`, `erase`, `size`), `string`, `ifstream`/`ofstream`. Sorting and searching are our own code. No `std::sort`/`std::find`, no lambdas, no classes.

**Known limitations (be honest if asked)**
- Windows only (`conio.h`, `windows.h`).
- Arrow keys are not supported, only WASD.
- Heavy-attack numbers and difficulty scaling are simple formulas, not balanced by playtesting.
- Real-time key input (`_getch`) cannot be tested through a pipe. The menu/file/sort/search paths were smoke-tested non-interactively, and the game loop needs a manual playthrough.

## 4. Quick demo script (if asked to show it)

1. Run. Show the three default files being created (delete `*.txt` first).
2. Bestiary: list by strength, add a monster, try a duplicate ID (rejected), search it by ID.
3. Map Studio: list (shows "playable"), edit a tile, try to delete the `S` tile (rejected), create a map.
4. Play Easy: walk onto `G`, `T`, `M`, fight with a heavy attack, reach `E`.
5. Hall of Fame: view by gold, by turns, search by name.
6. Restart the program: everything is still there (loaded from the `.txt` files).
