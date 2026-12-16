// ============================================================================
//  Air University Islamabad - Department of Computer Science
//  CS111L Programming Fundamentals Lab - Semester Project
//  PROJECT : DUNGEON CRAWLER (console game + record management)
//
//  Group Members:
//     Aaliyan Amjad      2603005   (Section 1 - Core, Game Engine, Main)
//     Hadia Eman         2603007   (Section 2 - File Handling)
//     Pirthvi Raj        2603013   (Section 3 - Sorting, Searching, Menus)
//     Yamna Khan Afridi  2602971   (Section 4 - Map Studio)
// ============================================================================
// STUDY NOTE - libraries used and why:
// <iostream>  cin/cout for keyboard + screen.     <fstream>  ifstream/ofstream for reading/writing .txt files.
// <sstream>   stringstream: split a text line.    <string>   the string type.   <vector> resizable array.
// <iomanip>   setw()/left to align tables.        <cstdlib>  rand(), atoi(), exit().   <ctime> time() to seed rand().
// <conio.h>   _getch(): read ONE key press instantly, without waiting for Enter (needed for real-time WASD).
// No OOP anywhere: only structs that hold data + normal functions that receive the data as parameters.
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <conio.h>
// STUDY NOTE - <windows.h> is used for ONE thing only: turning on ANSI colour support in the console
// (see enableAnsiColors). WIN32_LEAN_AND_MEAN just stops it pulling in extra stuff we do not need.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
using namespace std;

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

// ============================================================================
//  SECTION 1 (PART A) : AALIYAN AMJAD (2603005)
//  Enums, structs, colours, input validation, dynamic grid memory
// ============================================================================
// STUDY NOTE - enum = a named list of constants. Here each name is given the actual CHARACTER it stands for,
// so WALL really equals '#'. That lets us write  grid[r][c] == WALL  instead of  grid[r][c] == '#'  (readable).
enum TileType { WALL = '#', FLOOR = '.', START = 'S', EXIT = 'E', TRAP = 'T',
                GOLD = 'G', POTION = 'P', MONSTER = 'M' };
// STUDY NOTE - Difficulty uses explicit numbers 1,2,3 so the menu choice the user types can be cast
// straight into the enum:  (Difficulty)getValidInt(...).
enum Difficulty { EASY = 1, MEDIUM = 2, HARD = 3 };

// STUDY NOTE - struct = a bundle of related variables under one name. These are PURE DATA structs:
// no functions inside them (that would be OOP). Functions like runCombat(hero, m) take them as parameters.
struct Hero { string name; int hp, maxHp, attack, gold, turns, kills, potions, row, col; };
struct Monster { int id; string name; int hp, attack, reward; };
// STUDY NOTE - 'char** grid' is a pointer to pointers = a 2-D array created at run time.
// grid[r] is one row (a char*), grid[r][c] is one tile. The size (rows, cols) is stored next to it
// because the grid itself does not remember how big it is.
struct DungeonMap { string name; int rows, cols; char** grid; };
struct ScoreRecord { string name; int gold, turns, difficulty; string result; };

// STUDY NOTE - ANSI escape codes: text starting with ESC (\033) + '[' + number + 'm' tells the terminal to
// change colour. Printing RED then text then RESET shows that text in red. They are 'const' so nobody changes them.
const string RESET = "\033[0m", BOLD = "\033[1m", GREY = "\033[90m", RED = "\033[91m";
const string GREEN = "\033[92m", YELLOW = "\033[93m", BLUE = "\033[94m", MAGENTA = "\033[95m", CYAN = "\033[96m";

// STUDY NOTE - Old Windows consoles print the escape codes as garbage. This asks Windows to switch on
// 'virtual terminal processing' so the codes become colours. If output is piped to a file, GetConsoleMode fails
// and we simply skip it (nothing breaks).
void enableAnsiColors() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

// STUDY NOTE - removes spaces/tabs/\r from both ends of a string, so "  y " is treated as "y".
string trimText(string s) {
    int start = 0, end = (int)s.length() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r')) start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r')) end--;
    return s.substr(start, end - start + 1);
}

string toLowerText(string s) {
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] + 32;
    return s;
}

// STUDY NOTE - every input in this program uses getline (whole line) instead of cin >> value.
// Why: cin >> breaks when the user types letters for a number (cin.fail() state, leftover characters in the buffer).
// getline always takes the full line, then we check it ourselves. If the input stream is closed (EOF) we exit
// instead of looping forever.
string readLine(const string& prompt) {
    string line;
    cout << prompt;
    if (!getline(cin, line)) {
        if (cin.eof()) { cout << "\nInput closed. Exiting.\n"; exit(0); }
        cin.clear();
        cin.ignore(10000, '\n');
        return "";
    }
    return trimText(line);
}

// STUDY NOTE - input validation loop. Keeps asking until the text is only digits (optional leading '-')
// AND the number is inside [minVal, maxVal]. Never crashes on 'abc', empty input or huge numbers.
int getValidInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        string line = readLine(prompt);
        int start = (!line.empty() && line[0] == '-') ? 1 : 0;
        bool ok = (int)line.length() > start && line.length() <= 9;
        for (int i = start; ok && i < (int)line.length(); i++)
            if (line[i] < '0' || line[i] > '9') ok = false;
        if (!ok) { cout << RED << "  Invalid input. Enter a whole number." << RESET << endl; continue; }
        int value = atoi(line.c_str());
        if (value >= minVal && value <= maxVal) return value;
        cout << RED << "  Number must be between " << minVal << " and " << maxVal << "." << RESET << endl;
    }
}

// STUDY NOTE - rejects empty text, text longer than 24 chars, and '|' (we use '|' as the separator in our
// save files, so allowing it would corrupt the file).
string getValidString(const string& prompt) {
    while (true) {
        string line = readLine(prompt);
        if (line.empty()) cout << RED << "  Input cannot be empty." << RESET << endl;
        else if (line.length() > 24) cout << RED << "  Maximum 24 characters." << RESET << endl;
        else if (line.find('|') != string::npos) cout << RED << "  The '|' character is not allowed." << RESET << endl;
        else return line;
    }
}

