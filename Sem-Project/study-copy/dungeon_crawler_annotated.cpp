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
// STUDY NOTE - libraries: <iostream> cin/cout, <fstream> read/write .txt files, <string>, <vector> (resizable array),
// <iomanip> setw()/left for aligned tables, <cstdlib> rand()/atoi()/exit(), <ctime> time() to seed rand(),
// <conio.h> _getch() = read ONE key instantly (no Enter) for real-time WASD. No OOP: only structs + plain functions.
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <conio.h>
// <windows.h> is used for ONE thing: switching on ANSI colour support in the console (enableAnsiColors).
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
// An enum gives readable names to values. Here each name IS the map character, e.g. WALL is '#'.
enum TileType
{
    WALL = '#',
    FLOOR = '.',
    START = 'S',
    EXIT = 'E',
    TRAP = 'T',
    GOLD = 'G',
    POTION = 'P',
    MONSTER = 'M'
};

// Difficulty numbers match the menu choice, so (Difficulty)2 means MEDIUM.
enum Difficulty
{
    EASY = 1,
    MEDIUM = 2,
    HARD = 3
};

// A struct bundles related variables into one new type. No functions inside = no OOP.
struct Hero
{
    string name;
    int hp;
    int maxHp;
    int attack;
    int gold;
    int turns;
    int kills;
    int potions;
    int row;
    int col;
};

struct Monster
{
    int id;
    string name;
    int hp;
    int attack;
    int reward;
};

// char** = pointer to pointers: a 2D array whose size is chosen at run time (grid[row][col]).
struct DungeonMap
{
    string name;
    int rows;
    int cols;
    char** grid;
};

struct ScoreRecord
{
    string name;
    int gold;
    int turns;
    int difficulty;
    string result;
};

// ANSI colour codes: printing one of these changes the colour of the text printed after it.
const string RESET = "\033[0m";
const string BOLD = "\033[1m";
const string GREY = "\033[90m";
const string RED = "\033[91m";
const string GREEN = "\033[92m";
const string YELLOW = "\033[93m";
const string BLUE = "\033[94m";
const string MAGENTA = "\033[95m";
const string CYAN = "\033[96m";

// Windows consoles need a switch turned on before they understand the colour codes above.
void enableAnsiColors()
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(console, &mode);
    SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}

// removes spaces, tabs and '\r' from both ends of a string
// Walk 'start' forward and 'end' backward past spaces/tabs/'\r', then cut out what is left.
string trimText(string text)
{
    int start = 0;
    int end = (int)text.length() - 1;

    while (start <= end && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r'))
    {
        start++;
    }
    while (end >= start && (text[end] == ' ' || text[end] == '\t' || text[end] == '\r'))
    {
        end--;
    }
    return text.substr(start, end - start + 1);
}

// Capital letters are 32 below small letters in ASCII, so +32 makes a letter lowercase.
string toLowerText(string text)
{
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] >= 'A' && text[i] <= 'Z')
        {
            text[i] = text[i] + 32;
        }
    }
    return text;
}

// shows the prompt and reads one whole line (stops the program if input ends)
// We read whole lines with getline (not cin >>) so wrong input never breaks cin.
string readLine(string prompt)
{
    string line;
    cout << prompt;
    if (!getline(cin, line))
    {
        cout << "\nInput closed. Exiting.\n";
        exit(0);
    }
    return trimText(line);
}

// true if the text is an optional '-' followed by 1 to 9 digits
// Checks the text character by character: optional minus sign, then only digits 0-9.
bool isWholeNumber(string text)
{
    int start = 0;
    if (text.length() > 0 && text[0] == '-')
    {
        start = 1;
    }
    int digits = (int)text.length() - start;
    if (digits < 1 || digits > 9)
    {
        return false;
    }
    for (int i = start; i < (int)text.length(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            return false;
        }
    }
    return true;
}

// keeps asking until the user types a whole number between minVal and maxVal
// Input validation loop: repeats until the number is valid AND inside the range.
int getValidInt(string prompt, int minVal, int maxVal)
{
    while (true)
    {
        string line = readLine(prompt);
        if (!isWholeNumber(line))
        {
            cout << RED << "  Invalid input. Enter a whole number." << RESET << endl;
        }
        else
        {
            int value = atoi(line.c_str());
            if (value >= minVal && value <= maxVal)
            {
                return value;
            }
            cout << RED << "  Number must be between " << minVal << " and " << maxVal << "." << RESET << endl;
        }
    }
}

// keeps asking until the text is not empty, at most 40 characters and has no '|'
// Rejects empty text, text longer than 40 characters and the '|' character (used in our files).
string getValidString(string prompt)
{
    while (true)
    {
        string line = readLine(prompt);
        if (line.empty())
        {
            cout << RED << "  Input cannot be empty." << RESET << endl;
        }
        else if (line.length() > 40)
        {
            cout << RED << "  Maximum 40 characters." << RESET << endl;
        }
        else if (line.find('|') != string::npos)
        {
            cout << RED << "  The '|' character is not allowed." << RESET << endl;
        }
        else
        {
            return line;
        }
    }
}

// Only 'y'/'Y' or 'n'/'N' are accepted; anything else asks again.
bool getYesNo(string prompt)
{
    while (true)
    {
        string line = readLine(prompt + " (y/n): ");
        if (line == "y" || line == "Y")
        {
            return true;
        }
        if (line == "n" || line == "N")
        {
            return false;
        }
        cout << RED << "  Please type y or n." << RESET << endl;
    }
}

// builds a rows x cols grid with new[]; every tile starts as floor
// Step 1: new char*[rows] makes the row pointers. Step 2: new char[cols] makes every row.
char** allocateGrid(int rows, int cols)
{
    char** grid = new char*[rows];
    for (int r = 0; r < rows; r++)
    {
        grid[r] = new char[cols];
        for (int c = 0; c < cols; c++)
        {
            grid[r][c] = FLOOR;
        }
    }
    return grid;
}

// deep copy: a brand new grid that holds the same tiles
// Copies the TILES, not just the pointer, so changing the copy never changes the original.
char** copyGrid(char** source, int rows, int cols)
{
    char** copy = allocateGrid(rows, cols);
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            copy[r][c] = source[r][c];
        }
    }
    return copy;
}

// frees every row first, then the array of row pointers
// Every new[] needs a delete[]. Free the rows first, then the array of row pointers.
void freeGrid(char** grid, int rows)
{
    for (int r = 0; r < rows; r++)
    {
        delete[] grid[r];
    }
    delete[] grid;
}

