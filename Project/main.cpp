/*
=========================================================================
    CODE SIMILARITY CHECKER
    C++ Assignment Plagiarism & Audit System

    Programming Fundamentals - Semester Project (Group of 4)

    Member 1 : Data & File Management        (PART 1)
    Member 2 : Code Cleaner                  (PART 2)
    Member 3 : Structure Normalizer          (PART 3)
    Member 4 : Comparison Engine, Audit View
               & Main Menu                   (PART 4)

    How to compile :  g++ main.cpp -o checker
    How to run     :  ./checker      (run it from the Project folder so
                                      it can find registry.txt)
=========================================================================
*/

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;


// =======================================================================
// =======================================================================
//  PART 1 : DATA & FILE MANAGEMENT                         (Member 1)
//
//  - All structs and the enum used by the whole program
//  - Loading registry.txt / audit_cases.txt when the program starts
//  - Saving both files after every change
//  - Safe input helpers (so letters in a number menu never crash it)
//  - Add, display and delete student submissions
// =======================================================================
// =======================================================================

// Limits for our arrays.
const int MAX_SUBS = 50;            // the most submissions we can store
const int MAX_CASES = 1225;         // 50 * 49 / 2 = every possible pair
const int MAX_ID_LENGTH = 10;       // longest student ID we allow
const int MAX_NAME_LENGTH = 25;     // longest student name we allow

// Names of the two text files we use.
const string REGISTRY_FILE = "registry.txt";
const string CASES_FILE = "audit_cases.txt";

// The review status of one flagged pair (an audit case).
enum ReviewStatus
{
    PENDING,      // nobody has checked it yet
    CLEARED,      // teacher looked at it, it is not plagiarism
    CONFIRMED     // teacher looked at it, it IS plagiarism
};

// One student's submission record.
struct Submission
{
    string studentId;
    string studentName;
    string fileName;        // path to the student's .cpp file
};

// One flagged pair of students.
struct AuditCase
{
    string firstId;
    string secondId;
    double similarity;      // -1 means it was not scanned yet in this run
    ReviewStatus status;
};


// Prints a normal line of 70 dashes.
void printLine()
{
    for (int i = 0; i < 70; i++)
    {
        cout << "-";
    }
    cout << endl;
}

// FUNCTION OVERLOADING: same name as above, but here we choose
// how long the line is and which symbol it uses.
void printLine(int length, char symbol)
{
    for (int i = 0; i < length; i++)
    {
        cout << symbol;
    }
    cout << endl;
}

// Removes spaces, tabs and \r from the start and the end of a string.
string trimSpaces(string text)
{
    int start = 0;
    int finish = text.length();
    finish = finish - 1;

    while (start <= finish && (text[start] == ' ' || text[start] == '\t' ||
                               text[start] == '\r' || text[start] == '\n'))
    {
        start++;
    }
    while (finish >= start && (text[finish] == ' ' || text[finish] == '\t' ||
                               text[finish] == '\r' || text[finish] == '\n'))
    {
        finish--;
    }

    if (start > finish)
    {
        return "";
    }
    return text.substr(start, finish - start + 1);
}

// Changes every capital letter in the text to a small letter.
string toLowerText(string text)
{
    int len = text.length();
    for (int i = 0; i < len; i++)
    {
        if (text[i] >= 'A' && text[i] <= 'Z')
        {
            text[i] = text[i] + 32;
        }
    }
    return text;
}

// Returns true if the character is a digit from 0 to 9.
bool isDigitChar(char c)
{
    if (c >= '0' && c <= '9')
    {
        return true;
    }
    return false;
}

// Returns true only if every character of the text is a digit.
bool isAllDigits(string text)
{
    int len = text.length();
    if (len == 0)
    {
        return false;
    }
    for (int i = 0; i < len; i++)
    {
        if (!isDigitChar(text[i]))
        {
            return false;
        }
    }
    return true;
}

// Turns a text like "123" into the number 123.
// (We only call this after checking isAllDigits.)
int textToNumber(string text)
{
    int number = 0;
    int len = text.length();
    for (int i = 0; i < len; i++)
    {
        number = number * 10 + (text[i] - '0');
    }
    return number;
}

// Returns true if the character appears anywhere in the text.
bool containsChar(string text, char symbol)
{
    int len = text.length();
    for (int i = 0; i < len; i++)
    {
        if (text[i] == symbol)
        {
            return true;
        }
    }
    return false;
}

// Shows a prompt and reads one full line from the keyboard.
// If the input stream is closed (for example Ctrl+Z / Ctrl+D) it
// returns "0", which every part of the program treats as "cancel".
string readLine(string prompt)
{
    string input = "";
    cout << prompt;
    if (!getline(cin, input))
    {
        cout << endl;
        return "0";
    }
    return trimSpaces(input);
}

// Keeps asking until the user types a whole number between low and high.
// We read the whole line as text first, so typing letters like "abc"
// can never break cin or make the program loop forever.
int readNumber(string prompt, int low, int high)
{
    string input;
    int number = 0;
    bool valid = false;

    do
    {
        cout << prompt;
        if (!getline(cin, input))
        {
            // input stream closed, give back the lowest choice (cancel)
            cout << endl;
            return low;
        }
        input = trimSpaces(input);

        if (input == "")
        {
            cout << "  Please type a number." << endl;
        }
        else if (input.length() > 6)
        {
            cout << "  That number is too long." << endl;
        }
        else if (!isAllDigits(input))
        {
            cout << "  Invalid input! Please type digits only." << endl;
        }
        else
        {
            number = textToNumber(input);
            if (number < low || number > high)
            {
                cout << "  Please enter a number from " << low
                     << " to " << high << "." << endl;
            }
            else
            {
                valid = true;
            }
        }
    } while (!valid);

    return number;
}

// Asks a yes/no question and keeps asking until it gets y or n.
bool askYesNo(string question)
{
    string answer;
    bool gotAnswer = false;
    bool result = false;

    while (!gotAnswer)
    {
        answer = toLowerText(readLine(question));
        if (answer == "y" || answer == "yes")
        {
            result = true;
            gotAnswer = true;
        }
        else if (answer == "n" || answer == "no" || answer == "0")
        {
            result = false;
            gotAnswer = true;
        }
        else
        {
            cout << "  Please type y or n." << endl;
        }
    }
    return result;
}

// Waits for the user to press Enter so they can read the screen.
void waitForEnter()
{
    string dummy;
    cout << endl << "Press Enter to go back to the menu...";
    getline(cin, dummy);
}

// Turns the enum value into text so we can print or save it.
string statusToText(ReviewStatus status)
{
    switch (status)
    {
    case PENDING:
        return "Pending";
    case CLEARED:
        return "Cleared";
    case CONFIRMED:
        return "Confirmed";
    }
    return "Pending";
}

// Turns saved text back into the enum value.
ReviewStatus textToStatus(string text)
{
    text = toLowerText(trimSpaces(text));
    if (text == "cleared")
    {
        return CLEARED;
    }
    else if (text == "confirmed")
    {
        return CONFIRMED;
    }
    return PENDING;
}

