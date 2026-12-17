// ============================================================================
//  Air University Islamabad - Department of Computer Science
//  CS111L Programming Fundamentals Lab - Semester Project
//  PROJECT : DUNGEON CRAWLER - SPRITE EDITION (console menus + Raylib game window)
//
//  Group Members:
//     Aaliyan Amjad      2603005   (Section 1 - Core, Raylib Game Engine, Main)
//     Hadia Eman         2603007   (Section 2 - File Handling)
//     Pirthvi Raj        2603013   (Section 3 - Sorting, Searching, Menus)
//     Yamna Khan Afridi  2602971   (Section 4 - Map Studio)
// ============================================================================
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <raylib.h>
using namespace std;

// ============================================================================
//  SECTION 1 (PART A) : AALIYAN AMJAD (2603005)
//  Enums, structs, input validation, dynamic grid memory
// ============================================================================
// (named TILE_* because raylib already defines a GOLD colour macro)
enum TileType { TILE_WALL = '#', TILE_FLOOR = '.', TILE_START = 'S', TILE_EXIT = 'E', TILE_TRAP = 'T',
                TILE_GOLD = 'G', TILE_POTION = 'P', TILE_MONSTER = 'M' };
enum Difficulty { EASY = 1, MEDIUM = 2, HARD = 3 };
enum TexId { TX_WALL, TX_FLOOR, TX_HERO, TX_MONSTER, TX_TRAP, TX_GOLD, TX_POTION, TX_START, TX_EXIT, TX_COUNT };

struct Hero { string name; int hp, maxHp, attack, gold, turns, kills, potions, row, col; };
struct Monster { int id; string name; int hp, attack, reward; };
struct DungeonMap { string name; int rows, cols; char** grid; };
struct ScoreRecord { string name; int gold, turns, difficulty; string result; };

const char* const TEXTURE_FILES[TX_COUNT] = { "assets/wall.png", "assets/floor.png", "assets/hero.png",
    "assets/monster.png", "assets/trap.png", "assets/gold.png", "assets/potion.png",
    "assets/start.png", "assets/exit.png" };
const int HUD_HEIGHT = 60, STATUS_HEIGHT = 40, MIN_WIN_W = 800, MIN_WIN_H = 480;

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

int getValidInt(const string& prompt, int minVal, int maxVal) {
    while (true) {
        string line = readLine(prompt);
        int start = (!line.empty() && line[0] == '-') ? 1 : 0;
        bool ok = (int)line.length() > start && line.length() <= 9;
        for (int i = start; ok && i < (int)line.length(); i++)
            if (line[i] < '0' || line[i] > '9') ok = false;
        if (!ok) { cout << "  Invalid input. Enter a whole number." << endl; continue; }
        int value = atoi(line.c_str());
        if (value >= minVal && value <= maxVal) return value;
        cout << "  Number must be between " << minVal << " and " << maxVal << "." << endl;
    }
}

string getValidString(const string& prompt) {
    while (true) {
        string line = readLine(prompt);
        if (line.empty()) cout << "  Input cannot be empty." << endl;
        else if (line.length() > 24) cout << "  Maximum 24 characters." << endl;
        else if (line.find('|') != string::npos) cout << "  The '|' character is not allowed." << endl;
        else return line;
    }
}

bool getYesNo(const string& prompt) {
    while (true) {
        string line = readLine(prompt + " (y/n): ");
        if (line == "y" || line == "Y") return true;
        if (line == "n" || line == "N") return false;
        cout << "  Please type y or n." << endl;
    }
}

char** allocateGrid(int rows, int cols) {
    char** grid = new char*[rows];
    for (int r = 0; r < rows; r++) {
        grid[r] = new char[cols];
        for (int c = 0; c < cols; c++) grid[r][c] = TILE_FLOOR;
    }
    return grid;
}

char** copyGrid(char** src, int rows, int cols) {
    char** copy = allocateGrid(rows, cols);
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++) copy[r][c] = src[r][c];
    return copy;
}

void freeGrid(char** grid, int rows) {
    if (grid == NULL) return;
    for (int r = 0; r < rows; r++) delete[] grid[r];
    delete[] grid;
}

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
bool splitLine(const string& line, string parts[], int needed) {
    stringstream ss(line);
    int count = 0;
    while (count < needed && getline(ss, parts[count], '|')) count++;
    return count == needed;
}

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