// Frees the grid memory of every map in the vector, then empties the vector.
void freeAllMaps(vector<DungeonMap>& maps)
{
    for (int i = 0; i < (int)maps.size(); i++)
    {
        freeGrid(maps[i].grid, maps[i].rows);
    }
    maps.clear();
}

string difficultyName(Difficulty level)
{
    if (level == EASY)
    {
        return "Easy";
    }
    if (level == MEDIUM)
    {
        return "Medium";
    }
    return "Hard";
}

// ============================================================================
//  SECTION 2 : HADIA EMAN (2603007)
//  File handling: maps.txt, monsters.txt, scores.txt + default data
// ============================================================================

// splits a line like "1|Crazy Dave|20|4|8" at every '|' into parts[]
// returns false if the line does not have exactly 'needed' parts
// Splits a line at each '|' into parts[]. Any wrong number of parts means a damaged line.
bool splitLine(string line, string parts[], int needed)
{
    int partNumber = 0;
    parts[0] = "";
    for (int i = 0; i < (int)line.length(); i++)
    {
        if (line[i] == '|')
        {
            partNumber++;
            if (partNumber >= needed)
            {
                return false;
            }
            parts[partNumber] = "";
        }
        else
        {
            parts[partNumber] = parts[partNumber] + line[i];
        }
    }
    return partNumber == needed - 1;
}

// File reading: open with ifstream, check is_open(), read each line with getline, split it, convert with atoi.
bool loadMonsters(vector<Monster>& monsters)
{
    ifstream file("monsters.txt");
    if (!file.is_open())
    {
        return false;
    }
    monsters.clear();

    string line;
    string parts[5];
    while (getline(file, line))
    {
        if (splitLine(trimText(line), parts, 5))
        {
            Monster m;
            m.id = atoi(parts[0].c_str());
            m.name = parts[1];
            m.hp = atoi(parts[2].c_str());
            m.attack = atoi(parts[3].c_str());
            m.reward = atoi(parts[4].c_str());
            monsters.push_back(m);
        }
    }
    file.close();
    return !monsters.empty();
}

// File writing: ofstream rewrites the whole file. Fields are separated with '|'.
bool saveMonsters(const vector<Monster>& monsters)
{
    ofstream file("monsters.txt");
    if (!file.is_open())
    {
        cout << RED << "  Error: cannot write monsters.txt" << RESET << endl;
        return false;
    }
    for (int i = 0; i < (int)monsters.size(); i++)
    {
        file << monsters[i].id << "|";
        file << monsters[i].name << "|";
        file << monsters[i].hp << "|";
        file << monsters[i].attack << "|";
        file << monsters[i].reward << "\n";
    }
    file.close();
    return true;
}

bool loadScores(vector<ScoreRecord>& scores)
{
    ifstream file("scores.txt");
    if (!file.is_open())
    {
        return false;
    }
    scores.clear();

    string line;
    string parts[5];
    while (getline(file, line))
    {
        if (splitLine(trimText(line), parts, 5))
        {
            ScoreRecord s;
            s.name = parts[0];
            s.gold = atoi(parts[1].c_str());
            s.turns = atoi(parts[2].c_str());
            s.difficulty = atoi(parts[3].c_str());
            s.result = parts[4];
            scores.push_back(s);
        }
    }
    file.close();
    return !scores.empty();
}

bool saveScores(const vector<ScoreRecord>& scores)
{
    ofstream file("scores.txt");
    if (!file.is_open())
    {
        cout << RED << "  Error: cannot write scores.txt" << RESET << endl;
        return false;
    }
    for (int i = 0; i < (int)scores.size(); i++)
    {
        file << scores[i].name << "|";
        file << scores[i].gold << "|";
        file << scores[i].turns << "|";
        file << scores[i].difficulty << "|";
        file << scores[i].result << "\n";
    }
    file.close();
    return true;
}

// maps.txt layout: name line, "rows cols" line, then one line per grid row
// Map file format: name line, "rows cols" line, then one text line per row. Bad data stops loading safely.
bool loadMaps(vector<DungeonMap>& maps)
{
    ifstream file("maps.txt");
    if (!file.is_open())
    {
        return false;
    }
    freeAllMaps(maps);

    string name;
    while (getline(file, name))
    {
        name = trimText(name);
        if (name.empty())
        {
            continue;
        }

        int rows = 0;
        int cols = 0;
        if (!(file >> rows >> cols))
        {
            break;
        }
        file.ignore(1000, '\n');
        if (rows < 3 || rows > 30 || cols < 3 || cols > 60)
        {
            break;
        }

        DungeonMap m;
        m.name = name;
        m.rows = rows;
        m.cols = cols;
        m.grid = allocateGrid(rows, cols);

        bool good = true;
        for (int r = 0; r < rows && good; r++)
        {
            string rowText;
            if (!getline(file, rowText))
            {
                good = false;
            }
            else
            {
                rowText = trimText(rowText);
                if ((int)rowText.length() != cols)
                {
                    good = false;
                }
                else
                {
                    for (int c = 0; c < cols; c++)
                    {
                        m.grid[r][c] = rowText[c];
                    }
                }
            }
        }
        if (!good)
        {
            freeGrid(m.grid, rows);
            break;
        }
        maps.push_back(m);
    }
    file.close();
    return !maps.empty();
}

bool saveMaps(const vector<DungeonMap>& maps)
{
    ofstream file("maps.txt");
    if (!file.is_open())
    {
        cout << RED << "  Error: cannot write maps.txt" << RESET << endl;
        return false;
    }
    for (int i = 0; i < (int)maps.size(); i++)
    {
        file << maps[i].name << "\n";
        file << maps[i].rows << " " << maps[i].cols << "\n";
        for (int r = 0; r < maps[i].rows; r++)
        {
            for (int c = 0; c < maps[i].cols; c++)
            {
                file << maps[i].grid[r][c];
            }
            file << "\n";
        }
    }
    file.close();
    return true;
}

Monster makeMonster(int id, string name, int hp, int attack, int reward)
{
    Monster m;
    m.id = id;
    m.name = name;
    m.hp = hp;
    m.attack = attack;
    m.reward = reward;
    return m;
}

ScoreRecord makeScore(string name, int gold, int turns, int difficulty, string result)
{
    ScoreRecord s;
    s.name = name;
    s.gold = gold;
    s.turns = turns;
    s.difficulty = difficulty;
    s.result = result;
    return s;
}