// Splits a line like "s101|Ali|file.cpp" at every '|' sign.
// The pieces go into the parts array. Returns how many pieces there were.
int splitByBar(string line, string parts[], int maxParts)
{
    int partCount = 0;
    string current = "";
    int len = line.length();

    for (int i = 0; i < len; i++)
    {
        if (line[i] == '|')
        {
            if (partCount < maxParts)
            {
                parts[partCount] = trimSpaces(current);
            }
            partCount++;
            current = "";
        }
        else
        {
            current += line[i];
        }
    }

    // the last piece after the final '|'
    if (partCount < maxParts)
    {
        parts[partCount] = trimSpaces(current);
    }
    partCount++;

    return partCount;
}

// Checks if a file can actually be opened for reading.
bool fileCanOpen(string fileName)
{
    ifstream testFile(fileName.c_str());
    if (testFile.is_open())
    {
        testFile.close();
        return true;
    }
    return false;
}

// Checks if the file name ends with ".cpp" (small or capital letters).
bool endsWithCpp(string fileName)
{
    int len = fileName.length();
    if (len < 5)
    {
        return false;
    }
    string lastFour = toLowerText(fileName.substr(len - 4, 4));
    if (lastFour == ".cpp")
    {
        return true;
    }
    return false;
}

// INSERTION SORT: keeps the submissions in order of Student ID
// (so that we can use binary search on them).
void sortSubmissionsById(Submission subs[], int count)
{
    for (int i = 1; i < count; i++)
    {
        Submission current = subs[i];
        int j = i - 1;

        // move bigger IDs one place to the right
        while (j >= 0 && subs[j].studentId > current.studentId)
        {
            subs[j + 1] = subs[j];
            j--;
        }
        subs[j + 1] = current;
    }
}

// BINARY SEARCH: finds a student ID in the sorted array.
// Returns the index, or -1 if the ID is not there.
int findSubmission(Submission subs[], int count, string id)
{
    int low = 0;
    int high = count - 1;

    while (low <= high)
    {
        int middle = (low + high) / 2;

        if (subs[middle].studentId == id)
        {
            return middle;
        }
        else if (subs[middle].studentId < id)
        {
            low = middle + 1;
        }
        else
        {
            high = middle - 1;
        }
    }
    return -1;
}

// Writes all submissions into registry.txt (one per line).
bool saveRegistry(Submission subs[], int count)
{
    ofstream outFile(REGISTRY_FILE.c_str());
    if (!outFile.is_open())
    {
        cout << "  ERROR: could not save " << REGISTRY_FILE << "!" << endl;
        return false;
    }

    for (int i = 0; i < count; i++)
    {
        outFile << subs[i].studentId << "|" << subs[i].studentName
                << "|" << subs[i].fileName << endl;
    }
    outFile.close();
    return true;
}

// Writes all audit cases into audit_cases.txt (one per line).
bool saveCases(AuditCase cases[], int caseCount)
{
    ofstream outFile(CASES_FILE.c_str());
    if (!outFile.is_open())
    {
        cout << "  ERROR: could not save " << CASES_FILE << "!" << endl;
        return false;
    }

    for (int i = 0; i < caseCount; i++)
    {
        outFile << cases[i].firstId << "|" << cases[i].secondId
                << "|" << statusToText(cases[i].status) << endl;
    }
    outFile.close();
    return true;
}

// Reads registry.txt when the program starts.
// If the file does not exist, we create a new empty one.
void loadRegistry(Submission subs[], int &count)
{
    count = 0;
    ifstream inFile(REGISTRY_FILE.c_str());

    if (!inFile.is_open())
    {
        ofstream newFile(REGISTRY_FILE.c_str());
        newFile.close();
        cout << "  " << REGISTRY_FILE
             << " was not found, so a new empty one was created." << endl;
        return;
    }

    string line;
    string parts[3];
    int lineNumber = 0;

    while (getline(inFile, line))
    {
        lineNumber++;
        line = trimSpaces(line);

        if (line != "")
        {
            int pieces = splitByBar(line, parts, 3);

            if (count >= MAX_SUBS)
            {
                cout << "  Warning: registry is full, line " << lineNumber
                     << " was skipped." << endl;
            }
            else if (pieces != 3 || parts[0] == "" || parts[1] == "" || parts[2] == "")
            {
                cout << "  Warning: line " << lineNumber
                     << " of registry.txt is damaged and was skipped." << endl;
            }
            else
            {
                string id = toLowerText(parts[0]);

                // linear check for duplicates (array is not sorted yet)
                bool duplicate = false;
                for (int i = 0; i < count; i++)
                {
                    if (subs[i].studentId == id)
                    {
                        duplicate = true;
                    }
                }

                if (duplicate)
                {
                    cout << "  Warning: duplicate ID " << id << " on line "
                         << lineNumber << " was skipped." << endl;
                }
                else
                {
                    subs[count].studentId = id;
                    subs[count].studentName = parts[1];
                    subs[count].fileName = parts[2];
                    count++;
                }
            }
        }
    }
    inFile.close();

    sortSubmissionsById(subs, count);
    cout << "  Loaded " << count << " submission(s) from " << REGISTRY_FILE << endl;
}

// Reads audit_cases.txt when the program starts (keeps old review results).
void loadCases(AuditCase cases[], int &caseCount)
{
    caseCount = 0;
    ifstream inFile(CASES_FILE.c_str());

    if (!inFile.is_open())
    {
        ofstream newFile(CASES_FILE.c_str());
        newFile.close();
        cout << "  " << CASES_FILE
             << " was not found, so a new empty one was created." << endl;
        return;
    }

    string line;
    string parts[3];

    while (getline(inFile, line))
    {
        line = trimSpaces(line);

        if (line != "" && caseCount < MAX_CASES)
        {
            int pieces = splitByBar(line, parts, 3);
            if (pieces == 3 && parts[0] != "" && parts[1] != "")
            {
                cases[caseCount].firstId = toLowerText(parts[0]);
                cases[caseCount].secondId = toLowerText(parts[1]);
                cases[caseCount].similarity = -1.0;   // not scanned yet
                cases[caseCount].status = textToStatus(parts[2]);
                caseCount++;
            }
        }
    }
    inFile.close();
    cout << "  Loaded " << caseCount << " audit case(s) from " << CASES_FILE << endl;
}

// Removes every audit case that mentions this student ID.
// Returns how many cases were removed.
int removeCasesForStudent(AuditCase cases[], int &caseCount, string id)
{
    int removed = 0;
    int i = 0;

    while (i < caseCount)
    {
        if (cases[i].firstId == id || cases[i].secondId == id)
        {
            // shift everything after it one place to the left
            for (int j = i; j < caseCount - 1; j++)
            {
                cases[j] = cases[j + 1];
            }
            caseCount--;
            removed++;
        }
        else
        {
            i++;
        }
    }
    return removed;
}