// STUDY NOTE - only accepts y/Y/n/N and returns true/false, so callers write: if (getYesNo("Delete?"))
bool getYesNo(const string& prompt) {
    while (true) {
        string line = readLine(prompt + " (y/n): ");
        if (line == "y" || line == "Y") return true;
        if (line == "n" || line == "N") return false;
        cout << RED << "  Please type y or n." << RESET << endl;
    }
}

// STUDY NOTE - dynamic 2-D array with new[]:
//   step 1: new char*[rows]      -> an array of 'rows' row-pointers
//   step 2: for each row, new char[cols] -> the actual tiles of that row
// Every new[] MUST later be matched by a delete[] (see freeGrid) or we leak memory.
char** allocateGrid(int rows, int cols) {
    char** grid = new char*[rows];
    for (int r = 0; r < rows; r++) {
        grid[r] = new char[cols];
        for (int c = 0; c < cols; c++) grid[r][c] = FLOOR;
    }
    return grid;
}

// STUDY NOTE - a DEEP copy: allocate a brand-new grid and copy tile by tile. If we only copied the pointer
// (a shallow copy) both maps would share the same memory and playing would damage the saved map.
// playGame and the map editor (undo backup) both rely on this.
char** copyGrid(char** src, int rows, int cols) {
    char** copy = allocateGrid(rows, cols);
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++) copy[r][c] = src[r][c];
    return copy;
}

// STUDY NOTE - frees memory in REVERSE order of allocation: first every row (delete[] grid[r]),
// then the row-pointer array itself (delete[] grid). The NULL check makes it safe to call on an empty map.
void freeGrid(char** grid, int rows) {
    if (grid == NULL) return;
    for (int r = 0; r < rows; r++) delete[] grid[r];
    delete[] grid;
}

// STUDY NOTE - the vector frees its own struct objects automatically, but NOT the memory our pointers point to.
// So before clearing the vector we must free every grid by hand.
void freeAllMaps(vector<DungeonMap>& maps) {
    for (int i = 0; i < (int)maps.size(); i++) freeGrid(maps[i].grid, maps[i].rows);
    maps.clear();
}

string difficultyName(Difficulty d) {
    if (d == EASY) return "Easy";
    return (d == MEDIUM) ? "Medium" : "Hard";
}

// ============================================================================
//  SECTION 2 : HADIA EMAN (2603007)
//  File handling: maps.txt, monsters.txt, scores.txt + default data
// ============================================================================
// splits one saved line on '|' into parts[]; returns false if the line is damaged
// STUDY NOTE - our text files store one record per line like  3|Goblin Raider|40|8|15.
// stringstream lets us treat a string like a file; getline(ss, part, '|') reads up to the next '|'.
// If a line has fewer fields than needed it is damaged and the caller skips it instead of crashing.
bool splitLine(const string& line, string parts[], int needed) {
    stringstream ss(line);
    int count = 0;
    while (count < needed && getline(ss, parts[count], '|')) count++;
    return count == needed;
}

// STUDY NOTE - file reading pattern: (1) open ifstream, (2) ALWAYS check is_open() - the file may not exist,
// (3) read with while (getline(file, line)), (4) close. Returns false if the file is missing/empty so
// initDefaultData knows it must create default data. atoi() converts text to int.
bool loadMonsters(vector<Monster>& monsters) {
    ifstream file("monsters.txt");
    if (!file.is_open()) return false;
    monsters.clear();
    string line, p[5];
    while (getline(file, line)) {
        if (!splitLine(trimText(line), p, 5)) continue;
        Monster m = { atoi(p[0].c_str()), p[1], atoi(p[2].c_str()), atoi(p[3].c_str()), atoi(p[4].c_str()) };
        monsters.push_back(m);
    }
    file.close();
    return !monsters.empty();
}

// STUDY NOTE - ofstream opens the file for writing and ERASES the old content, then we write the whole vector
// again. We do this after every add/update/delete so the file always matches memory.
bool saveMonsters(const vector<Monster>& monsters) {
    ofstream file("monsters.txt");
    if (!file.is_open()) { cout << RED << "  Error: cannot write monsters.txt" << RESET << endl; return false; }
    for (int i = 0; i < (int)monsters.size(); i++)
        file << monsters[i].id << "|" << monsters[i].name << "|" << monsters[i].hp << "|"
             << monsters[i].attack << "|" << monsters[i].reward << "\n";
    file.close();
    return true;
}

bool loadScores(vector<ScoreRecord>& scores) {
    ifstream file("scores.txt");
    if (!file.is_open()) return false;
    scores.clear();
    string line, p[5];
    while (getline(file, line)) {
        if (!splitLine(trimText(line), p, 5)) continue;
        ScoreRecord s = { p[0], atoi(p[1].c_str()), atoi(p[2].c_str()), atoi(p[3].c_str()), p[4] };
        scores.push_back(s);
    }
    file.close();
    return !scores.empty();
}

bool saveScores(const vector<ScoreRecord>& scores) {
    ofstream file("scores.txt");
    if (!file.is_open()) { cout << RED << "  Error: cannot write scores.txt" << RESET << endl; return false; }
    for (int i = 0; i < (int)scores.size(); i++)
        file << scores[i].name << "|" << scores[i].gold << "|" << scores[i].turns << "|"
             << scores[i].difficulty << "|" << scores[i].result << "\n";
    file.close();
    return true;
}