// turns an array of text rows into a DungeonMap
// Builds a DungeonMap from an array of text rows (used only for the default maps).
DungeonMap makeMapFromRows(string name, string rowText[], int rowCount)
{
    DungeonMap m;
    m.name = name;
    m.rows = rowCount;
    m.cols = (int)rowText[0].length();
    m.grid = allocateGrid(m.rows, m.cols);
    for (int r = 0; r < m.rows; r++)
    {
        for (int c = 0; c < m.cols; c++)
        {
            m.grid[r][c] = rowText[r][c];
        }
    }
    return m;
}

// loads the three files; a default is created ONLY if its file is missing/empty
// Defaults are used ONLY when a file is missing or empty; otherwise the user's own files are loaded.
void initDefaultData(vector<Monster>& monsters, vector<DungeonMap>& maps, vector<ScoreRecord>& scores)
{
    if (!loadMonsters(monsters))
    {
        monsters.clear();
        monsters.push_back(makeMonster(1, "Crazy Dave", 20, 4, 8));
        monsters.push_back(makeMonster(2, "Humpty Dumpty", 30, 6, 12));
        monsters.push_back(makeMonster(3, "Frieza", 40, 8, 15));
        monsters.push_back(makeMonster(4, "Chainsaw Devil", 60, 10, 25));
        monsters.push_back(makeMonster(5, "Fear-of-Repeating-Semester", 70, 12, 40));
        saveMonsters(monsters);
        cout << GREY << "  [monsters.txt missing - default bestiary created]" << RESET << endl;
    }

    if (!loadScores(scores))
    {
        scores.clear();
        scores.push_back(makeScore("Aaliyan", 95, 64, 1, "Escaped"));
        scores.push_back(makeScore("Pirthvi", 30, 35, 3, "Fallen"));
        scores.push_back(makeScore("Yamna", 82, 43, 3, "Escaped"));
        scores.push_back(makeScore("Hadia", 60, 48, 2, "Fallen"));
        scores.push_back(makeScore("test", 73, 104, 1, "Escaped"));
        saveScores(scores);
        cout << GREY << "  [scores.txt missing - sample scores created]" << RESET << endl;
    }

    if (!loadMaps(maps))
    {
        freeAllMaps(maps);
        string map1[10] = {
            "####################",
            "#S...G.#....T....P.#",
            "#.####.#.######.##.#",
            "#.#....#......#.#..#",
            "#.#.##.######.#.#.##",
            "#...#G........#.#..#",
            "###.####.#.#.##.#T.#",
            "#...T..#.#.#....#..#",
            "#.M.##...#.####.G.E#",
            "####################"
        };
        string map2[9] = {
            "######################",
            "#S...M....T.....G..P.#",
            "###################.##",
            "#..G...M....T......G.#",
            "#.####################",
            "#P..M....G....T.....M#",
            "###################.##",
            "#....T....M.....G..E.#",
            "######################"
        };
        string map3[8] = {
            "##########################",
            "#S..#....T....#.G....M...#",
            "#......M......T......G...#",
            "###.####.####.####.#######",
            "#...P...G...T...M...T....#",
            "#####.#####.#####.########",
            "#..M....T....G....M.....E#",
            "##########################"
        };
        maps.push_back(makeMapFromRows("PF (Prisoner's Farmland) Lab", map1, 10));
        maps.push_back(makeMapFromRows("Munchies' Sitting", map2, 9));
        maps.push_back(makeMapFromRows("FAST ka Classroom", map3, 8));
        saveMaps(maps);
        cout << GREY << "  [maps.txt missing - 3 default maps created]" << RESET << endl;
    }
}

// ============================================================================
//  SECTION 3 : PIRTHVI RAJ (2603013)
//  Hand-written sorting and searching, Bestiary and Hall of Fame menus
// ============================================================================
// One number to compare monsters: HP plus 4 times attack.
int monsterStrength(const Monster& m)
{
    return m.hp + m.attack * 4;
}

// bubble sort: smallest ID first
// BUBBLE SORT: compare neighbours and swap if wrong; the biggest ID 'bubbles' to the end each pass.
// 'swapped' lets us stop early when a full pass makes no swap.
void bubbleSortMonstersById(vector<Monster>& list)
{
    int n = (int)list.size();
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (list[j].id > list[j + 1].id)
            {
                Monster temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped)
        {
            break;
        }
    }
}