// MENU OPTION 1: Add a new student submission.
void addSubmission(Submission subs[], int &count)
{
    cout << endl;
    printLine(70, '=');
    cout << "  ADD STUDENT SUBMISSION        (type 0 at any time to cancel)" << endl;
    printLine(70, '=');

    if (count >= MAX_SUBS)
    {
        cout << "  Sorry, the registry is full (" << MAX_SUBS << " submissions)." << endl;
        return;
    }

    string id, name, fileName;
    bool ok = false;

    // ---- Student ID ----
    do
    {
        id = toLowerText(readLine("  Enter Student ID (e.g. s106): "));
        if (id == "0")
        {
            cout << "  Cancelled." << endl;
            return;
        }

        if (id == "")
        {
            cout << "  ID cannot be empty." << endl;
        }
        else if (id.length() > MAX_ID_LENGTH)
        {
            cout << "  ID is too long (max " << MAX_ID_LENGTH << " characters)." << endl;
        }
        else if (containsChar(id, ' ') || containsChar(id, '|'))
        {
            cout << "  ID cannot contain spaces or the | sign." << endl;
        }
        else if (findSubmission(subs, count, id) != -1)
        {
            cout << "  A submission with ID " << id << " already exists!" << endl;
        }
        else
        {
            ok = true;
        }
    } while (!ok);

    // ---- Student name ----
    ok = false;
    do
    {
        name = readLine("  Enter Student Name: ");
        if (name == "0")
        {
            cout << "  Cancelled." << endl;
            return;
        }

        if (name == "")
        {
            cout << "  Name cannot be empty." << endl;
        }
        else if (name.length() > MAX_NAME_LENGTH)
        {
            cout << "  Name is too long (max " << MAX_NAME_LENGTH << " characters)." << endl;
        }
        else if (containsChar(name, '|'))
        {
            cout << "  Name cannot contain the | sign." << endl;
        }
        else
        {
            ok = true;
        }
    } while (!ok);

    // ---- .cpp file path ----
    ok = false;
    do
    {
        fileName = readLine("  Enter path of the .cpp file (e.g. samples/s106.cpp): ");
        if (fileName == "0")
        {
            cout << "  Cancelled." << endl;
            return;
        }

        if (fileName == "")
        {
            cout << "  File path cannot be empty." << endl;
        }
        else if (containsChar(fileName, '|'))
        {
            cout << "  File path cannot contain the | sign." << endl;
        }
        else if (!endsWithCpp(fileName))
        {
            cout << "  The file must be a .cpp file." << endl;
        }
        else if (!fileCanOpen(fileName))
        {
            cout << "  Could not open \"" << fileName << "\". Check the path and try again." << endl;
        }
        else
        {
            ok = true;
        }
    } while (!ok);

    // ---- store it, keep the array sorted, save ----
    subs[count].studentId = id;
    subs[count].studentName = name;
    subs[count].fileName = fileName;
    count++;

    sortSubmissionsById(subs, count);

    if (saveRegistry(subs, count))
    {
        cout << endl << "  Submission " << id << " added and saved to "
             << REGISTRY_FILE << "." << endl;
    }
}

// MENU OPTION 2: Show every submission in a table.
void displaySubmissions(Submission subs[], int count)
{
    cout << endl;
    printLine(78, '=');
    cout << "  ALL SUBMISSIONS  (" << count << " total)" << endl;
    printLine(78, '=');

    if (count == 0)
    {
        cout << "  No submissions yet. Use option 1 to add one." << endl;
        return;
    }

    cout << left << setw(5) << "No." << setw(12) << "ID" << setw(27) << "Name"
         << setw(25) << "File" << "File OK?" << endl;
    printLine(78, '-');

    for (int i = 0; i < count; i++)
    {
        cout << left << setw(5) << (i + 1) << setw(12) << subs[i].studentId
             << setw(27) << subs[i].studentName << setw(25) << subs[i].fileName;

        if (fileCanOpen(subs[i].fileName))
        {
            cout << "Yes" << endl;
        }
        else
        {
            cout << "MISSING" << endl;
        }
    }
    printLine(78, '-');
}

// MENU OPTION 6: Delete a submission record (the .cpp file itself is kept).
void deleteSubmission(Submission subs[], int &count, AuditCase cases[], int &caseCount)
{
    cout << endl;
    printLine(70, '=');
    cout << "  DELETE SUBMISSION RECORD" << endl;
    printLine(70, '=');

    if (count == 0)
    {
        cout << "  There is nothing to delete." << endl;
        return;
    }

    string id = toLowerText(readLine("  Enter Student ID to delete (0 to cancel): "));
    if (id == "0")
    {
        cout << "  Cancelled." << endl;
        return;
    }

    int index = findSubmission(subs, count, id);
    if (index == -1)
    {
        cout << "  No submission found with ID \"" << id << "\"." << endl;
        return;
    }

    cout << "  Found: " << subs[index].studentId << " - " << subs[index].studentName
         << " (" << subs[index].fileName << ")" << endl;

    if (!askYesNo("  Are you sure you want to delete this record? (y/n): "))
    {
        cout << "  Delete cancelled." << endl;
        return;
    }

    // shift everything after it one place to the left
    for (int i = index; i < count - 1; i++)
    {
        subs[i] = subs[i + 1];
    }
    count--;

    int removed = removeCasesForStudent(cases, caseCount, id);

    saveRegistry(subs, count);
    saveCases(cases, caseCount);

    cout << "  Record " << id << " deleted";
    if (removed > 0)
    {
        cout << " (and " << removed << " related audit case(s))";
    }
    cout << ". Changes saved." << endl;
}


// =======================================================================
// =======================================================================
//  PART 2 : CODE CLEANER                                   (Member 2)
//
//  reads a student's .cpp file from disk and cleans it:
//    - removes  // single line comments
//    - removes  /* multi line comments */
//    - squeezes extra spaces / tabs, removes blank lines
//    - removes #include lines and "using namespace std;"
//      (every program has them, so they prove nothing)
// =======================================================================
// =======================================================================

const int MAX_LINES = 500;      // most lines we keep from one file

/* reads the whole file into one big string, keeping the new lines */
string read_file_text(string file_name, bool &opened)
{
    string all_text = "";
    string one_line;
    ifstream code_file(file_name.c_str());

    if (!code_file.is_open())
    {
        opened = false;
        return "";
    }

    opened = true;
    while (getline(code_file, one_line))
    {
        all_text += one_line;
        all_text += '\n';
    }
    code_file.close();
    return all_text;
}

/* goes through the code one character at a time and drops comments.
   we also remember if we are inside "quotes" or 'quotes', because a
   // inside a string is NOT a comment                                */
string remove_comments(string code)
{
    string result = "";
    int len = code.length();
    int pos = 0;
    bool in_string = false;
    bool in_char = false;

    while (pos < len)
    {
        char ch = code[pos];
        char next_ch = ' ';
        if (pos + 1 < len)
        {
            next_ch = code[pos + 1];
        }

        if (in_string || in_char)
        {
            /* inside quotes: copy everything exactly */
            result += ch;
            if (ch == '\\' && pos + 1 < len)
            {
                result += next_ch;      /* copy escaped char like \" too */
                pos = pos + 2;
            }
            else
            {
                if (in_string && ch == '"')
                {
                    in_string = false;
                }
                else if (in_char && ch == '\'')
                {
                    in_char = false;
                }
                else if (ch == '\n')
                {
                    in_string = false;  /* broken quote, stop at end of line */
                    in_char = false;
                }
                pos++;
            }
        }
        else if (ch == '/' && next_ch == '/')
        {
            /* single line comment: skip until end of the line */
            while (pos < len && code[pos] != '\n')
            {
                pos++;
            }
        }
        else if (ch == '/' && next_ch == '*')
        {
            /* multi line comment: skip until the closing star-slash */
            pos = pos + 2;
            while (pos < len && !(code[pos] == '*' && pos + 1 < len && code[pos + 1] == '/'))
            {
                if (code[pos] == '\n')
                {
                    result += '\n';     /* keep line breaks */
                }
                pos++;
            }
            pos = pos + 2;
            result += ' ';              /* so a/ * * /b does not become ab */
        }
        else
        {
            if (ch == '"')
            {
                in_string = true;
            }
            else if (ch == '\'')
            {
                in_char = true;
            }
            result += ch;
            pos++;
        }
    }
    return result;
}