// STUDY NOTE - maps.txt format:  name line, 'rows cols' line, then 'rows' lines of tiles.
// After reading we check the sizes and every row length; a damaged map frees its half-built grid and stops loading.
bool loadMaps(vector<DungeonMap>& maps) {
    ifstream file("maps.txt");
    if (!file.is_open()) return false;
    freeAllMaps(maps);
    string line;
    while (getline(file, line)) {
        string name = trimText(line), sizeLine;
        if (name.empty()) continue;
        int rows = 0, cols = 0;
        if (!getline(file, sizeLine)) break;
        stringstream ss(sizeLine);
        ss >> rows >> cols;
        if (rows < 3 || rows > 30 || cols < 3 || cols > 60) break;
        DungeonMap m = { name, rows, cols, allocateGrid(rows, cols) };
        bool good = true;
        for (int r = 0; r < rows && good; r++) {
            string rowText;
            good = getline(file, rowText) && (int)trimText(rowText).length() == cols;
            for (int c = 0; good && c < cols; c++) m.grid[r][c] = trimText(rowText)[c];
        }
        if (!good) { freeGrid(m.grid, rows); break; }
        maps.push_back(m);
    }
    file.close();
    return !maps.empty();
}

bool saveMaps(const vector<DungeonMap>& maps) {
    ofstream file("maps.txt");
    if (!file.is_open()) { cout << RED << "  Error: cannot write maps.txt" << RESET << endl; return false; }
    for (int i = 0; i < (int)maps.size(); i++) {
        file << maps[i].name << "\n" << maps[i].rows << " " << maps[i].cols << "\n";
        for (int r = 0; r < maps[i].rows; r++) {
            for (int c = 0; c < maps[i].cols; c++) file << maps[i].grid[r][c];
            file << "\n";
        }
    }
    file.close();
    return true;
}

Monster makeMonster(int id, string name, int hp, int attack, int reward) {
    Monster m = { id, name, hp, attack, reward };
    return m;
}

ScoreRecord makeScore(string name, int gold, int turns, int difficulty, string result) {
    ScoreRecord s = { name, gold, turns, difficulty, result };
    return s;
}

DungeonMap makeMapFromRows(string name, const string rows[], int rowCount) {
    DungeonMap m = { name, rowCount, (int)rows[0].length(), NULL };
    m.grid = allocateGrid(m.rows, m.cols);
    for (int r = 0; r < m.rows; r++)
        for (int c = 0; c < m.cols; c++)
            m.grid[r][c] = (c < (int)rows[r].length()) ? rows[r][c] : (char)WALL;
    return m;
}

// STUDY NOTE - called once at start-up. For each file: try to load; if that fails (missing/empty) fill the
// vector with built-in defaults and save them, so the program always starts with 3 maps, 5 monsters, 3 scores.
void initDefaultData(vector<Monster>& monsters, vector<DungeonMap>& maps, vector<ScoreRecord>& scores) {
    if (!loadMonsters(monsters)) {
        monsters.clear();
        monsters.push_back(makeMonster(1, "Giant Rat", 20, 4, 8));
        monsters.push_back(makeMonster(2, "Skeleton", 30, 6, 12));
        monsters.push_back(makeMonster(3, "Goblin Raider", 40, 8, 15));
        monsters.push_back(makeMonster(4, "Orc Brute", 60, 10, 25));
        monsters.push_back(makeMonster(5, "Cave Troll", 70, 12, 40));
        saveMonsters(monsters);
        cout << GREY << "  [monsters.txt missing - default bestiary created]" << RESET << endl;
    }
    if (!loadScores(scores)) {
        scores.clear();
        scores.push_back(makeScore("Aaliyan", 95, 64, 1, "Escaped"));
        scores.push_back(makeScore("Hadia", 60, 48, 2, "Escaped"));
        scores.push_back(makeScore("Pirthvi", 30, 35, 3, "Fallen"));
        saveScores(scores);
        cout << GREY << "  [scores.txt missing - sample scores created]" << RESET << endl;
    }
    if (!loadMaps(maps)) {
        freeAllMaps(maps);
        string m1[10] = { "####################", "#S...G.#....T....P.#", "#.####.#.######.##.#",
            "#.#....#......#.#..#", "#.#.##.######.#.#.##", "#...#G........#.#..#", "###.####.#.#.##.#T.#",
            "#...T..#.#.#....#..#", "#.M.##...#.####.G.E#", "####################" };
        string m2[9] = { "######################", "#S...M....T.....G..P.#", "###################.##",
            "#..G...M....T......G.#", "#.####################", "#P..M....G....T.....M#",
            "###################.##", "#....T....M.....G..E.#", "######################" };
        string m3[8] = { "##########################", "#S..#....T....#.G....M...#",
            "#......M......T......G...#", "###.####.####.####.#######", "#...P...G...T...M...T....#",
            "#####.#####.#####.#######", "#..M....T....G....M.....E#", "##########################" };
        maps.push_back(makeMapFromRows("Training Cellar", m1, 10));
        maps.push_back(makeMapFromRows("Goblin Warren", m2, 9));
        maps.push_back(makeMapFromRows("Dragon Keep", m3, 8));
        saveMaps(maps);
        cout << GREY << "  [maps.txt missing - 3 default maps created]" << RESET << endl;
    }
}

// ============================================================================
//  SECTION 3 : PIRTHVI RAJ (2603013)
//  Hand-written sorting and searching, Bestiary and Hall of Fame menus
// ============================================================================
// STUDY NOTE - one number that ranks monsters: HP plus 4 x attack. Used by the strength sort.
int monsterStrength(const Monster& m) { return m.hp + m.attack * 4; }