// insertion sort: weakest monster first
// INSERTION SORT: take the next item and slide it left into its place, like sorting playing cards.
void insertionSortMonstersByStrength(vector<Monster>& list)
{
    for (int i = 1; i < (int)list.size(); i++)
    {
        Monster key = list[i];
        int j = i - 1;
        while (j >= 0 && monsterStrength(list[j]) > monsterStrength(key))
        {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}

// binary search: the list MUST already be sorted by ID; returns index or -1
// BINARY SEARCH: check the middle, then throw away half. REQUIRES the list to be sorted by ID first.
int binarySearchMonsterById(const vector<Monster>& list, int id)
{
    int low = 0;
    int high = (int)list.size() - 1;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        if (list[mid].id == id)
        {
            return mid;
        }
        if (list[mid].id < id)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return -1;
}

// bubble sort: highest gold first
// Same bubble sort idea, but the comparison is reversed so the HIGHEST gold comes first.
void bubbleSortScoresByGold(vector<ScoreRecord>& list)
{
    int n = (int)list.size();
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (list[j].gold < list[j + 1].gold)
            {
                ScoreRecord temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped)
        {
            break;
        }
    }
}

// insertion sort: fewest turns first
// Same insertion sort idea on turns: fewest turns comes first.
void insertionSortScoresByTurns(vector<ScoreRecord>& list)
{
    for (int i = 1; i < (int)list.size(); i++)
    {
        ScoreRecord key = list[i];
        int j = i - 1;
        while (j >= 0 && list[j].turns > key.turns)
        {
            list[j + 1] = list[j];
            j--;
        }
        list[j + 1] = key;
    }
}

// linear search: first score at or after startIndex whose name contains the text
// LINEAR SEARCH: check every item in order. Needed here because names are not sorted.
int linearSearchScoresByName(const vector<ScoreRecord>& list, string name, int startIndex)
{
    string target = toLowerText(name);
    for (int i = startIndex; i < (int)list.size(); i++)
    {
        if (toLowerText(list[i].name).find(target) != string::npos)
        {
            return i;
        }
    }
    return -1;
}

// setw(n) reserves n characters; setw(28) for the name fits 'Fear-of-Repeating-Semester'.
void printMonsterTable(const vector<Monster>& list)
{
    cout << "\n  " << left;
    cout << setw(6) << "ID";
    cout << setw(28) << "Name";
    cout << setw(7) << "HP";
    cout << setw(8) << "Attack";
    cout << setw(8) << "Reward";
    cout << "Strength" << endl;
    cout << "  " << string(65, '-') << endl;

    for (int i = 0; i < (int)list.size(); i++)
    {
        cout << "  " << left;
        cout << setw(6) << list[i].id;
        cout << setw(28) << list[i].name;
        cout << setw(7) << list[i].hp;
        cout << setw(8) << list[i].attack;
        cout << setw(8) << list[i].reward;
        cout << monsterStrength(list[i]) << endl;
    }
}

void printScoreTable(const vector<ScoreRecord>& list)
{
    cout << "\n  " << left;
    cout << setw(4) << "#";
    cout << setw(16) << "Player";
    cout << setw(7) << "Gold";
    cout << setw(8) << "Turns";
    cout << setw(10) << "Level";
    cout << "Result" << endl;
    cout << "  " << string(55, '-') << endl;

    for (int i = 0; i < (int)list.size(); i++)
    {
        cout << "  " << left;
        cout << setw(4) << i + 1;
        cout << setw(16) << list[i].name;
        cout << setw(7) << list[i].gold;
        cout << setw(8) << list[i].turns;
        cout << setw(10) << difficultyName((Difficulty)list[i].difficulty);
        cout << list[i].result << endl;
    }
}

// Sorts first because binarySearchMonsterById needs a sorted list (duplicate-ID check).
void addMonster(vector<Monster>& monsters)
{
    int id = getValidInt("  New monster ID (1-9999): ", 1, 9999);
    bubbleSortMonstersById(monsters);
    if (binarySearchMonsterById(monsters, id) != -1)
    {
        cout << RED << "  A monster with ID " << id << " already exists." << RESET << endl;
        return;
    }
    string name = getValidString("  Name: ");
    int hp = getValidInt("  HP (1-500): ", 1, 500);
    int attack = getValidInt("  Attack (1-100): ", 1, 100);
    int reward = getValidInt("  Gold reward (0-500): ", 0, 500);

    monsters.push_back(makeMonster(id, name, hp, attack, reward));
    bubbleSortMonstersById(monsters);
    if (saveMonsters(monsters))
    {
        cout << GREEN << "  Monster added and saved." << RESET << endl;
    }
}

void updateMonster(vector<Monster>& monsters, int index)
{
    monsters[index].name = getValidString("  New name: ");
    monsters[index].hp = getValidInt("  New HP (1-500): ", 1, 500);
    monsters[index].attack = getValidInt("  New attack (1-100): ", 1, 100);
    monsters[index].reward = getValidInt("  New reward (0-500): ", 0, 500);
    if (saveMonsters(monsters))
    {
        cout << GREEN << "  Monster updated and saved." << RESET << endl;
    }
}

void deleteMonster(vector<Monster>& monsters, int index)
{
    if (monsters.size() == 1)
    {
        cout << RED << "  Cannot delete the last monster." << RESET << endl;
        return;
    }
    if (getYesNo("  Delete " + monsters[index].name + "?"))
    {
        monsters.erase(monsters.begin() + index);
        if (saveMonsters(monsters))
        {
            cout << GREEN << "  Monster deleted and saved." << RESET << endl;
        }
    }
}

// choices 4, 5 and 6: find a monster by ID (binary search), then show/update/delete it
// Choices 4, 5, 6 all begin the same way: find the monster by ID with binary search.
void monsterByIdAction(vector<Monster>& monsters, int choice)
{
    int id = getValidInt("  Monster ID: ", 1, 9999);
    bubbleSortMonstersById(monsters);
    int index = binarySearchMonsterById(monsters, id);
    if (index == -1)
    {
        cout << YELLOW << "  No monster with ID " << id << "." << RESET << endl;
        return;
    }

    if (choice == 4)
    {
        vector<Monster> one;
        one.push_back(monsters[index]);
        printMonsterTable(one);
    }
    else if (choice == 5)
    {
        updateMonster(monsters, index);
    }
    else
    {
        deleteMonster(monsters, index);
    }
}

// Menu loop: show options, read a valid choice, call the matching function, repeat until Back.
void bestiaryMenu(vector<Monster>& monsters)
{
    bool back = false;
    while (!back)
    {
        cout << "\n" << BOLD << "  ===== BESTIARY =====" << RESET << endl;
        cout << "  1. List by ID" << endl;
        cout << "  2. List by strength" << endl;
        cout << "  3. Add monster" << endl;
        cout << "  4. Search by ID" << endl;
        cout << "  5. Update monster" << endl;
        cout << "  6. Delete monster" << endl;
        cout << "  7. Back" << endl;
        int choice = getValidInt("  Choice: ", 1, 7);

        if (choice == 1)
        {
            bubbleSortMonstersById(monsters);
            printMonsterTable(monsters);
        }
        else if (choice == 2)
        {
            insertionSortMonstersByStrength(monsters);
            printMonsterTable(monsters);
        }
        else if (choice == 3)
        {
            addMonster(monsters);
        }
        else if (choice == 7)
        {
            back = true;
        }
        else
        {
            monsterByIdAction(monsters, choice);
        }
    }
}

void searchScores(const vector<ScoreRecord>& scores)
{
    string name = getValidString("  Player name (or part of it): ");
    vector<ScoreRecord> found;

    int index = linearSearchScoresByName(scores, name, 0);
    while (index != -1)
    {
        found.push_back(scores[index]);
        index = linearSearchScoresByName(scores, name, index + 1);
    }

    if (found.empty())
    {
        cout << YELLOW << "  No scores found for \"" << name << "\"." << RESET << endl;
    }
    else
    {
        printScoreTable(found);
    }
}

void deleteScore(vector<ScoreRecord>& scores)
{
    if (scores.empty())
    {
        cout << YELLOW << "  No scores to delete." << RESET << endl;
        return;
    }
    printScoreTable(scores);
    int number = getValidInt("  Entry # to delete (0 = cancel): ", 0, (int)scores.size());
    if (number == 0)
    {
        return;
    }
    if (getYesNo("  Delete entry of " + scores[number - 1].name + "?"))
    {
        scores.erase(scores.begin() + (number - 1));
        if (saveScores(scores))
        {
            cout << GREEN << "  Entry deleted and saved." << RESET << endl;
        }
    }
}

void hallOfFameMenu(vector<ScoreRecord>& scores)
{
    bool back = false;
    while (!back)
    {
        cout << "\n" << BOLD << "  ===== HALL OF FAME =====" << RESET << endl;
        cout << "  1. View by gold (highest first)" << endl;
        cout << "  2. View by turns (fewest first)" << endl;
        cout << "  3. Search by player name" << endl;
        cout << "  4. Delete an entry" << endl;
        cout << "  5. Back" << endl;
        int choice = getValidInt("  Choice: ", 1, 5);

        if (choice == 1)
        {
            bubbleSortScoresByGold(scores);
            printScoreTable(scores);
        }
        else if (choice == 2)
        {
            insertionSortScoresByTurns(scores);
            printScoreTable(scores);
        }
        else if (choice == 3)
        {
            searchScores(scores);
        }
        else if (choice == 4)
        {
            deleteScore(scores);
        }
        else
        {
            back = true;
        }
    }
}

// ============================================================================
//  SECTION 4 : YAMNA KHAN AFRIDI (2602971)
//  Map Studio: validation, preview, search, create / edit / delete maps
// ============================================================================
// Only the eight characters of the TileType enum are allowed in a map.
bool isValidTile(char t)
{
    return t == WALL || t == FLOOR || t == START || t == EXIT ||
           t == TRAP || t == GOLD || t == POTION || t == MONSTER;
}

// checks size, tiles, one S, one E, then BFS flood fill from S must reach E
// 'reason' is a reference so the function can send an error message back
// BFS flood fill: start at S and spread to every non-wall neighbour; the map is playable only if E is reached.
// 'string& reason' is pass-by-reference: the function writes the error message into the caller's variable.
bool validateMapPlayable(const DungeonMap& m, string& reason)
{
    if (m.rows < 5 || m.rows > 20 || m.cols < 5 || m.cols > 40)
    {
        reason = "Size must be 5-20 rows and 5-40 columns.";
        return false;
    }

    int starts = 0;
    int exits = 0;
    int startRow = 0;
    int startCol = 0;
    for (int r = 0; r < m.rows; r++)
    {
        for (int c = 0; c < m.cols; c++)
        {
            char t = m.grid[r][c];
            if (!isValidTile(t))
            {
                reason = string("Unknown tile '") + t + "' found.";
                return false;
            }
            if (t == START)
            {
                starts++;
                startRow = r;
                startCol = c;
            }
            if (t == EXIT)
            {
                exits++;
            }
        }
    }
    if (starts != 1 || exits != 1)
    {
        reason = "Map needs exactly one S and one E.";
        return false;
    }

    // 'visited' is a char** grid made with new[]; 'x' marks a tile we already queued.
    // BFS flood fill: the queue is two vectors (rows and columns), 'head' walks along them
    char** visited = allocateGrid(m.rows, m.cols);
    vector<int> queueRow;
    vector<int> queueCol;
    queueRow.push_back(startRow);
    queueCol.push_back(startCol);
    visited[startRow][startCol] = 'x';

    int moveRow[4] = { -1, 1, 0, 0 };
    int moveCol[4] = { 0, 0, -1, 1 };
    bool reached = false;

    for (int head = 0; head < (int)queueRow.size(); head++)
    {
        int r = queueRow[head];
        int c = queueCol[head];
        if (m.grid[r][c] == EXIT)
        {
            reached = true;
        }
        for (int d = 0; d < 4; d++)
        {
            int newRow = r + moveRow[d];
            int newCol = c + moveCol[d];
            if (newRow >= 0 && newRow < m.rows && newCol >= 0 && newCol < m.cols)
            {
                if (m.grid[newRow][newCol] != WALL && visited[newRow][newCol] != 'x')
                {
                    visited[newRow][newCol] = 'x';
                    queueRow.push_back(newRow);
                    queueCol.push_back(newCol);
                }
            }
        }
    }
    freeGrid(visited, m.rows);

    if (!reached)
    {
        reason = "Exit E cannot be reached from start S.";
        return false;
    }
    reason = "OK";
    return true;
}

// Picks a colour string for a tile character.
string previewColor(char t)
{
    if (t == WALL)
    {
        return GREY;
    }
    if (t == TRAP)
    {
        return RED;
    }
    if (t == GOLD)
    {
        return YELLOW;
    }
    if (t == POTION)
    {
        return GREEN;
    }
    if (t == MONSTER)
    {
        return MAGENTA;
    }
    if (t == START || t == EXIT)
    {
        return CYAN;
    }
    return RESET;
}

void displayMapPreview(const DungeonMap& m)
{
    cout << "\n  Map: " << BOLD << m.name << RESET;
    cout << " (" << m.rows << "x" << m.cols << ")" << endl;

    cout << "     ";
    for (int c = 0; c < m.cols; c++)
    {
        cout << c % 10;
    }
    cout << endl;

    for (int r = 0; r < m.rows; r++)
    {
        cout << "  " << setw(2) << r << " ";
        for (int c = 0; c < m.cols; c++)
        {
            cout << previewColor(m.grid[r][c]) << m.grid[r][c] << RESET;
        }
        cout << endl;
    }
}

// linear search: first map at or after startIndex whose name contains the text
// Linear search again: case-insensitive 'contains' match on the map name.
int linearSearchMapByName(const vector<DungeonMap>& maps, string name, int startIndex)
{
    string target = toLowerText(name);
    for (int i = startIndex; i < (int)maps.size(); i++)
    {
        if (toLowerText(maps[i].name).find(target) != string::npos)
        {
            return i;
        }
    }
    return -1;
}

void listMapNames(const vector<DungeonMap>& maps)
{
    for (int i = 0; i < (int)maps.size(); i++)
    {
        cout << "  " << i + 1 << ". " << maps[i].name << endl;
    }
}

// Runs the BFS check on each map and shows 'playable' or the reason it is not. setw(30) fits long names.
void listMapsWithStatus(const vector<DungeonMap>& maps)
{
    for (int i = 0; i < (int)maps.size(); i++)
    {
        string reason;
        bool playable = validateMapPlayable(maps[i], reason);

        cout << "  " << i + 1 << ". " << left << setw(30) << maps[i].name;
        cout << maps[i].rows << "x" << maps[i].cols << "  ";
        if (playable)
        {
            cout << GREEN << "playable" << RESET << endl;
        }
        else
        {
            cout << RED << reason << RESET << endl;
        }
    }
    int pick = getValidInt("  Map number to preview (0 = none): ", 0, (int)maps.size());
    if (pick != 0)
    {
        displayMapPreview(maps[pick - 1]);
    }
}

// changes one tile; the change is undone from a backup if the map stops being playable
// Safe editing: copy the grid as a backup, change the tile, run the BFS check, and restore the backup if it fails.
void editMapTiles(DungeonMap& m, const vector<DungeonMap>& allMaps)
{
    bool again = true;
    while (again)
    {
        displayMapPreview(m);
        int row = getValidInt("  Row to edit: ", 0, m.rows - 1);
        int col = getValidInt("  Column to edit: ", 0, m.cols - 1);
        string text = getValidString("  New tile (# . S E T G P M): ");
        char tile = text[0];
        if (tile >= 'a' && tile <= 'z')
        {
            tile = tile - 32;
        }

        if (!isValidTile(tile))
        {
            cout << RED << "  '" << tile << "' is not a valid tile." << RESET << endl;
        }
        else
        {
            char** backup = copyGrid(m.grid, m.rows, m.cols);

            // only one S and one E are allowed, so remove the old one first
            if (tile == START || tile == EXIT)
            {
                for (int r = 0; r < m.rows; r++)
                {
                    for (int c = 0; c < m.cols; c++)
                    {
                        if (m.grid[r][c] == tile)
                        {
                            m.grid[r][c] = FLOOR;
                        }
                    }
                }
            }
            m.grid[row][col] = tile;

            string reason;
            if (validateMapPlayable(m, reason))
            {
                freeGrid(backup, m.rows);
                if (saveMaps(allMaps))
                {
                    cout << GREEN << "  Tile changed and saved." << RESET << endl;
                }
            }
            else
            {
                freeGrid(m.grid, m.rows);
                m.grid = backup;
                cout << RED << "  Change rejected: " << reason << RESET << endl;
            }
        }
        again = getYesNo("  Edit another tile?");
    }
}

// New maps start with a wall border, S at the top-left corner inside and E at the bottom-right inside.
void createMap(vector<DungeonMap>& maps)
{
    string name = getValidString("  New map name: ");
    int found = linearSearchMapByName(maps, name, 0);
    if (found != -1 && toLowerText(maps[found].name) == toLowerText(name))
    {
        cout << RED << "  A map with that name already exists." << RESET << endl;
        return;
    }
    int rows = getValidInt("  Rows (5-20): ", 5, 20);
    int cols = getValidInt("  Columns (5-40): ", 5, 40);

    DungeonMap m;
    m.name = name;
    m.rows = rows;
    m.cols = cols;
    m.grid = allocateGrid(rows, cols);
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            if (r == 0 || c == 0 || r == rows - 1 || c == cols - 1)
            {
                m.grid[r][c] = WALL;
            }
        }
    }
    m.grid[1][1] = START;
    m.grid[rows - 2][cols - 2] = EXIT;
    maps.push_back(m);

    if (saveMaps(maps))
    {
        cout << GREEN << "  Map created and saved." << RESET << endl;
    }
    if (getYesNo("  Edit its tiles now?"))
    {
        editMapTiles(maps[maps.size() - 1], maps);
    }
}