bool saveMonsters(const vector<Monster>& monsters) {
    ofstream file("monsters.txt");
    if (!file.is_open()) { cout << "  Error: cannot write monsters.txt" << endl; return false; }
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
    if (!file.is_open()) { cout << "  Error: cannot write scores.txt" << endl; return false; }
    for (int i = 0; i < (int)scores.size(); i++)
        file << scores[i].name << "|" << scores[i].gold << "|" << scores[i].turns << "|"
             << scores[i].difficulty << "|" << scores[i].result << "\n";
    file.close();
    return true;
}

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
    if (!file.is_open()) { cout << "  Error: cannot write maps.txt" << endl; return false; }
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
            m.grid[r][c] = (c < (int)rows[r].length()) ? rows[r][c] : (char)TILE_WALL;
    return m;
}

void initDefaultData(vector<Monster>& monsters, vector<DungeonMap>& maps, vector<ScoreRecord>& scores) {
    if (!loadMonsters(monsters)) {
        monsters.clear();
        monsters.push_back(makeMonster(1, "Giant Rat", 20, 4, 8));
        monsters.push_back(makeMonster(2, "Skeleton", 30, 6, 12));
        monsters.push_back(makeMonster(3, "Goblin Raider", 40, 8, 15));
        monsters.push_back(makeMonster(4, "Orc Brute", 60, 10, 25));
        monsters.push_back(makeMonster(5, "Cave Troll", 70, 12, 40));
        saveMonsters(monsters);
        cout << "  [monsters.txt missing - default bestiary created]" << endl;
    }
    if (!loadScores(scores)) {
        scores.clear();
        scores.push_back(makeScore("Aaliyan", 95, 64, 1, "Escaped"));
        scores.push_back(makeScore("Hadia", 60, 48, 2, "Escaped"));
        scores.push_back(makeScore("Pirthvi", 30, 35, 3, "Fallen"));
        saveScores(scores);
        cout << "  [scores.txt missing - sample scores created]" << endl;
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
        cout << "  [maps.txt missing - 3 default maps created]" << endl;
    }
}

// ============================================================================
//  SECTION 3 : PIRTHVI RAJ (2603013)
//  Hand-written sorting and searching, Bestiary and Hall of Fame menus
// ============================================================================
int monsterStrength(const Monster& m) { return m.hp + m.attack * 4; }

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

void insertionSortMonstersByStrength(vector<Monster>& v) {
    for (int i = 1; i < (int)v.size(); i++) {
        Monster key = v[i];
        int j = i - 1;
        while (j >= 0 && monsterStrength(v[j]) > monsterStrength(key)) { v[j + 1] = v[j]; j--; }
        v[j + 1] = key;
    }
}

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

void bestiaryMenu(vector<Monster>& monsters) {
    bool back = false;
    while (!back) {
        cout << "\n  ===== BESTIARY =====\n  1. List by ID\n  2. List by strength\n"
             << "  3. Add monster\n  4. Search by ID\n  5. Update monster\n  6. Delete monster\n  7. Back\n";
        int choice = getValidInt("  Choice: ", 1, 7);
        if (choice == 1) { bubbleSortMonstersById(monsters); printMonsterTable(monsters); }
        else if (choice == 2) { insertionSortMonstersByStrength(monsters); printMonsterTable(monsters); }
        else if (choice == 3) {
            int id = getValidInt("  New monster ID (1-9999): ", 1, 9999);
            bubbleSortMonstersById(monsters);
            if (binarySearchMonsterById(monsters, id) != -1) {
                cout << "  A monster with ID " << id << " already exists." << endl;
                continue;
            }
            string name = getValidString("  Name: ");
            int hp = getValidInt("  HP (1-500): ", 1, 500);
            int atk = getValidInt("  Attack (1-100): ", 1, 100);
            int reward = getValidInt("  Gold reward (0-500): ", 0, 500);
            monsters.push_back(makeMonster(id, name, hp, atk, reward));
            bubbleSortMonstersById(monsters);
            if (saveMonsters(monsters)) cout << "  Monster added and saved." << endl;
        } else if (choice >= 4 && choice <= 6) {
            int id = getValidInt("  Monster ID: ", 1, 9999);
            bubbleSortMonstersById(monsters);
            int idx = binarySearchMonsterById(monsters, id);
            if (idx == -1) { cout << "  No monster with ID " << id << "." << endl; continue; }
            if (choice == 4) {
                vector<Monster> one(1, monsters[idx]);
                printMonsterTable(one);
            } else if (choice == 5) {
                monsters[idx].name = getValidString("  New name: ");
                monsters[idx].hp = getValidInt("  New HP (1-500): ", 1, 500);
                monsters[idx].attack = getValidInt("  New attack (1-100): ", 1, 100);
                monsters[idx].reward = getValidInt("  New reward (0-500): ", 0, 500);
                if (saveMonsters(monsters)) cout << "  Monster updated and saved." << endl;
            } else if (monsters.size() == 1) {
                cout << "  Cannot delete the last monster." << endl;
            } else if (getYesNo("  Delete " + monsters[idx].name + "?")) {
                monsters.erase(monsters.begin() + idx);
                if (saveMonsters(monsters)) cout << "  Monster deleted and saved." << endl;
            }
        } else back = true;
    }
}