/* turns tabs into spaces, many spaces into one, and trims the ends */
string squeeze_spaces(string line)
{
    string result = "";
    bool last_was_space = false;
    int len = line.length();

    for (int pos = 0; pos < len; pos++)
    {
        char ch = line[pos];
        if (ch == '\t' || ch == '\r')
        {
            ch = ' ';
        }

        if (ch == ' ')
        {
            if (!last_was_space)
            {
                result += ' ';
            }
            last_was_space = true;
        }
        else
        {
            result += ch;
            last_was_space = false;
        }
    }
    return trimSpaces(result);
}

/* lines that every program has, so we ignore them */
bool is_boilerplate_line(string line)
{
    if (line.length() > 0 && line[0] == '#')
    {
        return true;           /* #include <iostream> etc. */
    }
    if (line == "using namespace std;")
    {
        return true;
    }
    return false;
}

/* cleans every line and drops the blank / boilerplate ones */
string clean_whitespace(string code)
{
    string result = "";
    string current_line = "";
    int len = code.length();

    for (int pos = 0; pos <= len; pos++)
    {
        /* pos == len means "end of the file", treat it like a new line */
        if (pos == len || code[pos] == '\n')
        {
            string cleaned = squeeze_spaces(current_line);
            if (cleaned != "" && !is_boilerplate_line(cleaned))
            {
                result += cleaned;
                result += '\n';
            }
            current_line = "";
        }
        else
        {
            current_line += code[pos];
        }
    }
    return result;
}

/* the main job of Part 2: file name in, clean code out */
string get_clean_code(string file_name, bool &opened)
{
    string raw_code = read_file_text(file_name, opened);
    if (!opened)
    {
        return "";
    }
    string no_comments = remove_comments(raw_code);
    return clean_whitespace(no_comments);
}

/* breaks the clean code into separate lines (used for the side-by-side view) */
int split_into_lines(string code, string lines[], int max_lines)
{
    int line_count = 0;
    string current_line = "";
    int len = code.length();

    for (int pos = 0; pos < len; pos++)
    {
        if (code[pos] == '\n')
        {
            if (line_count < max_lines)
            {
                lines[line_count] = current_line;
                line_count++;
            }
            current_line = "";
        }
        else
        {
            current_line += code[pos];
        }
    }

    /* last line if the code did not end with a new line */
    if (current_line != "" && line_count < max_lines)
    {
        lines[line_count] = current_line;
        line_count++;
    }
    return line_count;
}


// =======================================================================
// =======================================================================
//  PART 3 : STRUCTURE NORMALIZER                           (Member 3)
//
//  Breaks clean code into tokens (words and symbols) and then
//  "normalizes" them:
//     keywords like int, for, if, cout  -> kept the same
//     symbols like ( ) { } ; << ==      -> kept the same
//     any other name (variables etc.)   -> VAR
//     numbers like 5 or 3.14            -> NUM
//     text in "double quotes"           -> STR
//     a 'c' character                   -> CHR
//  So renaming "total" to "sum" changes nothing!
// =======================================================================
// =======================================================================

const int MAX_TOKENS = 4000;    // most tokens we keep from one file
const int KEYWORD_COUNT = 52;

const string CPP_KEYWORDS[KEYWORD_COUNT] =
{
    "int", "float", "double", "char", "bool", "void", "long", "short",
    "unsigned", "signed", "const", "string",
    "if", "else", "for", "while", "do", "switch", "case", "default",
    "break", "continue", "return", "goto",
    "true", "false", "struct", "enum", "new", "delete", "sizeof",
    "static", "class", "public", "private",
    "cout", "cin", "endl", "getline", "main", "std", "using",
    "namespace", "include",
    "ifstream", "ofstream", "fstream", "setw", "setprecision", "fixed",
    "NULL", "nullptr"
};

const int OPERATOR_COUNT = 17;

const string TWO_CHAR_OPERATORS[OPERATOR_COUNT] =
{
    "<<", ">>", "<=", ">=", "==", "!=", "&&", "||", "++", "--",
    "+=", "-=", "*=", "/=", "%=", "->", "::"
};

// Holds all normalized tokens of one file.
// The tokens array is made with new and must be freed with delete[].
struct NormalizedFile
{
    string* tokens;
    int tokenCount;
    bool opened;
};

// Step helper: is it a letter a-z or A-Z?
bool isLetterChar(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
    {
        return true;
    }
    return false;
}

// Step helper: can this character be part of a name? (letter, digit or _)
bool isWordChar(char c)
{
    if (isLetterChar(c) || isDigitChar(c) || c == '_')
    {
        return true;
    }
    return false;
}

// Linear search in the keyword list.
bool isKeyword(string word)
{
    for (int idx = 0; idx < KEYWORD_COUNT; idx++)
    {
        if (CPP_KEYWORDS[idx] == word)
        {
            return true;
        }
    }
    return false;
}

// Linear search in the two-character operator list.
bool isTwoCharOperator(string op)
{
    for (int idx = 0; idx < OPERATOR_COUNT; idx++)
    {
        if (TWO_CHAR_OPERATORS[idx] == op)
        {
            return true;
        }
    }
    return false;
}

// Breaks code into tokens and puts them into the tokens array.
// Returns how many tokens were found.
int tokenizeCode(string code, string tokens[], int maxTokens)
{
    int tokenCount = 0;
    int idx = 0;
    int codeLength = code.length();

    while (idx < codeLength && tokenCount < maxTokens)
    {
        char c = code[idx];
        string word = "";

        if (c == ' ' || c == '\n' || c == '\t' || c == '\r')
        {
            // Step 1: spaces are not tokens, just skip them
            idx++;
        }
        else if (isLetterChar(c) || c == '_')
        {
            // Step 2: a word (keyword or a name chosen by the student)
            while (idx < codeLength && isWordChar(code[idx]))
            {
                word += code[idx];
                idx++;
            }
            tokens[tokenCount] = word;
            tokenCount++;
        }
        else if (isDigitChar(c))
        {
            // Step 3: a number like 10 or 3.14
            while (idx < codeLength && (isWordChar(code[idx]) || code[idx] == '.'))
            {
                word += code[idx];
                idx++;
            }
            tokens[tokenCount] = word;
            tokenCount++;
        }
        else if (c == '"' || c == '\'')
        {
            // Step 4: text inside quotes is ONE token
            char quote = c;
            bool closed = false;
            word += c;
            idx++;

            while (idx < codeLength && !closed && code[idx] != '\n')
            {
                word += code[idx];
                if (code[idx] == '\\' && idx + 1 < codeLength)
                {
                    word += code[idx + 1];
                    idx = idx + 2;
                }
                else
                {
                    if (code[idx] == quote)
                    {
                        closed = true;
                    }
                    idx++;
                }
            }
            tokens[tokenCount] = word;
            tokenCount++;
        }
        else
        {
            // Step 5: a symbol. First check for two-character ones like <<
            string pairText = "";
            pairText += c;
            if (idx + 1 < codeLength)
            {
                pairText += code[idx + 1];
            }

            if (pairText.length() == 2 && isTwoCharOperator(pairText))
            {
                tokens[tokenCount] = pairText;
                idx = idx + 2;
            }
            else
            {
                word += c;
                tokens[tokenCount] = word;
                idx++;
            }
            tokenCount++;
        }
    }
    return tokenCount;
}