void searchMaps(const vector<DungeonMap>& maps)
{
    string name = getValidString("  Map name (or part of it): ");
    int index = linearSearchMapByName(maps, name, 0);
    if (index == -1)
    {
        cout << YELLOW << "  No map found." << RESET << endl;
    }
    while (index != -1)
    {
        displayMapPreview(maps[index]);
        index = linearSearchMapByName(maps, name, index + 1);
    }
}

void deleteMap(vector<DungeonMap>& maps)
{
    if (maps.size() <= 1)
    {
        cout << RED << "  Cannot delete the last map." << RESET << endl;
        return;
    }
    listMapNames(maps);
    int pick = getValidInt("  Map number to delete (0 = cancel): ", 0, (int)maps.size());
    if (pick == 0)
    {
        return;
    }
    if (getYesNo("  Delete " + maps[pick - 1].name + "?"))
    {
        freeGrid(maps[pick - 1].grid, maps[pick - 1].rows);
        maps.erase(maps.begin() + (pick - 1));
        if (saveMaps(maps))
        {
            cout << GREEN << "  Map deleted and saved." << RESET << endl;
        }
    }
}

// Map Studio menu: each choice calls one small function.
void mapStudioMenu(vector<DungeonMap>& maps)
{
    bool back = false;
    while (!back)
    {
        cout << "\n" << BOLD << "  ===== MAP STUDIO =====" << RESET << endl;
        cout << "  1. List maps" << endl;
        cout << "  2. Create map" << endl;
        cout << "  3. Edit tile" << endl;
        cout << "  4. Search by name" << endl;
        cout << "  5. Delete map" << endl;
        cout << "  6. Back" << endl;
        int choice = getValidInt("  Choice: ", 1, 6);

        if (choice == 1)
        {
            listMapsWithStatus(maps);
        }
        else if (choice == 2)
        {
            createMap(maps);
        }
        else if (choice == 3)
        {
            listMapNames(maps);
            int pick = getValidInt("  Map number (0 = cancel): ", 0, (int)maps.size());
            if (pick != 0)
            {
                editMapTiles(maps[pick - 1], maps);
            }
        }
        else if (choice == 4)
        {
            searchMaps(maps);
        }
        else if (choice == 5)
        {
            deleteMap(maps);
        }
        else
        {
            back = true;
        }
    }
}