void hallOfFameMenu(vector<ScoreRecord>& scores) {
    bool back = false;
    while (!back) {
        cout << "\n  ===== HALL OF FAME =====\n  1. View by gold (highest first)\n"
             << "  2. View by turns (fewest first)\n  3. Search by player name\n  4. Delete an entry\n  5. Back\n";
        int choice = getValidInt("  Choice: ", 1, 5);
        if (choice == 1) { bubbleSortScoresByGold(scores); printScoreTable(scores); }
        else if (choice == 2) { insertionSortScoresByTurns(scores); printScoreTable(scores); }
        else if (choice == 3) {
            string name = getValidString("  Player name (or part of it): ");
            vector<ScoreRecord> found;
            for (int i = linearSearchScoresByName(scores, name, 0); i != -1; i = linearSearchScoresByName(scores, name, i + 1))
                found.push_back(scores[i]);
            if (found.empty()) cout << "  No scores found for \"" << name << "\"." << endl;
            else printScoreTable(found);
        } else if (choice == 4) {
            if (scores.empty()) { cout << "  No scores to delete." << endl; continue; }
            printScoreTable(scores);
            int num = getValidInt("  Entry # to delete (0 = cancel): ", 0, (int)scores.size());
            if (num != 0 && getYesNo("  Delete entry of " + scores[num - 1].name + "?")) {
                scores.erase(scores.begin() + (num - 1));
                if (saveScores(scores)) cout << "  Entry deleted and saved." << endl;
            }
        } else back = true;
    }
}

// ============================================================================
//  SECTION 4 : YAMNA KHAN AFRIDI (2602971)
//  Map Studio: validation, preview, search, create / edit / delete maps
// ============================================================================
bool isValidTile(char t) {
    return t == TILE_WALL || t == TILE_FLOOR || t == TILE_START || t == TILE_EXIT || t == TILE_TRAP
        || t == TILE_GOLD || t == TILE_POTION || t == TILE_MONSTER;
}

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
            if (t == TILE_START) { starts++; sr = r; sc = c; }
            if (t == TILE_EXIT) exits++;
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
        if (m.grid[qr[head]][qc[head]] == TILE_EXIT) reached = true;
        for (int d = 0; d < 4; d++) {
            int nr = qr[head] + dr[d], nc = qc[head] + dc[d];
            if (nr < 0 || nr >= m.rows || nc < 0 || nc >= m.cols) continue;
            if (m.grid[nr][nc] == TILE_WALL || seen[nr][nc] == 'x') continue;
            seen[nr][nc] = 'x';
            qr.push_back(nr);
            qc.push_back(nc);
        }
    }
    freeGrid(seen, m.rows);
    reason = reached ? "OK" : "Exit E cannot be reached from start S.";
    return reached;
}

void displayMapPreview(const DungeonMap& m) {
    cout << "\n  Map: " << m.name << " (" << m.rows << "x" << m.cols << ")\n     ";
    for (int c = 0; c < m.cols; c++) cout << c % 10;
    cout << endl;
    for (int r = 0; r < m.rows; r++) {
        cout << "  " << setw(2) << r << " ";
        for (int c = 0; c < m.cols; c++) cout << m.grid[r][c];
        cout << endl;
    }
}

int linearSearchMapByName(const vector<DungeonMap>& maps, const string& name, int startIndex) {
    string target = toLowerText(name);
    for (int i = startIndex; i < (int)maps.size(); i++)
        if (toLowerText(maps[i].name).find(target) != string::npos) return i;
    return -1;
}