// Changes one token into its general form (VAR, NUM, STR, CHR or itself).
string normalizeToken(string word)
{
    if (word == "")
    {
        return word;
    }

    char first = word[0];

    if (isLetterChar(first) || first == '_')
    {
        if (isKeyword(word))
        {
            return word;        // keep keywords like int / for / cout
        }
        return "VAR";           // any custom name becomes VAR
    }
    else if (isDigitChar(first))
    {
        return "NUM";
    }
    else if (first == '"')
    {
        return "STR";
    }
    else if (first == '\'')
    {
        return "CHR";
    }
    return word;                // symbols stay the same
}

// Normalizes every token in the array (array is changed in place).
void normalizeAllTokens(string tokens[], int tokenCount)
{
    for (int idx = 0; idx < tokenCount; idx++)
    {
        tokens[idx] = normalizeToken(tokens[idx]);
    }
}

// The main job of Part 3: file name in, normalized tokens out.
// Uses Part 2 (get_clean_code) to clean the file first.
int getNormalizedTokens(string fileName, string tokens[], int maxTokens, bool &opened)
{
    // Step 1: clean the code (Part 2)
    string cleanCode = get_clean_code(fileName, opened);
    if (!opened)
    {
        return 0;
    }

    // Step 2: cut it into tokens
    int tokenCount = tokenizeCode(cleanCode, tokens, maxTokens);

    // Step 3: replace names with VAR etc.
    normalizeAllTokens(tokens, tokenCount);

    return tokenCount;
}

// Normalizes just ONE line and joins the tokens with spaces.
// Example:  "int total = 0;"  ->  "int VAR = NUM ;"
// tokenCount tells the caller how many tokens the line had.
string normalizeLine(string line, int &tokenCount)
{
    string lineTokens[300];
    tokenCount = tokenizeCode(line, lineTokens, 300);
    normalizeAllTokens(lineTokens, tokenCount);

    string joined = "";
    for (int idx = 0; idx < tokenCount; idx++)
    {
        if (idx > 0)
        {
            joined += " ";
        }
        joined += lineTokens[idx];
    }
    return joined;
}


// =======================================================================
// =======================================================================
//  PART 4 : COMPARISON ENGINE, AUDIT VIEW & MAIN MENU      (Member 4)
//
//  - compares every submission with every other one using
//    overlapping "chunks" of normalized tokens
//  - fills the 2D similarity matrix
//  - bubble sorts flagged pairs from highest to lowest
//  - search by student ID, side-by-side view, status update
//  - the main menu loop
// =======================================================================
// =======================================================================

const int CHUNK_SIZE = 8;               // tokens in one chunk
const double FLAG_THRESHOLD = 40.0;     // 40% or more  = flagged (MEDIUM)
const double HIGH_THRESHOLD = 70.0;     // 70% or more  = HIGH risk
const int SNIPPET_LINES = 25;           // lines shown in side-by-side view
const int COLUMN_WIDTH = 33;            // width of one side-by-side column

/*----------------------------------------------------------------------
  Function : getRiskLevel
  Purpose  : turns a similarity percentage into HIGH / MEDIUM / LOW
----------------------------------------------------------------------*/
string getRiskLevel(double percent)
{
    if (percent >= HIGH_THRESHOLD)
    {
        return "HIGH";
    }
    else if (percent >= FLAG_THRESHOLD)
    {
        return "MEDIUM";
    }
    return "LOW";
}

/*----------------------------------------------------------------------
  Function : calculatePercent   (version 1)
  Purpose  : simple percentage  part / total * 100
----------------------------------------------------------------------*/
double calculatePercent(int part, int total)
{
    if (total == 0)
    {
        return 0.0;
    }
    return (part * 100.0) / total;
}

/*----------------------------------------------------------------------
  Function : calculatePercent   (version 2)  <-- FUNCTION OVERLOADING
  Purpose  : percentage for TWO files together:
             (matched chunks of A + matched chunks of B)
             -------------------------------------------- * 100
                  (all chunks of A + all chunks of B)
----------------------------------------------------------------------*/
double calculatePercent(int matchedA, int matchedB, int totalA, int totalB)
{
    return calculatePercent(matchedA + matchedB, totalA + totalB);
}

/*----------------------------------------------------------------------
  Function : countChunks
  Purpose  : how many overlapping chunks a file with tokenCount tokens
             has. Example: 10 tokens, chunk size 8 -> 3 chunks
----------------------------------------------------------------------*/
int countChunks(int tokenCount)
{
    if (tokenCount < CHUNK_SIZE)
    {
        return 0;
    }
    return tokenCount - CHUNK_SIZE + 1;
}

/*----------------------------------------------------------------------
  Function : chunkMatchesAt
  Purpose  : true if the chunk starting at a[startA] is exactly the same
             as the chunk starting at b[startB]
----------------------------------------------------------------------*/
bool chunkMatchesAt(string a[], int startA, string b[], int startB)
{
    for (int k = 0; k < CHUNK_SIZE; k++)
    {
        if (a[startA + k] != b[startB + k])
        {
            return false;
        }
    }
    return true;
}

/*----------------------------------------------------------------------
  Function : chunkFoundIn
  Purpose  : LINEAR SEARCH - looks for the chunk a[startA..] anywhere
             inside file b
----------------------------------------------------------------------*/
bool chunkFoundIn(string a[], int startA, string b[], int countB)
{
    for (int j = 0; j + CHUNK_SIZE <= countB; j++)
    {
        if (chunkMatchesAt(a, startA, b, j))
        {
            return true;
        }
    }
    return false;
}

/*----------------------------------------------------------------------
  Function : countMatchingChunks
  Purpose  : counts how many chunks of file a also appear in file b
----------------------------------------------------------------------*/
int countMatchingChunks(string a[], int countA, string b[], int countB)
{
    int matched = 0;
    for (int i = 0; i + CHUNK_SIZE <= countA; i++)
    {
        if (chunkFoundIn(a, i, b, countB))
        {
            matched++;
        }
    }
    return matched;
}

/*----------------------------------------------------------------------
  Function : compareTokenLists
  Purpose  : gives the similarity percentage of two token lists
----------------------------------------------------------------------*/
double compareTokenLists(string a[], int countA, string b[], int countB)
{
    int chunksA = countChunks(countA);
    int chunksB = countChunks(countB);

    if (chunksA == 0 || chunksB == 0)
    {
        return 0.0;         // a file that is too small cannot be compared
    }

    int matchedA = countMatchingChunks(a, countA, b, countB);
    int matchedB = countMatchingChunks(b, countB, a, countA);

    return calculatePercent(matchedA, matchedB, chunksA, chunksB);
}