// ============================================================================
//  SECTION 1 (PART B) : AALIYAN AMJAD (2603005)
//  Combat, game screen, gameplay loop, how-to-play and main menu
// ============================================================================

// FUNCTION OVERLOADING: two functions share the name performAttack but have different parameters.
// The compiler picks one from the argument list. Both take Hero& / Monster& by reference so the real HP changes.
// overloaded performAttack #1: normal attack
int performAttack(Hero& hero, Monster& m)
{
    int damage = hero.attack + rand() % 6;
    m.hp = m.hp - damage;
    return damage;
}

// overloaded performAttack #2: heavy attack (extra damage, 35% chance to miss)
int performAttack(Hero& hero, Monster& m, int heavyBonus)
{
    if (rand() % 100 < 35)
    {
        return 0;
    }
    int damage = hero.attack + heavyBonus + rand() % 6;
    m.hp = m.hp - damage;
    return damage;
}

void drinkPotion(Hero& hero)
{
    hero.potions--;
    hero.hp = hero.hp + 30;
    if (hero.hp > hero.maxHp)
    {
        hero.hp = hero.maxHp;
    }
}

// returns 1 = hero won, 0 = hero died, 2 = hero fled
// Turn-based fight loop: hero acts, then the monster hits back (attack minus 0-2, at least 1).
int runCombat(Hero& hero, Monster& m)
{
    cout << "\n  " << MAGENTA << BOLD << m.name << " blocks your path!" << RESET;
    cout << " (HP " << m.hp << ", ATK " << m.attack << ")" << endl;

    while (hero.hp > 0 && m.hp > 0)
    {
        cout << "\n  " << hero.name << " HP " << hero.hp << "/" << hero.maxHp;
        cout << "   |   " << m.name << " HP " << m.hp << endl;
        cout << "  1. Attack  2. Heavy attack (may miss)  3. Potion (" << hero.potions << ")  4. Flee" << endl;
        int choice = getValidInt("  Action: ", 1, 4);

        if (choice == 1)
        {
            int damage = performAttack(hero, m);
            cout << "  You strike for " << GREEN << damage << RESET << " damage." << endl;
        }
        else if (choice == 2)
        {
            int damage = performAttack(hero, m, 6);
            if (damage == 0)
            {
                cout << "  " << YELLOW << "Your heavy swing misses!" << RESET << endl;
            }
            else
            {
                cout << "  Heavy blow lands for " << GREEN << damage << RESET << " damage!" << endl;
            }
        }
        else if (choice == 3)
        {
            if (hero.potions <= 0)
            {
                cout << "  " << YELLOW << "No potions left." << RESET << endl;
                continue;
            }
            drinkPotion(hero);
            cout << "  You drink a potion (+30 HP)." << endl;
        }
        else
        {
            if (rand() % 100 < 50)
            {
                cout << "  " << YELLOW << "You escape back the way you came." << RESET << endl;
                return 2;
            }
            cout << "  " << RED << "You fail to flee!" << RESET << endl;
        }

        hero.turns++;
        if (m.hp > 0)
        {
            int hit = m.attack - rand() % 3;
            if (hit < 1)
            {
                hit = 1;
            }
            hero.hp = hero.hp - hit;
            cout << "  " << m.name << " hits you for " << RED << hit << RESET << "." << endl;
        }
    }

    if (hero.hp <= 0)
    {
        return 0;
    }
    hero.gold = hero.gold + m.reward;
    hero.kills++;
    cout << "\n  " << GREEN << m.name << " is defeated! +" << m.reward << " gold." << RESET << endl;
    return 1;
}