void editMapTiles(DungeonMap& m, const vector<DungeonMap>& allMaps) {
    bool again = true;
    while (again) {
        displayMapPreview(m);
        int r = getValidInt("  Row to edit: ", 0, m.rows - 1);
        int c = getValidInt("  Column to edit: ", 0, m.cols - 1);
        char tile = getValidString("  New tile (# . S E T G P M): ")[0];
        if (tile >= 'a' && tile <= 'z') tile = tile - 32;
        if (!isValidTile(tile)) {
            cout << "  '" << tile << "' is not a valid tile." << endl;
        } else {
            char** backup = copyGrid(m.grid, m.rows, m.cols);
            if (tile == TILE_START || tile == TILE_EXIT)      // only one S / E allowed: move the old one
                for (int i = 0; i < m.rows; i++)
                    for (int j = 0; j < m.cols; j++)
                        if (m.grid[i][j] == tile) m.grid[i][j] = TILE_FLOOR;
            m.grid[r][c] = tile;
            string reason;
            if (validateMapPlayable(m, reason)) {
                freeGrid(backup, m.rows);
                if (saveMaps(allMaps)) cout << "  Tile changed and saved." << endl;
            } else {
                freeGrid(m.grid, m.rows);
                m.grid = backup;
                cout << "  Change rejected: " << reason << endl;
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
        cout << "\n  ===== MAP STUDIO =====\n  1. List maps\n  2. Create map\n"
             << "  3. Edit tile\n  4. Search by name\n  5. Delete map\n  6. Back\n";
        int choice = getValidInt("  Choice: ", 1, 6);
        if (choice == 1) {
            for (int i = 0; i < (int)maps.size(); i++) {
                string reason;
                bool ok = validateMapPlayable(maps[i], reason);
                cout << "  " << i + 1 << ". " << left << setw(20) << maps[i].name << maps[i].rows << "x" << maps[i].cols
                     << "  " << (ok ? "playable" : reason) << endl;
            }
            int pick = getValidInt("  Map number to preview (0 = none): ", 0, (int)maps.size());
            if (pick != 0) displayMapPreview(maps[pick - 1]);
        } else if (choice == 2) {
            string name = getValidString("  New map name: ");
            int found = linearSearchMapByName(maps, name, 0);
            if (found != -1 && toLowerText(maps[found].name) == toLowerText(name)) {
                cout << "  A map with that name already exists." << endl;
                continue;
            }
            int rows = getValidInt("  Rows (5-20): ", 5, 20), cols = getValidInt("  Columns (5-40): ", 5, 40);
            DungeonMap m = { name, rows, cols, allocateGrid(rows, cols) };
            for (int r = 0; r < rows; r++)
                for (int c = 0; c < cols; c++)
                    if (r == 0 || c == 0 || r == rows - 1 || c == cols - 1) m.grid[r][c] = TILE_WALL;
            m.grid[1][1] = TILE_START;
            m.grid[rows - 2][cols - 2] = TILE_EXIT;
            maps.push_back(m);
            if (saveMaps(maps)) cout << "  Map created and saved." << endl;
            if (getYesNo("  Edit its tiles now?")) editMapTiles(maps[maps.size() - 1], maps);
        } else if (choice == 3) {
            listMapNames(maps);
            int pick = getValidInt("  Map number (0 = cancel): ", 0, (int)maps.size());
            if (pick != 0) editMapTiles(maps[pick - 1], maps);
        } else if (choice == 4) {
            string name = getValidString("  Map name (or part of it): ");
            int idx = linearSearchMapByName(maps, name, 0);
            if (idx == -1) cout << "  No map found." << endl;
            for (; idx != -1; idx = linearSearchMapByName(maps, name, idx + 1)) displayMapPreview(maps[idx]);
        } else if (choice == 5) {
            if (maps.size() <= 1) { cout << "  Cannot delete the last map." << endl; continue; }
            listMapNames(maps);
            int pick = getValidInt("  Map number to delete (0 = cancel): ", 0, (int)maps.size());
            if (pick != 0 && getYesNo("  Delete " + maps[pick - 1].name + "?")) {
                freeGrid(maps[pick - 1].grid, maps[pick - 1].rows);
                maps.erase(maps.begin() + (pick - 1));
                if (saveMaps(maps)) cout << "  Map deleted and saved." << endl;
            }
        } else back = true;
    }
}

// ============================================================================
//  SECTION 1 (PART B) : AALIYAN AMJAD (2603005)
//  Combat rules, Raylib sprite renderer, game loop, how-to-play and main menu
// ============================================================================
int performAttack(Hero& hero, Monster& m) {
    int damage = hero.attack + rand() % 6;
    m.hp -= damage;
    return damage;
}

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

void addLog(vector<string>& log, const string& line) {
    log.push_back(line);
    if (log.size() > 5) log.erase(log.begin());
}

// one combat round. returns -1 = fight continues, 1 = hero won, 0 = hero died, 2 = hero fled
int combatAction(Hero& hero, Monster& m, int choice, vector<string>& log) {
    if (choice == 1) {
        addLog(log, "You strike for " + to_string(performAttack(hero, m)) + " damage.");
    } else if (choice == 2) {
        int damage = performAttack(hero, m, 6);
        if (damage == 0) addLog(log, "Your heavy swing misses!");
        else addLog(log, "Heavy blow lands for " + to_string(damage) + " damage!");
    } else if (choice == 3) {
        if (hero.potions <= 0) { addLog(log, "No potions left."); return -1; }
        drinkPotion(hero);
        addLog(log, "You drink a potion (+30 HP).");
    } else if (rand() % 100 < 50) {
        addLog(log, "You escape back the way you came.");
        return 2;
    } else addLog(log, "You fail to flee!");
    hero.turns++;
    if (m.hp <= 0) {
        hero.gold += m.reward;
        hero.kills++;
        addLog(log, m.name + " is defeated! +" + to_string(m.reward) + " gold.");
        return 1;
    }
    int hit = m.attack - rand() % 3;
    if (hit < 1) hit = 1;
    hero.hp -= hit;
    addLog(log, m.name + " hits you for " + to_string(hit) + ".");
    return (hero.hp <= 0) ? 0 : -1;
}

bool loadTextures(Texture2D tex[]) {
    bool ok = true;
    for (int i = 0; i < TX_COUNT; i++) {
        tex[i] = LoadTexture(TEXTURE_FILES[i]);
        if (tex[i].id == 0) { cout << "  Missing sprite: " << TEXTURE_FILES[i] << endl; ok = false; }
        else SetTextureFilter(tex[i], TEXTURE_FILTER_POINT);
    }
    return ok;
}

void unloadTextures(Texture2D tex[]) {
    for (int i = 0; i < TX_COUNT; i++)
        if (tex[i].id != 0) UnloadTexture(tex[i]);
}

void drawSprite(Texture2D t, int x, int y, int size) {
    Rectangle src = { 0.0f, 0.0f, (float)t.width, (float)t.height };
    Rectangle dst = { (float)x, (float)y, (float)size, (float)size };
    Vector2 origin = { 0.0f, 0.0f };
    DrawTexturePro(t, src, dst, origin, 0.0f, WHITE);
}

void drawTile(Texture2D tex[], char t, int x, int y, int size) {
    if (t == TILE_WALL) { drawSprite(tex[TX_WALL], x, y, size); return; }
    if (t == TILE_START) { drawSprite(tex[TX_START], x, y, size); return; }
    if (t == TILE_EXIT) { drawSprite(tex[TX_EXIT], x, y, size); return; }
    drawSprite(tex[TX_FLOOR], x, y, size);              // transparent sprites sit on a floor tile
    if (t == TILE_TRAP) drawSprite(tex[TX_TRAP], x, y, size);
    else if (t == TILE_GOLD) drawSprite(tex[TX_GOLD], x, y, size);
    else if (t == TILE_POTION) drawSprite(tex[TX_POTION], x, y, size);
    else if (t == TILE_MONSTER) drawSprite(tex[TX_MONSTER], x, y, size);
}

void drawLabel(const string& text, int x, int y, int size, Color color) {
    DrawText(text.c_str(), x, y, size, color);
}

void drawCentered(const string& text, int centerX, int y, int size, Color color) {
    DrawText(text.c_str(), centerX - MeasureText(text.c_str(), size) / 2, y, size, color);
}

void drawHpBar(int x, int y, int w, int h, int hp, int maxHp) {
    int safeHp = (hp < 0) ? 0 : hp;
    int percent = safeHp * 100 / maxHp;
    Color fill = (percent <= 25) ? RED : (percent <= 50 ? ORANGE : GREEN);
    DrawRectangle(x, y, w, h, DARKGRAY);
    DrawRectangle(x, y, safeHp * w / maxHp, h, fill);
    DrawRectangleLines(x, y, w, h, RAYWHITE);
}

void drawHud(const Hero& hero, const string& mapName, Difficulty diff, int winW) {
    Color panel = { 18, 18, 26, 255 };
    DrawRectangle(0, 0, winW, HUD_HEIGHT, panel);
    drawLabel("Hero: " + hero.name + "    Map: " + mapName + "    Difficulty: " + difficultyName(diff), 12, 6, 18, RAYWHITE);
    drawLabel("HP", 12, 34, 18, RAYWHITE);
    drawHpBar(40, 36, 200, 16, hero.hp, hero.maxHp);
    drawLabel(to_string(hero.hp < 0 ? 0 : hero.hp) + "/" + to_string(hero.maxHp), 248, 34, 18, RAYWHITE);
    drawLabel("Gold: " + to_string(hero.gold), 350, 34, 18, YELLOW);
    drawLabel("Potions: " + to_string(hero.potions), 460, 34, 18, PINK);
    drawLabel("Kills: " + to_string(hero.kills), 590, 34, 18, RAYWHITE);
    drawLabel("Turns: " + to_string(hero.turns), 690, 34, 18, RAYWHITE);
}

void drawStatusBar(const string& message, int winW, int winH) {
    Color panel = { 18, 18, 26, 255 };
    DrawRectangle(0, winH - STATUS_HEIGHT, winW, STATUS_HEIGHT, panel);
    drawLabel(message, 12, winH - STATUS_HEIGHT + 10, 20, RAYWHITE);
    string hint = "WASD/Arrows move | H potion | Q/Esc quit";
    drawLabel(hint, winW - MeasureText(hint.c_str(), 14) - 12, winH - STATUS_HEIGHT + 13, 14, GRAY);
}

void drawMap(Texture2D tex[], const DungeonMap& map, const Hero& hero, int tile, int offX, int offY) {
    for (int r = 0; r < map.rows; r++)
        for (int c = 0; c < map.cols; c++)
            drawTile(tex, map.grid[r][c], offX + c * tile, offY + r * tile, tile);
    drawSprite(tex[TX_HERO], offX + hero.col * tile, offY + hero.row * tile, tile);
}

// outcome: -1 = fight running, otherwise the final result is shown with an ENTER prompt
void drawCombatModal(Texture2D tex[], const Hero& hero, const Monster& m, const Monster& start,
                     const vector<string>& log, int outcome, int winW, int winH) {
    Color dim = { 0, 0, 0, 170 }, box = { 20, 20, 30, 255 };
    int bw = 600, bh = 380, bx = (winW - bw) / 2, by = (winH - bh) / 2, cx = winW / 2;
    DrawRectangle(0, 0, winW, winH, dim);
    DrawRectangle(bx, by, bw, bh, box);
    DrawRectangleLines(bx, by, bw, bh, RAYWHITE);
    drawCentered("COMBAT", cx, by + 10, 24, YELLOW);
    drawSprite(tex[TX_HERO], bx + 50, by + 50, 96);
    drawSprite(tex[TX_MONSTER], bx + bw - 146, by + 50, 96);
    drawCentered("VS", cx, by + 80, 30, RAYWHITE);
    drawCentered(hero.name, bx + 98, by + 150, 18, RAYWHITE);
    drawCentered(m.name, bx + bw - 98, by + 150, 18, RAYWHITE);
    drawHpBar(bx + 20, by + 176, 156, 14, hero.hp, hero.maxHp);
    drawHpBar(bx + bw - 176, by + 176, 156, 14, m.hp, start.hp);
    drawCentered(to_string(hero.hp < 0 ? 0 : hero.hp) + "/" + to_string(hero.maxHp), bx + 98, by + 194, 16, RAYWHITE);
    drawCentered(to_string(m.hp < 0 ? 0 : m.hp) + "/" + to_string(start.hp), bx + bw - 98, by + 194, 16, RAYWHITE);
    for (int i = 0; i < (int)log.size(); i++)
        drawLabel(log[i], bx + 24, by + 226 + i * 22, 18, (i == (int)log.size() - 1) ? RAYWHITE : GRAY);
    if (outcome == -1) {
        drawCentered("1 Attack   2 Heavy Attack   3 Potion (" + to_string(hero.potions) + ")   4 Flee",
                     cx, by + bh - 30, 18, SKYBLUE);
    } else {
        string end = (outcome == 1) ? "Victory!" : (outcome == 2) ? "You fled." : "You have fallen...";
        drawCentered(end + "  Press ENTER to continue", cx, by + bh - 30, 18, YELLOW);
    }
}

// reads W/A/S/D or arrow keys; returns true when a direction was pressed
bool readDirection(int& dRow, int& dCol) {
    dRow = 0;
    dCol = 0;
    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) dRow = -1;
    else if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) dRow = 1;
    else if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) dCol = -1;
    else if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) dCol = 1;
    return dRow != 0 || dCol != 0;
}