/*----------------------------------------------------------------------
  Function : buildSimilarityMatrix
  Purpose  : fills the 2D array matrix[i][j] with the similarity of
             submission i and submission j.
             Uses DYNAMIC MEMORY: one token array per file, made with
             new and freed with delete[] at the end.
----------------------------------------------------------------------*/
void buildSimilarityMatrix(Submission subs[], int count, double matrix[][MAX_SUBS], bool showMessages)
{
    // make one NormalizedFile for every submission
    NormalizedFile* files = new NormalizedFile[count];

    for (int i = 0; i < count; i++)
    {
        files[i].tokens = new string[MAX_TOKENS];
        files[i].tokenCount = getNormalizedTokens(subs[i].fileName, files[i].tokens,
                                                  MAX_TOKENS, files[i].opened);
        if (showMessages)
        {
            cout << "  Reading " << left << setw(25) << subs[i].fileName;
            if (files[i].opened)
            {
                cout << files[i].tokenCount << " tokens" << endl;
            }
            else
            {
                cout << "FILE MISSING (scored as 0%)" << endl;
            }
        }
    }

    // compare every file with every other file
    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < count; j++)
        {
            if (i == j)
            {
                matrix[i][j] = 100.0;                // a file vs itself
            }
            else if (j < i)
            {
                matrix[i][j] = matrix[j][i];         // already worked out
            }
            else if (!files[i].opened || !files[j].opened)
            {
                matrix[i][j] = 0.0;
            }
            else
            {
                matrix[i][j] = compareTokenLists(files[i].tokens, files[i].tokenCount,
                                                 files[j].tokens, files[j].tokenCount);
            }
        }
    }

    // free all the memory we made with new
    for (int i = 0; i < count; i++)
    {
        delete[] files[i].tokens;
    }
    delete[] files;
}

/*----------------------------------------------------------------------
  Function : findCase
  Purpose  : LINEAR SEARCH for the case of two students (any order).
             Returns its index or -1.
----------------------------------------------------------------------*/
int findCase(AuditCase cases[], int caseCount, string idA, string idB)
{
    for (int i = 0; i < caseCount; i++)
    {
        if ((cases[i].firstId == idA && cases[i].secondId == idB) ||
            (cases[i].firstId == idB && cases[i].secondId == idA))
        {
            return i;
        }
    }
    return -1;
}

/*----------------------------------------------------------------------
  Function : sortCasesBySimilarity
  Purpose  : BUBBLE SORT - highest similarity comes first
----------------------------------------------------------------------*/
void sortCasesBySimilarity(AuditCase cases[], int caseCount)
{
    for (int pass = 0; pass < caseCount - 1; pass++)
    {
        bool swapped = false;
        for (int i = 0; i < caseCount - 1 - pass; i++)
        {
            if (cases[i].similarity < cases[i + 1].similarity)
            {
                AuditCase temp = cases[i];
                cases[i] = cases[i + 1];
                cases[i + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped)
        {
            break;          // already sorted, stop early
        }
    }
}

/*----------------------------------------------------------------------
  Function : updateFlaggedCases
  Purpose  : after a scan, makes the new list of flagged pairs
             (similarity >= FLAG_THRESHOLD). Old review statuses are
             kept, new pairs start as Pending. Then sorts and saves.
----------------------------------------------------------------------*/
void updateFlaggedCases(Submission subs[], int count, double matrix[][MAX_SUBS],
                        AuditCase cases[], int &caseCount)
{
    AuditCase* newCases = new AuditCase[MAX_CASES];
    int newCount = 0;

    for (int i = 0; i < count; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (matrix[i][j] >= FLAG_THRESHOLD && newCount < MAX_CASES)
            {
                newCases[newCount].firstId = subs[i].studentId;
                newCases[newCount].secondId = subs[j].studentId;
                newCases[newCount].similarity = matrix[i][j];

                int oldIndex = findCase(cases, caseCount, subs[i].studentId, subs[j].studentId);
                if (oldIndex != -1)
                {
                    newCases[newCount].status = cases[oldIndex].status;
                }
                else
                {
                    newCases[newCount].status = PENDING;
                }
                newCount++;
            }
        }
    }

    // copy the new list back into the real array
    for (int k = 0; k < newCount; k++)
    {
        cases[k] = newCases[k];
    }
    caseCount = newCount;

    delete[] newCases;

    sortCasesBySimilarity(cases, caseCount);
    saveCases(cases, caseCount);
}

/*----------------------------------------------------------------------
  Function : fitToWidth
  Purpose  : cuts text that is too long so tables stay straight
----------------------------------------------------------------------*/
string fitToWidth(string text, int width)
{
    int len = text.length();
    if (len > width)
    {
        return text.substr(0, width - 1) + "~";
    }
    return text;
}

/*----------------------------------------------------------------------
  Function : printMatrix
  Purpose  : prints the 2D similarity table
----------------------------------------------------------------------*/
void printMatrix(Submission subs[], int count, double matrix[][MAX_SUBS])
{
    cout << endl << "  SIMILARITY MATRIX (%)      * = flagged (" << FLAG_THRESHOLD
         << "% or more)" << endl << endl;

    // header row with the IDs
    cout << setw(10) << " ";
    for (int j = 0; j < count; j++)
    {
        cout << right << setw(8) << fitToWidth(subs[j].studentId, 7);
    }
    cout << endl;

    // one row for every student
    for (int i = 0; i < count; i++)
    {
        cout << "  " << left << setw(8) << fitToWidth(subs[i].studentId, 7);
        for (int j = 0; j < count; j++)
        {
            if (i == j)
            {
                cout << right << setw(8) << "--";
            }
            else
            {
                cout << right << setw(7) << fixed << setprecision(1) << matrix[i][j];
                if (matrix[i][j] >= FLAG_THRESHOLD)
                {
                    cout << "*";
                }
                else
                {
                    cout << " ";
                }
            }
        }
        cout << endl;
    }
}

/*----------------------------------------------------------------------
  Function : printFlaggedCases
  Purpose  : prints the (already sorted) list of flagged pairs
----------------------------------------------------------------------*/
void printFlaggedCases(AuditCase cases[], int caseCount)
{
    cout << left << setw(6) << "  No." << setw(12) << "Student A" << setw(12) << "Student B"
         << setw(13) << "Similarity" << setw(9) << "Risk" << "Status" << endl;
    printLine(70, '-');

    for (int k = 0; k < caseCount; k++)
    {
        cout << "  " << left << setw(4) << (k + 1) << setw(12) << cases[k].firstId
             << setw(12) << cases[k].secondId;
        cout << right << setw(6) << fixed << setprecision(1) << cases[k].similarity << "%      ";
        cout << left << setw(9) << getRiskLevel(cases[k].similarity)
             << statusToText(cases[k].status) << endl;
    }
    printLine(70, '-');
}

/*----------------------------------------------------------------------
  Function : runScanAndReport              (MENU OPTION 3)
  Purpose  : scans all files, prints the matrix and the flagged list
----------------------------------------------------------------------*/
void runScanAndReport(Submission subs[], int count, double matrix[][MAX_SUBS],
                      AuditCase cases[], int &caseCount)
{
    cout << endl;
    printLine(70, '=');
    cout << "  SIMILARITY SCAN & 2D MATRIX REPORT" << endl;
    printLine(70, '=');

    if (count < 2)
    {
        cout << "  You need at least 2 submissions to run a scan." << endl;
        return;
    }

    buildSimilarityMatrix(subs, count, matrix, true);
    updateFlaggedCases(subs, count, matrix, cases, caseCount);
    printMatrix(subs, count, matrix);

    // count how many pairs are in each risk group
    int highCount = 0;
    int mediumCount = 0;
    int lowCount = 0;
    for (int i = 0; i < count; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            string risk = getRiskLevel(matrix[i][j]);
            if (risk == "HIGH")
            {
                highCount++;
            }
            else if (risk == "MEDIUM")
            {
                mediumCount++;
            }
            else
            {
                lowCount++;
            }
        }
    }

    cout << endl << "  Pairs checked: " << (count * (count - 1) / 2)
         << "   HIGH: " << highCount << "   MEDIUM: " << mediumCount
         << "   LOW: " << lowCount << endl << endl;

    if (caseCount == 0)
    {
        cout << "  Good news: no pair reached " << FLAG_THRESHOLD << "% similarity." << endl;
    }
    else
    {
        cout << "  FLAGGED PAIRS (highest similarity first):" << endl;
        printFlaggedCases(cases, caseCount);
        cout << "  Use option 5 to inspect a pair and update its status." << endl;
    }
}