// Same colours as the map preview, except S is blue and E is bold cyan.
string tileColor(char t)
{
    if (t == START)
    {
        return BLUE;
    }
    if (t == EXIT)
    {
        return CYAN + BOLD;
    }
    return previewColor(t);
}

string hpColor(int percent)
{
    if (percent <= 25)
    {
        return RED;
    }
    if (percent <= 50)
    {
        return YELLOW;
    }
    return GREEN;
}

// \033[2J clears the screen and \033[H moves the cursor to the top-left, so the map redraws in place.
void drawGameScreen(const DungeonMap& map, const Hero& hero, Difficulty level, string message)
{
    cout << "\033[2J\033[H";
    cout << BOLD << "  DUNGEON CRAWLER" << RESET << "  -  " << map.name;
    cout << "  [" << difficultyName(level) << "]\n" << endl;

    for (int r = 0; r < map.rows; r++)
    {
        cout << "  ";
        for (int c = 0; c < map.cols; c++)
        {
            if (r == hero.row && c == hero.col)
            {
                cout << YELLOW << BOLD << '@' << RESET << ' ';
            }
            else
            {
                cout << tileColor(map.grid[r][c]) << map.grid[r][c] << RESET << ' ';
            }
        }
        cout << endl;
    }

    int percent = hero.hp * 100 / hero.maxHp;
    int filled = hero.hp * 20 / hero.maxHp;
    if (filled < 0)
    {
        filled = 0;
    }
    cout << "\n  HP [" << hpColor(percent);
    for (int i = 0; i < 20; i++)
    {
        if (i < filled)
        {
            cout << '#';
        }
        else
        {
            cout << '-';
        }
    }
    cout << RESET << "] " << hero.hp << "/" << hero.maxHp << endl;

    cout << "  Gold " << YELLOW << hero.gold << RESET;
    cout << "   Potions " << hero.potions;
    cout << "   Kills " << hero.kills;
    cout << "   Turns " << hero.turns << endl;
    cout << GREY << "  Move W/A/S/D   Drink potion H   Quit Q" << RESET << endl;
    cout << "\n  " << message << endl;
}

// asks for the hero name and sets starting HP from the difficulty
// Hard = less HP: Easy 120, Medium 100, Hard 80.
Hero createHero(Difficulty level)
{
    Hero hero;
    hero.name = getValidString("  Hero name: ");
    if (level == EASY)
    {
        hero.maxHp = 120;
    }
    else if (level == MEDIUM)
    {
        hero.maxHp = 100;
    }
    else
    {
        hero.maxHp = 80;
    }
    hero.hp = hero.maxHp;
    hero.attack = 14;
    hero.gold = 0;
    hero.turns = 0;
    hero.kills = 0;
    hero.potions = 1;
    hero.row = 1;
    hero.col = 1;
    return hero;
}

// picks a random monster and makes it stronger on harder levels, then fights it
// Copies a random monster, scales its HP and attack (100% / 130% / 160%), then fights.
int fightRandomMonster(Hero& hero, const vector<Monster>& monsters, Difficulty level)
{
    Monster m = monsters[rand() % monsters.size()];
    int percent = 100 + ((int)level - 1) * 30;
    m.hp = m.hp * percent / 100;
    m.attack = m.attack * percent / 100;
    return runCombat(hero, m);
}