void showEndScreen(const Hero& hero, const string& result, int winW, int winH) {
    Color bg = { 14, 14, 20, 255 };
    int cx = winW / 2, cy = winH / 2;
    while (!WindowShouldClose() && !IsKeyPressed(KEY_ENTER) && !IsKeyPressed(KEY_ESCAPE)) {
        BeginDrawing();
        ClearBackground(bg);
        if (result == "Escaped") drawCentered("VICTORY!", cx, cy - 110, 56, GREEN);
        else if (result == "Fallen") drawCentered("YOU DIED", cx, cy - 110, 56, RED);
        else drawCentered("YOU LEFT THE DUNGEON", cx, cy - 110, 44, ORANGE);
        drawCentered(hero.name + " - " + to_string(hero.gold) + " gold, " + to_string(hero.kills) + " kills, "
                     + to_string(hero.turns) + " turns", cx, cy - 20, 24, RAYWHITE);
        drawCentered("Press ENTER or ESC to return to menu", cx, cy + 50, 22, GRAY);
        EndDrawing();
    }
}

void playGame(vector<DungeonMap>& maps, vector<Monster>& monsters, vector<ScoreRecord>& scores) {
    cout << "\n  ===== CHOOSE YOUR DUNGEON =====" << endl;
    listMapNames(maps);
    int pick = getValidInt("  Map number: ", 1, (int)maps.size()) - 1;
    string reason;
    if (!validateMapPlayable(maps[pick], reason)) {
        cout << "  This map is not playable: " << reason << endl;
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
            if (play.grid[r][c] == TILE_START) { hero.row = r; hero.col = c; }

    // window size: small maps get bigger tiles, big maps use 32px tiles
    int tile = (play.cols <= 29 && play.rows <= 14) ? 48 : 32;
    int winW = play.cols * tile, winH = play.rows * tile + HUD_HEIGHT + STATUS_HEIGHT;
    if (winW < MIN_WIN_W) winW = MIN_WIN_W;
    if (winH < MIN_WIN_H) winH = MIN_WIN_H;
    int offX = (winW - play.cols * tile) / 2;
    int offY = HUD_HEIGHT + (winH - HUD_HEIGHT - STATUS_HEIGHT - play.rows * tile) / 2;

    SetTraceLogLevel(LOG_WARNING);
    InitWindow(winW, winH, "Dungeon Crawler - Sprite Edition");
    SetExitKey(KEY_NULL);                       // ESC is handled by the game, not by raylib
    SetTargetFPS(60);
    Texture2D tex[TX_COUNT];
    if (!loadTextures(tex)) {
        cout << "  Run the game from the folder that contains the assets folder." << endl;
        unloadTextures(tex);
        CloseWindow();
        freeGrid(play.grid, play.rows);
        return;
    }

    Color background = { 14, 14, 20, 255 };
    string message = "Find the exit (E) alive!", result = "Quit";
    bool running = true, inCombat = false;
    int combatOutcome = -1, oldRow = hero.row, oldCol = hero.col;
    Monster current = makeMonster(0, "Stray Rat", 15, 4, 5), startState = current;
    vector<string> log;

    while (running && !WindowShouldClose()) {
        if (inCombat) {
            if (combatOutcome == -1) {
                int choice = 0;
                if (IsKeyPressed(KEY_ONE)) choice = 1;
                else if (IsKeyPressed(KEY_TWO)) choice = 2;
                else if (IsKeyPressed(KEY_THREE)) choice = 3;
                else if (IsKeyPressed(KEY_FOUR)) choice = 4;
                if (choice != 0) combatOutcome = combatAction(hero, current, choice, log);
            } else if (IsKeyPressed(KEY_ENTER)) {
                if (combatOutcome == 1) { play.grid[hero.row][hero.col] = TILE_FLOOR; message = "Monster slain."; }
                else if (combatOutcome == 2) { hero.row = oldRow; hero.col = oldCol; message = "You retreated."; }
                else { result = "Fallen"; running = false; }
                inCombat = false;
            }
        } else if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_ESCAPE)) {
            running = false;
        } else if (IsKeyPressed(KEY_H)) {
            if (hero.potions > 0 && hero.hp < hero.maxHp) { drinkPotion(hero); message = "You drink a potion (+30 HP)."; }
            else message = "No potion to drink (or HP already full).";
        } else {
            int dRow = 0, dCol = 0;
            if (readDirection(dRow, dCol)) {
                int nr = hero.row + dRow, nc = hero.col + dCol;
                if (nr < 0 || nr >= play.rows || nc < 0 || nc >= play.cols || play.grid[nr][nc] == TILE_WALL) {
                    message = "A wall blocks the way.";
                } else {
                    oldRow = hero.row;
                    oldCol = hero.col;
                    hero.row = nr;
                    hero.col = nc;
                    hero.turns++;
                    message = "";
                    char t = play.grid[nr][nc];
                    if (t == TILE_TRAP) {
                        int damage = 6 + (int)diff * 4;
                        hero.hp -= damage;
                        message = "A trap springs! You lose " + to_string(damage) + " HP.";
                    } else if (t == TILE_GOLD) {
                        hero.gold += 10 + rand() % 16;
                        play.grid[nr][nc] = TILE_FLOOR;
                        message = "You pick up gold!";
                    } else if (t == TILE_POTION) {
                        hero.potions++;
                        play.grid[nr][nc] = TILE_FLOOR;
                        message = "You found a healing potion!";
                    } else if (t == TILE_MONSTER) {
                        if (!monsters.empty()) current = monsters[rand() % monsters.size()];
                        int scale = 100 + ((int)diff - 1) * 30;       // harder levels = stronger monsters
                        current.hp = current.hp * scale / 100;
                        current.attack = current.attack * scale / 100;
                        startState = current;
                        log.clear();
                        addLog(log, current.name + " blocks your path!");
                        inCombat = true;
                        combatOutcome = -1;
                    } else if (t == TILE_EXIT) {
                        result = "Escaped";
                        running = false;
                    }
                    if (hero.hp <= 0) { result = "Fallen"; running = false; }
                }
            }
        }

        BeginDrawing();
        ClearBackground(background);
        drawMap(tex, play, hero, tile, offX, offY);
        drawHud(hero, play.name, diff, winW);
        drawStatusBar(message, winW, winH);
        if (inCombat) drawCombatModal(tex, hero, current, startState, log, combatOutcome, winW, winH);
        EndDrawing();
    }
    if (!WindowShouldClose()) showEndScreen(hero, result, winW, winH);
    unloadTextures(tex);
    CloseWindow();
    freeGrid(play.grid, play.rows);

    scores.push_back(makeScore(hero.name, hero.gold, hero.turns, (int)diff, result));
    if (saveScores(scores)) cout << "\n  Result: " << result << ". Score saved to the Hall of Fame." << endl;
}

void showHowToPlay() {
    cout << "\n  ===== HOW TO PLAY =====\n  Reach the exit E alive with as much gold as you can.\n\n"
         << "  Controls : W A S D or arrows = move, H = drink potion, Q / Esc = quit run\n"
         << "  Combat   : 1 Attack, 2 Heavy attack (bigger hit, can miss), 3 Potion, 4 Flee\n"
         << "  Levels   : Easy / Medium / Hard (tougher monsters, less HP, nastier traps)\n\n"
         << "  Map tiles (as shown in Map Studio):\n"
         << "  # wall      S start     E exit\n"
         << "  T trap      G gold      P potion    M monster\n"
         << "  The game itself opens in its own window with pixel-art sprites.\n";
}

int main() {
    srand((unsigned int)time(NULL));
    vector<Monster> monsters;
    vector<DungeonMap> maps;
    vector<ScoreRecord> scores;
    initDefaultData(monsters, maps, scores);
    bool running = true;
    while (running) {
        cout << "\n  ======= DUNGEON CRAWLER (SPRITE EDITION) =======\n  1. Play game\n  2. Map Studio\n"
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