/*----------------------------------------------------------------------
  Function : searchByStudentId             (MENU OPTION 4)
  Purpose  : shows one student's record and all their audit cases
----------------------------------------------------------------------*/
void searchByStudentId(Submission subs[], int count, AuditCase cases[], int caseCount)
{
    cout << endl;
    printLine(70, '=');
    cout << "  SEARCH RECORD BY STUDENT ID" << endl;
    printLine(70, '=');

    if (count == 0)
    {
        cout << "  No submissions in the registry yet." << endl;
        return;
    }

    string id = toLowerText(readLine("  Enter Student ID (0 to cancel): "));
    if (id == "0")
    {
        return;
    }

    int index = findSubmission(subs, count, id);     // binary search (Part 1)
    if (index == -1)
    {
        cout << "  No record found for \"" << id << "\"." << endl;
        return;
    }

    cout << endl;
    cout << "  Student ID   : " << subs[index].studentId << endl;
    cout << "  Name         : " << subs[index].studentName << endl;
    cout << "  File         : " << subs[index].fileName << endl;

    // read the file to show some quick facts (dynamic array again)
    string* tempTokens = new string[MAX_TOKENS];
    bool opened = false;
    int tokenCount = getNormalizedTokens(subs[index].fileName, tempTokens, MAX_TOKENS, opened);
    delete[] tempTokens;

    if (opened)
    {
        string* tempLines = new string[MAX_LINES];
        string cleanCode = get_clean_code(subs[index].fileName, opened);
        int lineCount = split_into_lines(cleanCode, tempLines, MAX_LINES);
        delete[] tempLines;

        cout << "  File status  : OK (" << lineCount << " clean lines, "
             << tokenCount << " tokens)" << endl;
    }
    else
    {
        cout << "  File status  : MISSING - the file cannot be opened!" << endl;
    }

    // linear search through the audit cases for this student
    cout << endl << "  Audit cases involving " << id << ":" << endl;
    int found = 0;
    for (int i = 0; i < caseCount; i++)
    {
        if (cases[i].firstId == id || cases[i].secondId == id)
        {
            string other = cases[i].secondId;
            if (other == id)
            {
                other = cases[i].firstId;
            }

            cout << "    - with " << left << setw(10) << other;
            if (cases[i].similarity < 0)
            {
                cout << "similarity: (run option 3 to refresh)   ";
            }
            else
            {
                cout << "similarity: " << right << setw(5) << fixed << setprecision(1)
                     << cases[i].similarity << "% " << left << setw(8)
                     << getRiskLevel(cases[i].similarity);
            }
            cout << "  status: " << statusToText(cases[i].status) << endl;
            found++;
        }
    }
    if (found == 0)
    {
        cout << "    none (run option 3 if you have not scanned yet)" << endl;
    }
}

/*----------------------------------------------------------------------
  Function : lineFoundIn
  Purpose  : LINEAR SEARCH - is this normalized line in the other file?
----------------------------------------------------------------------*/
bool lineFoundIn(string normLine, string otherLines[], int otherCount)
{
    for (int i = 0; i < otherCount; i++)
    {
        if (otherLines[i] == normLine)
        {
            return true;
        }
    }
    return false;
}

/*----------------------------------------------------------------------
  Function : showSideBySide
  Purpose  : prints the clean code of two students next to each other.
             A '*' means the line has the same STRUCTURE as some line
             in the other file (even if the variable names differ).
----------------------------------------------------------------------*/
void showSideBySide(Submission first, Submission second)
{
    bool openedA = false;
    bool openedB = false;
    string codeA = get_clean_code(first.fileName, openedA);
    string codeB = get_clean_code(second.fileName, openedB);

    if (!openedA || !openedB)
    {
        cout << "  Cannot show snippets: one of the files is missing." << endl;
        return;
    }

    // dynamic arrays for the lines of both files
    string* linesA = new string[MAX_LINES];
    string* linesB = new string[MAX_LINES];
    int countA = split_into_lines(codeA, linesA, MAX_LINES);
    int countB = split_into_lines(codeB, linesB, MAX_LINES);

    // normalized copy of every line, plus how many tokens each one has
    string* normA = new string[MAX_LINES];
    string* normB = new string[MAX_LINES];
    int* sizeA = new int[MAX_LINES];
    int* sizeB = new int[MAX_LINES];

    for (int i = 0; i < countA; i++)
    {
        normA[i] = normalizeLine(linesA[i], sizeA[i]);
    }
    for (int i = 0; i < countB; i++)
    {
        normB[i] = normalizeLine(linesB[i], sizeB[i]);
    }

    // count lines of A that have a twin in B (only lines with 3+ tokens)
    int twinLines = 0;
    for (int i = 0; i < countA; i++)
    {
        if (sizeA[i] >= 3 && lineFoundIn(normA[i], normB, countB))
        {
            twinLines++;
        }
    }

    cout << endl;
    printLine(78, '=');
    cout << "  SIDE-BY-SIDE VIEW (comments removed)   * = same structure in the other file" << endl;
    printLine(78, '=');
    cout << "  " << left << setw(3) << "#" << "  "
         << setw(COLUMN_WIDTH) << fitToWidth(first.studentId + " (" + first.fileName + ")", COLUMN_WIDTH)
         << " |   " << fitToWidth(second.studentId + " (" + second.fileName + ")", COLUMN_WIDTH) << endl;
    printLine(78, '-');

    int rows = countA;
    if (countB > rows)
    {
        rows = countB;
    }
    int shown = rows;
    if (shown > SNIPPET_LINES)
    {
        shown = SNIPPET_LINES;
    }

    for (int r = 0; r < shown; r++)
    {
        string leftText = "";
        string rightText = "";
        char leftMark = ' ';
        char rightMark = ' ';

        if (r < countA)
        {
            leftText = linesA[r];
            if (sizeA[r] >= 3 && lineFoundIn(normA[r], normB, countB))
            {
                leftMark = '*';
            }
        }
        if (r < countB)
        {
            rightText = linesB[r];
            if (sizeB[r] >= 3 && lineFoundIn(normB[r], normA, countA))
            {
                rightMark = '*';
            }
        }

        cout << "  " << left << setw(3) << (r + 1) << leftMark << " "
             << setw(COLUMN_WIDTH) << fitToWidth(leftText, COLUMN_WIDTH)
             << " | " << rightMark << " " << fitToWidth(rightText, COLUMN_WIDTH) << endl;
    }
    printLine(78, '-');

    if (rows > shown)
    {
        cout << "  (showing first " << shown << " of " << rows << " lines)" << endl;
    }
    cout << "  " << twinLines << " of " << countA << " lines in " << first.studentId
         << " have a structural twin in " << second.studentId << "." << endl;

    // free everything we made with new
    delete[] linesA;
    delete[] linesB;
    delete[] normA;
    delete[] normB;
    delete[] sizeA;
    delete[] sizeB;
}