// Main game loop: validate map, choose level, play on a copied grid, read keys with _getch(), save the score.
void playGame(vector<DungeonMap>& maps, vector<Monster>& monsters, vector<ScoreRecord>& scores)
{
    cout << "\n" << BOLD << "  ===== CHOOSE YOUR DUNGEON =====" << RESET << endl;
    listMapNames(maps);
    int pick = getValidInt("  Map number: ", 1, (int)maps.size()) - 1;

    string reason;
    if (!validateMapPlayable(maps[pick], reason))
    {
        cout << RED << "  This map is not playable: " << reason << RESET << endl;
        return;
    }

    cout << "  1. Easy   2. Medium   3. Hard" << endl;
    Difficulty level = (Difficulty)getValidInt("  Difficulty: ", 1, 3);
    Hero hero = createHero(level);

    // play on a COPY of the grid so the saved map is never changed
    DungeonMap play;
    play.name = maps[pick].name;
    play.rows = maps[pick].rows;
    play.cols = maps[pick].cols;
    play.grid = copyGrid(maps[pick].grid, play.rows, play.cols);
    for (int r = 0; r < play.rows; r++)
    {
        for (int c = 0; c < play.cols; c++)
        {
            if (play.grid[r][c] == START)
            {
                hero.row = r;
                hero.col = c;
            }
        }
    }

    string message = "Find the exit (E) alive!";
    string result = "Quit";
    bool running = true;
    while (running)
    {
        drawGameScreen(play, hero, level, message);
        // _getch() returns the key at once with no Enter and no echo.
        char key = (char)_getch();
        if (key >= 'a' && key <= 'z')
        {
            key = key - 32;
        }

        int newRow = hero.row;
        int newCol = hero.col;
        if (key == 'W')
        {
            newRow--;
        }
        else if (key == 'S')
        {
            newRow++;
        }
        else if (key == 'A')
        {
            newCol--;
        }
        else if (key == 'D')
        {
            newCol++;
        }
        else if (key == 'H')
        {
            if (hero.potions > 0 && hero.hp < hero.maxHp)
            {
                drinkPotion(hero);
                message = "You drink a potion (+30 HP).";
            }
            else
            {
                message = "No potion to drink (or HP already full).";
            }
            continue;
        }
        else if (key == 'Q')
        {
            if (getYesNo("  Quit this run?"))
            {
                running = false;
            }
            message = "";
            continue;
        }
        else
        {
            message = "Use W/A/S/D to move.";
            continue;
        }

        if (newRow < 0 || newRow >= play.rows || newCol < 0 || newCol >= play.cols ||
            play.grid[newRow][newCol] == WALL)
        {
            message = "A wall blocks the way.";
            continue;
        }

        int oldRow = hero.row;
        int oldCol = hero.col;
        hero.row = newRow;
        hero.col = newCol;
        hero.turns++;
        message = "";

        char tile = play.grid[newRow][newCol];
        if (tile == TRAP)
        {
            int damage = 6 + (int)level * 4;
            hero.hp = hero.hp - damage;
            message = "A trap springs! You lose " + to_string(damage) + " HP.";
        }
        else if (tile == GOLD)
        {
            hero.gold = hero.gold + 10 + rand() % 16;
            play.grid[newRow][newCol] = FLOOR;
            message = "You pick up gold!";
        }
        else if (tile == POTION)
        {
            hero.potions++;
            play.grid[newRow][newCol] = FLOOR;
            message = "You found a healing potion!";
        }
        else if (tile == MONSTER)
        {
            int outcome = fightRandomMonster(hero, monsters, level);
            if (outcome == 1)
            {
                play.grid[newRow][newCol] = FLOOR;
                message = "Monster slain.";
            }
            else if (outcome == 2)
            {
                hero.row = oldRow;
                hero.col = oldCol;
                message = "You retreated.";
            }
            cout << "\n  Press any key to continue...";
            _getch();
        }
        else if (tile == EXIT)
        {
            result = "Escaped";
            running = false;
        }

        if (hero.hp <= 0)
        {
            result = "Fallen";
            running = false;
        }
    }

    drawGameScreen(play, hero, level, "");
    if (result == "Escaped")
    {
        cout << GREEN << BOLD << "\n  VICTORY! You escaped with " << hero.gold << " gold." << RESET << endl;
    }
    else if (result == "Fallen")
    {
        cout << RED << BOLD << "\n  YOU DIED in the dungeon." << RESET << endl;
    }
    else
    {
        cout << YELLOW << "\n  You left the dungeon." << RESET << endl;
    }
    freeGrid(play.grid, play.rows);

    scores.push_back(makeScore(hero.name, hero.gold, hero.turns, (int)level, result));
    if (saveScores(scores))
    {
        cout << GREY << "  Score saved to the Hall of Fame." << RESET << endl;
    }
    cout << "  Press any key to return to the menu...";
    _getch();
    cout << endl;
}

void showHowToPlay()
{
    cout << "\n" << BOLD << "  ===== HOW TO PLAY =====" << RESET << endl;
    cout << "  Reach the exit E alive with as much gold as you can.\n" << endl;
    cout << "  Controls : W A S D = move, H = drink potion, Q = quit run" << endl;
    cout << "  Combat   : Attack, Heavy attack (bigger hit, can miss), Potion, Flee" << endl;
    cout << "  Levels   : Easy / Medium / Hard (tougher monsters, less HP, nastier traps)\n" << endl;

    cout << "  " << GREY << "#" << RESET << " wall      ";
    cout << BLUE << "S" << RESET << " start     ";
    cout << CYAN << "E" << RESET << " exit" << endl;
    cout << "  " << RED << "T" << RESET << " trap      ";
    cout << YELLOW << "G" << RESET << " gold      ";
    cout << GREEN << "P" << RESET << " potion    ";
    cout << MAGENTA << "M" << RESET << " monster" << endl;
    cout << "  " << YELLOW << "@" << RESET << " you" << endl;
}

// main: seed random numbers, load data, run the menu loop, free the map memory, exit.
int main()
{
    srand((unsigned int)time(NULL));
    enableAnsiColors();

    vector<Monster> monsters;
    vector<DungeonMap> maps;
    vector<ScoreRecord> scores;
    initDefaultData(monsters, maps, scores);

    bool running = true;
    while (running)
    {
        cout << "\n" << BOLD << "  ======= DUNGEON CRAWLER =======" << RESET << endl;
        cout << "  1. Play game" << endl;
        cout << "  2. Map Studio" << endl;
        cout << "  3. Bestiary" << endl;
        cout << "  4. Hall of Fame" << endl;
        cout << "  5. How to play" << endl;
        cout << "  6. Exit" << endl;
        int choice = getValidInt("  Choice: ", 1, 6);

        if (choice == 1)
        {
            playGame(maps, monsters, scores);
        }
        else if (choice == 2)
        {
            mapStudioMenu(maps);
        }
        else if (choice == 3)
        {
            bestiaryMenu(monsters);
        }
        else if (choice == 4)
        {
            hallOfFameMenu(scores);
        }
        else if (choice == 5)
        {
            showHowToPlay();
        }
        else
        {
            running = false;
        }
    }

    freeAllMaps(maps);
    cout << "\n  Thanks for playing. Goodbye!" << endl;
    return 0;
}