// STUDY NOTE - BUBBLE SORT: repeatedly compare neighbours and swap if they are in the wrong order.
// After pass 1 the biggest id is at the end, after pass 2 the second biggest, ... so each pass can look at one
// element less (n-1-i). 'swapped' lets us stop early if a pass made no swap (already sorted).
// Simple to write, slow for big data: O(n^2).
void bubbleSortMonstersById(vector<Monster>& v) {
    int n = (int)v.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (v[j].id > v[j + 1].id) {
                Monster temp = v[j]; v[j] = v[j + 1]; v[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// STUDY NOTE - INSERTION SORT: like sorting playing cards in your hand. Take element i (the 'key'), shift every
// bigger element on its left one step right, then drop the key into the gap. Good for small or nearly sorted
// lists. Also O(n^2) worst case, but it does fewer swaps than bubble sort.
void insertionSortMonstersByStrength(vector<Monster>& v) {
    for (int i = 1; i < (int)v.size(); i++) {
        Monster key = v[i];
        int j = i - 1;
        while (j >= 0 && monsterStrength(v[j]) > monsterStrength(key)) { v[j + 1] = v[j]; j--; }
        v[j + 1] = key;
    }
}

// STUDY NOTE - BINARY SEARCH: look at the middle element; if the id is smaller search the left half, else the
// right half. Each step halves the list: O(log n). PREREQUISITE: the vector MUST already be sorted by id,
// which is why the menu calls bubbleSortMonstersById first. On an unsorted list it gives wrong answers.
int binarySearchMonsterById(const vector<Monster>& v, int id) {
    int low = 0, high = (int)v.size() - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (v[mid].id == id) return mid;
        if (v[mid].id < id) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

void bubbleSortScoresByGold(vector<ScoreRecord>& v) {
    int n = (int)v.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            if (v[j].gold < v[j + 1].gold) {
                ScoreRecord temp = v[j]; v[j] = v[j + 1]; v[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void insertionSortScoresByTurns(vector<ScoreRecord>& v) {
    for (int i = 1; i < (int)v.size(); i++) {
        ScoreRecord key = v[i];
        int j = i - 1;
        while (j >= 0 && v[j].turns > key.turns) { v[j + 1] = v[j]; j--; }
        v[j + 1] = key;
    }
}

// STUDY NOTE - LINEAR SEARCH: check every element one by one, O(n). We use it for names because the list is
// sorted by gold/turns, not by name, so binary search is impossible. 'startIndex' lets the caller ask for the
// NEXT match after the previous one. find() here is the string member function, not std::find.
int linearSearchScoresByName(const vector<ScoreRecord>& v, const string& name, int startIndex) {
    string target = toLowerText(name);
    for (int i = startIndex; i < (int)v.size(); i++)
        if (toLowerText(v[i].name).find(target) != string::npos) return i;
    return -1;
}

void printMonsterTable(const vector<Monster>& v) {
    cout << "\n  " << left << setw(6) << "ID" << setw(18) << "Name" << setw(7) << "HP" << setw(8) << "Attack"
         << setw(8) << "Reward" << "Strength\n  " << string(55, '-') << endl;
    for (int i = 0; i < (int)v.size(); i++)
        cout << "  " << left << setw(6) << v[i].id << setw(18) << v[i].name << setw(7) << v[i].hp
             << setw(8) << v[i].attack << setw(8) << v[i].reward << monsterStrength(v[i]) << endl;
}

void printScoreTable(const vector<ScoreRecord>& v) {
    cout << "\n  " << left << setw(4) << "#" << setw(16) << "Player" << setw(7) << "Gold" << setw(8) << "Turns"
         << setw(10) << "Level" << "Result\n  " << string(55, '-') << endl;
    for (int i = 0; i < (int)v.size(); i++)
        cout << "  " << left << setw(4) << i + 1 << setw(16) << v[i].name << setw(7) << v[i].gold << setw(8)
             << v[i].turns << setw(10) << difficultyName((Difficulty)v[i].difficulty) << v[i].result << endl;
}

// STUDY NOTE - the menu pattern used everywhere: while (!back) { print options; read choice; if/else-if per
// option }. Duplicate-ID check on Add = sort by id, then binary search; if found, refuse. Vector erase(begin()+idx)
// removes one element. Every change is followed by saveMonsters().
void bestiaryMenu(vector<Monster>& monsters) {
    bool back = false;
    while (!back) {
        cout << "\n" << BOLD << "  ===== BESTIARY =====" << RESET << "\n  1. List by ID\n  2. List by strength\n"
             << "  3. Add monster\n  4. Search by ID\n  5. Update monster\n  6. Delete monster\n  7. Back\n";
        int choice = getValidInt("  Choice: ", 1, 7);
        if (choice == 1) { bubbleSortMonstersById(monsters); printMonsterTable(monsters); }
        else if (choice == 2) { insertionSortMonstersByStrength(monsters); printMonsterTable(monsters); }
        else if (choice == 3) {
            int id = getValidInt("  New monster ID (1-9999): ", 1, 9999);
            bubbleSortMonstersById(monsters);
            if (binarySearchMonsterById(monsters, id) != -1) {
                cout << RED << "  A monster with ID " << id << " already exists." << RESET << endl;
                continue;
            }
            string name = getValidString("  Name: ");
            int hp = getValidInt("  HP (1-500): ", 1, 500);
            int atk = getValidInt("  Attack (1-100): ", 1, 100);
            int reward = getValidInt("  Gold reward (0-500): ", 0, 500);
            monsters.push_back(makeMonster(id, name, hp, atk, reward));
            bubbleSortMonstersById(monsters);
            if (saveMonsters(monsters)) cout << GREEN << "  Monster added and saved." << RESET << endl;
        } else if (choice >= 4 && choice <= 6) {
            int id = getValidInt("  Monster ID: ", 1, 9999);
            bubbleSortMonstersById(monsters);
            int idx = binarySearchMonsterById(monsters, id);
            if (idx == -1) { cout << YELLOW << "  No monster with ID " << id << "." << RESET << endl; continue; }
            if (choice == 4) {
                vector<Monster> one(1, monsters[idx]);
                printMonsterTable(one);
            } else if (choice == 5) {
                monsters[idx].name = getValidString("  New name: ");
                monsters[idx].hp = getValidInt("  New HP (1-500): ", 1, 500);
                monsters[idx].attack = getValidInt("  New attack (1-100): ", 1, 100);
                monsters[idx].reward = getValidInt("  New reward (0-500): ", 0, 500);
                if (saveMonsters(monsters)) cout << GREEN << "  Monster updated and saved." << RESET << endl;
            } else if (monsters.size() == 1) {
                cout << RED << "  Cannot delete the last monster." << RESET << endl;
            } else if (getYesNo("  Delete " + monsters[idx].name + "?")) {
                monsters.erase(monsters.begin() + idx);
                if (saveMonsters(monsters)) cout << GREEN << "  Monster deleted and saved." << RESET << endl;
            }
        } else back = true;
    }
}

void hallOfFameMenu(vector<ScoreRecord>& scores) {
    bool back = false;
    while (!back) {
        cout << "\n" << BOLD << "  ===== HALL OF FAME =====" << RESET << "\n  1. View by gold (highest first)\n"
             << "  2. View by turns (fewest first)\n  3. Search by player name\n  4. Delete an entry\n  5. Back\n";
        int choice = getValidInt("  Choice: ", 1, 5);
        if (choice == 1) { bubbleSortScoresByGold(scores); printScoreTable(scores); }
        else if (choice == 2) { insertionSortScoresByTurns(scores); printScoreTable(scores); }
        else if (choice == 3) {
            string name = getValidString("  Player name (or part of it): ");
            vector<ScoreRecord> found;
            for (int i = linearSearchScoresByName(scores, name, 0); i != -1; i = linearSearchScoresByName(scores, name, i + 1))
                found.push_back(scores[i]);
            if (found.empty()) cout << YELLOW << "  No scores found for \"" << name << "\"." << RESET << endl;
            else printScoreTable(found);
        } else if (choice == 4) {
            if (scores.empty()) { cout << YELLOW << "  No scores to delete." << RESET << endl; continue; }
            printScoreTable(scores);
            int num = getValidInt("  Entry # to delete (0 = cancel): ", 0, (int)scores.size());
            if (num != 0 && getYesNo("  Delete entry of " + scores[num - 1].name + "?")) {
                scores.erase(scores.begin() + (num - 1));
                if (saveScores(scores)) cout << GREEN << "  Entry deleted and saved." << RESET << endl;
            }
        } else back = true;
    }
}

// ============================================================================
//  SECTION 4 : YAMNA KHAN AFRIDI (2602971)
//  Map Studio: validation, preview, search, create / edit / delete maps
// ============================================================================
bool isValidTile(char t) {
    return t == WALL || t == FLOOR || t == START || t == EXIT || t == TRAP || t == GOLD || t == POTION || t == MONSTER;
}

// STUDY NOTE - a map is playable if: size is legal, only known tiles, exactly one S and one E, and the exit can be
// reached. Reachability uses a flood fill: start at S, visit every neighbouring non-wall cell (up/down/left/right),
// mark visited cells in a second grid ('seen'), and see whether E gets visited. The two vectors qr/qc act as
// a queue of cells still to visit. 'string& reason' is a REFERENCE parameter: the function writes the error text
// back into the caller's variable.
bool validateMapPlayable(const DungeonMap& m, string& reason) {
    if (m.rows < 5 || m.rows > 20 || m.cols < 5 || m.cols > 40) {
        reason = "Size must be 5-20 rows and 5-40 columns.";
        return false;
    }
    int starts = 0, exits = 0, sr = 0, sc = 0;
    for (int r = 0; r < m.rows; r++) {
        for (int c = 0; c < m.cols; c++) {
            char t = m.grid[r][c];
            if (!isValidTile(t)) { reason = string("Unknown tile '") + t + "' found."; return false; }
            if (t == START) { starts++; sr = r; sc = c; }
            if (t == EXIT) exits++;
        }
    }
    if (starts != 1 || exits != 1) { reason = "Map needs exactly one S and one E."; return false; }
    // flood fill from S: visit every non-wall neighbour; queue kept in two vectors
    char** seen = allocateGrid(m.rows, m.cols);
    vector<int> qr(1, sr), qc(1, sc);
    seen[sr][sc] = 'x';
    int dr[4] = { -1, 1, 0, 0 }, dc[4] = { 0, 0, -1, 1 };
    bool reached = false;
    for (int head = 0; head < (int)qr.size(); head++) {
        if (m.grid[qr[head]][qc[head]] == EXIT) reached = true;
        for (int d = 0; d < 4; d++) {
            int nr = qr[head] + dr[d], nc = qc[head] + dc[d];
            if (nr < 0 || nr >= m.rows || nc < 0 || nc >= m.cols) continue;
            if (m.grid[nr][nc] == WALL || seen[nr][nc] == 'x') continue;
            seen[nr][nc] = 'x';
            qr.push_back(nr);
            qc.push_back(nc);
        }
    }
    freeGrid(seen, m.rows);
    reason = reached ? "OK" : "Exit E cannot be reached from start S.";
    return reached;
}

// STUDY NOTE - prints the grid with row/column numbers (columns shown as digit mod 10) so the user can
// pick exact coordinates when editing a tile.
void displayMapPreview(const DungeonMap& m) {
    cout << "\n  Map: " << BOLD << m.name << RESET << " (" << m.rows << "x" << m.cols << ")\n     ";
    for (int c = 0; c < m.cols; c++) cout << c % 10;
    cout << endl;
    for (int r = 0; r < m.rows; r++) {
        cout << "  " << setw(2) << r << " ";
        for (int c = 0; c < m.cols; c++) {
            char t = m.grid[r][c];
            string color = RESET;
            if (t == WALL) color = GREY;
            else if (t == TRAP) color = RED;
            else if (t == GOLD) color = YELLOW;
            else if (t == POTION) color = GREEN;
            else if (t == MONSTER) color = MAGENTA;
            else if (t == START || t == EXIT) color = CYAN;
            cout << color << t << RESET;
        }
        cout << endl;
    }
}

int linearSearchMapByName(const vector<DungeonMap>& maps, const string& name, int startIndex) {
    string target = toLowerText(name);
    for (int i = startIndex; i < (int)maps.size(); i++)
        if (toLowerText(maps[i].name).find(target) != string::npos) return i;
    return -1;
}

// STUDY NOTE - safe editing: copyGrid makes a backup, we apply the change, then validate. If the map would
// become unplayable we free the edited grid and restore the backup (undo). Placing S or E moves the old one.
void editMapTiles(DungeonMap& m, const vector<DungeonMap>& allMaps) {
    bool again = true;
    while (again) {
        displayMapPreview(m);
        int r = getValidInt("  Row to edit: ", 0, m.rows - 1);
        int c = getValidInt("  Column to edit: ", 0, m.cols - 1);
        char tile = getValidString("  New tile (# . S E T G P M): ")[0];
        if (tile >= 'a' && tile <= 'z') tile = tile - 32;
        if (!isValidTile(tile)) {
            cout << RED << "  '" << tile << "' is not a valid tile." << RESET << endl;
        } else {
            char** backup = copyGrid(m.grid, m.rows, m.cols);
            if (tile == START || tile == EXIT)      // only one S / E allowed: move the old one
                for (int i = 0; i < m.rows; i++)
                    for (int j = 0; j < m.cols; j++)
                        if (m.grid[i][j] == tile) m.grid[i][j] = FLOOR;
            m.grid[r][c] = tile;
            string reason;
            if (validateMapPlayable(m, reason)) {
                freeGrid(backup, m.rows);
                if (saveMaps(allMaps)) cout << GREEN << "  Tile changed and saved." << RESET << endl;
            } else {
                freeGrid(m.grid, m.rows);
                m.grid = backup;
                cout << RED << "  Change rejected: " << reason << RESET << endl;
            }
        }
        again = getYesNo("  Edit another tile?");
    }
}

void listMapNames(const vector<DungeonMap>& maps) {
    for (int i = 0; i < (int)maps.size(); i++) cout << "  " << i + 1 << ". " << maps[i].name << endl;
}

void mapStudioMenu(vector<DungeonMap>& maps) {
    bool back = false;
    while (!back) {
        cout << "\n" << BOLD << "  ===== MAP STUDIO =====" << RESET << "\n  1. List maps\n  2. Create map\n"
             << "  3. Edit tile\n  4. Search by name\n  5. Delete map\n  6. Back\n";
        int choice = getValidInt("  Choice: ", 1, 6);
        if (choice == 1) {
            for (int i = 0; i < (int)maps.size(); i++) {
                string reason;
                bool ok = validateMapPlayable(maps[i], reason);
                cout << "  " << i + 1 << ". " << left << setw(20) << maps[i].name << maps[i].rows << "x" << maps[i].cols
                     << "  " << (ok ? GREEN + "playable" : RED + reason) << RESET << endl;
            }
            int pick = getValidInt("  Map number to preview (0 = none): ", 0, (int)maps.size());
            if (pick != 0) displayMapPreview(maps[pick - 1]);
        } else if (choice == 2) {
            string name = getValidString("  New map name: ");
            int found = linearSearchMapByName(maps, name, 0);
            if (found != -1 && toLowerText(maps[found].name) == toLowerText(name)) {
                cout << RED << "  A map with that name already exists." << RESET << endl;
                continue;
            }
            int rows = getValidInt("  Rows (5-20): ", 5, 20), cols = getValidInt("  Columns (5-40): ", 5, 40);
            DungeonMap m = { name, rows, cols, allocateGrid(rows, cols) };
            for (int r = 0; r < rows; r++)
                for (int c = 0; c < cols; c++)
                    if (r == 0 || c == 0 || r == rows - 1 || c == cols - 1) m.grid[r][c] = WALL;
            m.grid[1][1] = START;
            m.grid[rows - 2][cols - 2] = EXIT;
            maps.push_back(m);
            if (saveMaps(maps)) cout << GREEN << "  Map created and saved." << RESET << endl;
            if (getYesNo("  Edit its tiles now?")) editMapTiles(maps[maps.size() - 1], maps);
        } else if (choice == 3) {
            listMapNames(maps);
            int pick = getValidInt("  Map number (0 = cancel): ", 0, (int)maps.size());
            if (pick != 0) editMapTiles(maps[pick - 1], maps);
        } else if (choice == 4) {
            string name = getValidString("  Map name (or part of it): ");
            int idx = linearSearchMapByName(maps, name, 0);
            if (idx == -1) cout << YELLOW << "  No map found." << RESET << endl;
            for (; idx != -1; idx = linearSearchMapByName(maps, name, idx + 1)) displayMapPreview(maps[idx]);
        } else if (choice == 5) {
            if (maps.size() <= 1) { cout << RED << "  Cannot delete the last map." << RESET << endl; continue; }
            listMapNames(maps);
            int pick = getValidInt("  Map number to delete (0 = cancel): ", 0, (int)maps.size());
            if (pick != 0 && getYesNo("  Delete " + maps[pick - 1].name + "?")) {
                freeGrid(maps[pick - 1].grid, maps[pick - 1].rows);
                maps.erase(maps.begin() + (pick - 1));
                if (saveMaps(maps)) cout << GREEN << "  Map deleted and saved." << RESET << endl;
            }
        } else back = true;
    }
}

// ============================================================================
//  SECTION 1 (PART B) : AALIYAN AMJAD (2603005)
//  Combat, game screen, gameplay loop, how-to-play and main menu
// ============================================================================
// STUDY NOTE - FUNCTION OVERLOADING: two functions share the name performAttack but have different parameter
// lists. The compiler picks by the arguments:  performAttack(hero, m)  -> normal attack,
// performAttack(hero, m, 6) -> heavy attack. PASS BY REFERENCE (&): the function works on the ORIGINAL monster,
// so m.hp -= damage really lowers the caller's monster. Without & it would damage a throw-away copy.
int performAttack(Hero& hero, Monster& m) {
    int damage = hero.attack + rand() % 6;
    m.hp -= damage;
    return damage;
}

// STUDY NOTE - the heavy version: 35% chance to miss (returns 0) but adds heavyBonus damage when it lands.
int performAttack(Hero& hero, Monster& m, int heavyBonus) {
    if (rand() % 100 < 35) return 0;              // heavy swing can miss
    int damage = hero.attack + heavyBonus + rand() % 6;
    m.hp -= damage;
    return damage;
}

void drinkPotion(Hero& hero) {
    hero.potions--;
    hero.hp += 30;
    if (hero.hp > hero.maxHp) hero.hp = hero.maxHp;
}

// returns 1 = hero won, 0 = hero died, 2 = hero fled
// STUDY NOTE - turn-based fight loop. Hero acts, then the monster hits back, until someone reaches 0 HP.
// Return codes: 1 won, 0 died, 2 fled. The hero is passed by reference so HP/gold changes stay after the fight.
int runCombat(Hero& hero, Monster& m) {
    cout << "\n  " << MAGENTA << BOLD << m.name << " blocks your path!" << RESET
         << " (HP " << m.hp << ", ATK " << m.attack << ")" << endl;
    while (hero.hp > 0 && m.hp > 0) {
        cout << "\n  " << hero.name << " HP " << hero.hp << "/" << hero.maxHp << "   |   " << m.name << " HP " << m.hp
             << "\n  1. Attack  2. Heavy attack (may miss)  3. Potion (" << hero.potions << ")  4. Flee\n";
        int choice = getValidInt("  Action: ", 1, 4), damage = 0;
        if (choice == 1) {
            damage = performAttack(hero, m);
            cout << "  You strike for " << GREEN << damage << RESET << " damage." << endl;
        } else if (choice == 2) {
            damage = performAttack(hero, m, 6);
            if (damage == 0) cout << "  " << YELLOW << "Your heavy swing misses!" << RESET << endl;
            else cout << "  Heavy blow lands for " << GREEN << damage << RESET << " damage!" << endl;
        } else if (choice == 3) {
            if (hero.potions <= 0) { cout << "  " << YELLOW << "No potions left." << RESET << endl; continue; }
            drinkPotion(hero);
            cout << "  You drink a potion (+30 HP)." << endl;
        } else if (rand() % 100 < 50) {
            cout << "  " << YELLOW << "You escape back the way you came." << RESET << endl;
            return 2;
        } else cout << "  " << RED << "You fail to flee!" << RESET << endl;
        hero.turns++;
        if (m.hp <= 0) break;
        int hit = m.attack - rand() % 3;
        if (hit < 1) hit = 1;
        hero.hp -= hit;
        cout << "  " << m.name << " hits you for " << RED << hit << RESET << "." << endl;
    }
    if (hero.hp <= 0) return 0;
    hero.gold += m.reward;
    hero.kills++;
    cout << "\n  " << GREEN << m.name << " is defeated! +" << m.reward << " gold." << RESET << endl;
    return 1;
}

// STUDY NOTE - maps a tile character to its colour code so each tile type has its own colour.
string tileColor(char t) {
    if (t == WALL) return GREY;
    if (t == TRAP) return RED;
    if (t == GOLD) return YELLOW;
    if (t == POTION) return GREEN;
    if (t == MONSTER) return MAGENTA;
    if (t == START) return BLUE;
    if (t == EXIT) return CYAN + BOLD;
    return RESET;
}

// STUDY NOTE - redraws the whole screen each move. "\033[2J\033[H" = clear screen + move cursor to top-left.
// Then: the grid (hero drawn as '@' on top of the tile), a 20-slot HP bar, stats line, controls, and a message.
// Parameters are 'const &' = passed without copying and the function promises not to change them.
void drawGameScreen(const DungeonMap& map, const Hero& hero, Difficulty diff, const string& message) {
    cout << "\033[2J\033[H" << BOLD << "  DUNGEON CRAWLER" << RESET << "  -  " << map.name
         << "  [" << difficultyName(diff) << "]\n\n";
    for (int r = 0; r < map.rows; r++) {
        cout << "  ";
        for (int c = 0; c < map.cols; c++) {
            if (r == hero.row && c == hero.col) cout << YELLOW << BOLD << '@' << RESET << ' ';
            else cout << tileColor(map.grid[r][c]) << map.grid[r][c] << RESET << ' ';
        }
        cout << endl;
    }
    int percent = hero.hp * 100 / hero.maxHp, filled = hero.hp * 20 / hero.maxHp;
    if (filled < 0) filled = 0;
    cout << "\n  HP [" << (percent <= 25 ? RED : (percent <= 50 ? YELLOW : GREEN));
    for (int i = 0; i < 20; i++) cout << (i < filled ? '#' : '-');
    cout << RESET << "] " << hero.hp << "/" << hero.maxHp << "\n  Gold " << YELLOW << hero.gold << RESET
         << "   Potions " << hero.potions << "   Kills " << hero.kills << "   Turns " << hero.turns << "\n"
         << GREY << "  Move W/A/S/D   Drink potion H   Quit Q" << RESET << "\n\n  " << message << endl;
}

// STUDY NOTE - main gameplay. Steps: pick map -> validate -> pick difficulty -> make the Hero -> COPY the map
// grid (so picked-up gold does not change the saved map) -> loop reading keys -> react to the tile we step on:
// T = trap damage, G = gold, P = potion, M = fight a random monster from the bestiary (scaled by difficulty),
// E = win. On finish: free the copy, save the score to scores.txt.
void playGame(vector<DungeonMap>& maps, vector<Monster>& monsters, vector<ScoreRecord>& scores) {
    cout << "\n" << BOLD << "  ===== CHOOSE YOUR DUNGEON =====" << RESET << endl;
    listMapNames(maps);
    int pick = getValidInt("  Map number: ", 1, (int)maps.size()) - 1;
    string reason;
    if (!validateMapPlayable(maps[pick], reason)) {
        cout << RED << "  This map is not playable: " << reason << RESET << endl;
        return;
    }
    cout << "  1. Easy   2. Medium   3. Hard\n";
    Difficulty diff = (Difficulty)getValidInt("  Difficulty: ", 1, 3);
    Hero hero = { getValidString("  Hero name: "), 0, 0, 14, 0, 0, 0, 1, 1, 1 };
    hero.maxHp = (diff == EASY) ? 120 : (diff == MEDIUM) ? 100 : 80;
    hero.hp = hero.maxHp;

    DungeonMap play = { maps[pick].name, maps[pick].rows, maps[pick].cols, NULL };
    play.grid = copyGrid(maps[pick].grid, play.rows, play.cols);   // play on a COPY, original map stays safe
    for (int r = 0; r < play.rows; r++)
        for (int c = 0; c < play.cols; c++)
            if (play.grid[r][c] == START) { hero.row = r; hero.col = c; }

    string message = "Find the exit (E) alive!", result = "Quit";
    bool running = true;
    while (running) {
        drawGameScreen(play, hero, diff, message);
        // STUDY NOTE - _getch() waits for ONE key and returns it immediately (no Enter, nothing echoed). That makes
        // real-time WASD movement possible. Lower-case letters are converted to upper case by subtracting 32 (ASCII).
        char key = (char)_getch();
        if (key >= 'a' && key <= 'z') key = key - 32;
        int nr = hero.row, nc = hero.col;
        if (key == 'W') nr--;
        else if (key == 'S') nr++;
        else if (key == 'A') nc--;
        else if (key == 'D') nc++;
        else if (key == 'H') {
            if (hero.potions > 0 && hero.hp < hero.maxHp) { drinkPotion(hero); message = "You drink a potion (+30 HP)."; }
            else message = "No potion to drink (or HP already full).";
            continue;
        } else if (key == 'Q') {
            if (getYesNo("  Quit this run?")) running = false;
            message = "";
            continue;
        } else { message = "Use W/A/S/D to move."; continue; }
        if (nr < 0 || nr >= play.rows || nc < 0 || nc >= play.cols || play.grid[nr][nc] == WALL) {
            message = "A wall blocks the way.";
            continue;
        }
        int oldRow = hero.row, oldCol = hero.col;
        hero.row = nr;
        hero.col = nc;
        hero.turns++;
        message = "";
        char tile = play.grid[nr][nc];
        if (tile == TRAP) {
            int damage = 6 + (int)diff * 4;
            hero.hp -= damage;
            message = "A trap springs! You lose " + to_string(damage) + " HP.";
        } else if (tile == GOLD) {
            hero.gold += 10 + rand() % 16;
            play.grid[nr][nc] = FLOOR;
            message = "You pick up gold!";
        } else if (tile == POTION) {
            hero.potions++;
            play.grid[nr][nc] = FLOOR;
            message = "You found a healing potion!";
        } else if (tile == MONSTER) {
            Monster m = makeMonster(0, "Stray Rat", 15, 4, 5);
            if (!monsters.empty()) m = monsters[rand() % monsters.size()];
            int scale = 100 + ((int)diff - 1) * 30;       // harder levels = stronger monsters
            m.hp = m.hp * scale / 100;
            m.attack = m.attack * scale / 100;
            int outcome = runCombat(hero, m);
            if (outcome == 1) { play.grid[nr][nc] = FLOOR; message = "Monster slain."; }
            else if (outcome == 2) { hero.row = oldRow; hero.col = oldCol; message = "You retreated."; }
            cout << "\n  Press any key to continue...";
            _getch();
        } else if (tile == EXIT) {
            result = "Escaped";
            running = false;
        }
        if (hero.hp <= 0) { result = "Fallen"; running = false; }
    }
    drawGameScreen(play, hero, diff, "");
    if (result == "Escaped") cout << GREEN << BOLD << "\n  VICTORY! You escaped with " << hero.gold << " gold." << RESET << endl;
    else if (result == "Fallen") cout << RED << BOLD << "\n  YOU DIED in the dungeon." << RESET << endl;
    else cout << YELLOW << "\n  You left the dungeon." << RESET << endl;
    freeGrid(play.grid, play.rows);
    scores.push_back(makeScore(hero.name, hero.gold, hero.turns, (int)diff, result));
    if (saveScores(scores)) cout << GREY << "  Score saved to the Hall of Fame." << RESET << endl;
    cout << "  Press any key to return to the menu...";
    _getch();
    cout << endl;
}

// STUDY NOTE - just prints help text; shows the same colours the game uses.
void showHowToPlay() {
    cout << "\n" << BOLD << "  ===== HOW TO PLAY =====" << RESET << "\n  Reach the exit E alive with as much gold as you can.\n\n"
         << "  Controls : W A S D = move, H = drink potion, Q = quit run\n"
         << "  Combat   : Attack, Heavy attack (bigger hit, can miss), Potion, Flee\n"
         << "  Levels   : Easy / Medium / Hard (tougher monsters, less HP, nastier traps)\n\n"
         << "  " << GREY << "#" << RESET << " wall      " << BLUE << "S" << RESET << " start     " << CYAN << "E" << RESET << " exit\n"
         << "  " << RED << "T" << RESET << " trap      " << YELLOW << "G" << RESET << " gold      " << GREEN << "P" << RESET
         << " potion    " << MAGENTA << "M" << RESET << " monster\n  " << YELLOW << "@" << RESET << " you\n";
}

// STUDY NOTE - program flow: seed random numbers (srand with the clock) -> enable colours -> load or create data
// -> menu loop until Exit -> free every dynamically allocated grid -> end. The vectors are passed by reference
// to each menu so they all work on the same data.
int main() {
    srand((unsigned int)time(NULL));
    enableAnsiColors();
    vector<Monster> monsters;
    vector<DungeonMap> maps;
    vector<ScoreRecord> scores;
    initDefaultData(monsters, maps, scores);
    bool running = true;
    while (running) {
        cout << "\n" << BOLD << "  ======= DUNGEON CRAWLER =======" << RESET << "\n  1. Play game\n  2. Map Studio\n"
             << "  3. Bestiary\n  4. Hall of Fame\n  5. How to play\n  6. Exit\n";
        int choice = getValidInt("  Choice: ", 1, 6);
        if (choice == 1) playGame(maps, monsters, scores);
        else if (choice == 2) mapStudioMenu(maps);
        else if (choice == 3) bestiaryMenu(monsters);
        else if (choice == 4) hallOfFameMenu(scores);
        else if (choice == 5) showHowToPlay();
        else running = false;
    }
    freeAllMaps(maps);
    cout << "\n  Thanks for playing. Goodbye!" << endl;
    return 0;
}