/*----------------------------------------------------------------------
  Function : changeCaseStatus
  Purpose  : lets the teacher choose Pending / Cleared / Confirmed.
             The case is passed BY REFERENCE so the change is kept.
             Returns true if the status was changed.
----------------------------------------------------------------------*/
bool changeCaseStatus(AuditCase &oneCase)
{
    cout << endl << "  Current status: " << statusToText(oneCase.status) << endl;
    cout << "    1. Pending" << endl;
    cout << "    2. Cleared   (not plagiarism)" << endl;
    cout << "    3. Confirmed (plagiarism)" << endl;
    cout << "    0. Cancel" << endl;

    int pick = readNumber("  Choose new status: ", 0, 3);

    switch (pick)
    {
    case 1:
        oneCase.status = PENDING;
        break;
    case 2:
        oneCase.status = CLEARED;
        break;
    case 3:
        oneCase.status = CONFIRMED;
        break;
    default:
        cout << "  No change made." << endl;
        return false;
    }
    return true;
}

/*----------------------------------------------------------------------
  Function : inspectFlaggedPair            (MENU OPTION 5)
  Purpose  : re-scans, lets the user pick a flagged pair, shows the
             side-by-side view and updates the audit status
----------------------------------------------------------------------*/
void inspectFlaggedPair(Submission subs[], int count, double matrix[][MAX_SUBS],
                        AuditCase cases[], int &caseCount)
{
    cout << endl;
    printLine(70, '=');
    cout << "  INSPECT FLAGGED PAIR & UPDATE AUDIT STATUS" << endl;
    printLine(70, '=');

    if (count < 2)
    {
        cout << "  You need at least 2 submissions first." << endl;
        return;
    }

    // always scan again so the numbers are fresh
    buildSimilarityMatrix(subs, count, matrix, false);
    updateFlaggedCases(subs, count, matrix, cases, caseCount);

    if (caseCount == 0)
    {
        cout << "  No flagged pairs. Every pair is below " << FLAG_THRESHOLD << "%." << endl;
        return;
    }

    printFlaggedCases(cases, caseCount);
    int choice = readNumber("  Choose a case number to inspect (0 = back): ", 0, caseCount);
    if (choice == 0)
    {
        return;
    }

    // POINTER to the chosen case so we can work on it directly
    AuditCase* selected = &cases[choice - 1];

    int indexA = findSubmission(subs, count, selected->firstId);
    int indexB = findSubmission(subs, count, selected->secondId);
    if (indexA == -1 || indexB == -1)
    {
        cout << "  Error: one of these students is no longer in the registry." << endl;
        return;
    }

    showSideBySide(subs[indexA], subs[indexB]);

    cout << endl << "  Pair       : " << selected->firstId << " (" << subs[indexA].studentName
         << ")  vs  " << selected->secondId << " (" << subs[indexB].studentName << ")" << endl;
    cout << "  Similarity : " << fixed << setprecision(1) << selected->similarity << "%  ("
         << getRiskLevel(selected->similarity) << " risk)" << endl;
    cout << "  Status     : " << statusToText(selected->status) << endl;

    if (askYesNo("\n  Do you want to update the review status? (y/n): "))
    {
        if (changeCaseStatus(*selected))
        {
            if (saveCases(cases, caseCount))
            {
                cout << "  Status changed to " << statusToText(selected->status)
                     << " and saved to " << CASES_FILE << "." << endl;
            }
        }
    }
}

/*----------------------------------------------------------------------
  Function : printMainMenu
----------------------------------------------------------------------*/
void printMainMenu()
{
    cout << endl;
    printLine(70, '=');
    cout << "          CODE SIMILARITY CHECKER  -  MAIN MENU" << endl;
    printLine(70, '=');
    cout << "   1. Add Student Submission" << endl;
    cout << "   2. Display All Submissions" << endl;
    cout << "   3. Run Similarity Scan & 2D Matrix Report" << endl;
    cout << "   4. Search Record by Student ID" << endl;
    cout << "   5. Inspect Flagged Pair & Update Audit Status" << endl;
    cout << "   6. Delete Submission Record" << endl;
    cout << "   7. Save & Exit" << endl;
    printLine();
}

/*----------------------------------------------------------------------
  Function : main
  Purpose  : loads the data and runs the menu until the user exits
----------------------------------------------------------------------*/
int main()
{
    Submission submissions[MAX_SUBS];
    int submissionCount = 0;

    // the cases array is big, so we make it with new (and free it at the end)
    AuditCase* cases = new AuditCase[MAX_CASES];
    int caseCount = 0;

    // 2D array for the similarity percentages
    double matrix[MAX_SUBS][MAX_SUBS];
    for (int i = 0; i < MAX_SUBS; i++)
    {
        for (int j = 0; j < MAX_SUBS; j++)
        {
            matrix[i][j] = 0.0;
        }
    }

    printLine(70, '*');
    cout << "   CODE SIMILARITY CHECKER - C++ Assignment Plagiarism & Audit System" << endl;
    printLine(70, '*');
    loadRegistry(submissions, submissionCount);
    loadCases(cases, caseCount);

    int choice = 0;
    do
    {
        printMainMenu();
        choice = readNumber("  Enter your choice (1-7): ", 1, 7);

        if (!cin)
        {
            cout << "  Input ended, so we will save and exit." << endl;
            choice = 7;
        }

        switch (choice)
        {
        case 1:
            addSubmission(submissions, submissionCount);
            break;
        case 2:
            displaySubmissions(submissions, submissionCount);
            break;
        case 3:
            runScanAndReport(submissions, submissionCount, matrix, cases, caseCount);
            break;
        case 4:
            searchByStudentId(submissions, submissionCount, cases, caseCount);
            break;
        case 5:
            inspectFlaggedPair(submissions, submissionCount, matrix, cases, caseCount);
            break;
        case 6:
            deleteSubmission(submissions, submissionCount, cases, caseCount);
            break;
        case 7:
            saveRegistry(submissions, submissionCount);
            saveCases(cases, caseCount);
            cout << endl << "  All data saved. Goodbye!" << endl;
            break;
        default:
            cout << "  Invalid choice." << endl;
        }

        if (choice != 7 && cin)
        {
            waitForEnter();
        }
    } while (choice != 7);

    // free the dynamic memory before the program ends
    delete[] cases;
    cases = NULL;

    return 0;
}
