# Code Similarity Checker
### C++ Assignment Plagiarism & Audit System — Programming Fundamentals Semester Project

A menu-driven C++ console program that stores student assignment submissions (`.cpp` files),
compares every submission against every other one, and reports how similar they are, even if a
student **renamed all the variables** or **deleted all the comments** to hide copying.

The teacher can then look at a suspicious pair side by side and mark the case as
**Pending**, **Cleared** (not plagiarism) or **Confirmed** (plagiarism). Everything is saved to
text files automatically.

---

## 1. Folder layout

```
Project/
├── main.cpp            <- the whole program (one file, 4 parts)
├── README.md           <- this file
├── registry.txt        <- list of submissions (loaded at startup)
├── audit_cases.txt     <- review statuses (created automatically on first run)
└── samples/
    ├── s101.cpp        <- grade calculator (original)
    ├── s102.cpp        <- s101 copied, variables renamed, comments removed
    ├── s103.cpp        <- array: largest / smallest / sum
    ├── s104.cpp        <- shares the input + max logic of s103, then does other things
    └── s105.cpp        <- completely different (star triangle + factorial menu)
```

---

## 2. How to compile and run

Open a terminal **inside the `Project` folder** (the program looks for `registry.txt` and the
`samples/` folder relative to where it runs).

```
g++ main.cpp -o checker
./checker            (Windows: checker.exe)
```

- It compiles with no warnings, even in old C++98 mode (`g++ -std=c++98 -Wall -Wextra main.cpp`),
  so it works on Dev-C++ / Code::Blocks too.
- In Dev-C++ / Code::Blocks / VS Code: open `main.cpp` and press Compile & Run. Make sure the
  working directory is the `Project` folder.
- **Do not** compile with `g++ *.cpp`. The sample files have their own `main()`. They are
  only *data* for our program, which is why they are in a separate `samples/` folder.

### Text file formats

`registry.txt`: one submission per line, fields separated by `|`
```
s101|Ayesha Khan|samples/s101.cpp
```
`audit_cases.txt`: one flagged pair per line
```
s101|s102|Confirmed
```

If either file is missing, the program creates a new empty one and continues normally.
Damaged lines (wrong number of fields, or duplicate IDs) are skipped with a warning.

---

## 3. The menu

| Option | What it does |
|---|---|
| 1. Add Student Submission | Asks for ID, name and `.cpp` path. Rejects empty input, IDs with spaces, duplicate IDs, non-`.cpp` files and files that don't open. Saves immediately. Type `0` to cancel. |
| 2. Display All Submissions | Table of every record, with a column showing if the `.cpp` file can still be opened. |
| 3. Run Similarity Scan & 2D Matrix Report | Compares all pairs, prints the 2D similarity matrix, a HIGH/MEDIUM/LOW summary and the flagged pairs sorted highest first. Saves the case list. |
| 4. Search Record by Student ID | Shows a student's record, how many clean lines/tokens their file has, and every audit case they are part of. |
| 5. Inspect Flagged Pair & Update Audit Status | Picks a flagged pair, shows both programs **side by side** (with `*` on lines that have the same structure), then lets you change the status. Saves immediately. |
| 6. Delete Submission Record | Removes the record (after a y/n confirmation) and its audit cases. The `.cpp` file itself is **not** deleted. Saves immediately. |
| 7. Save & Exit | Saves both files and quits. |

**Risk levels:** `HIGH` ≥ 70%  `MEDIUM` 40–69.9%  `LOW` < 40%. A pair is *flagged* (becomes an
audit case) when it is 40% or more.

---

## 4. How the similarity logic works (plain English)

Say we compare **s101** and **s102**. They do the same thing, but s102 renamed `marks` → `score`,
`total` → `sum`, `i` → `k`, changed all the output messages, removed every comment, and added
one extra "highest score" feature.

### Step 1: Cleaning (Part 2)
We read the file and remove everything that does not change what the program *does*:
- `// single-line comments` and `/* multi-line comments */` are deleted. We are careful
  not to delete a `//` that is inside a string like `"http://..."`.
- Tabs and multiple spaces become one space, blank lines are removed.
- `#include ...` lines and `using namespace std;` are removed, because **every** program has them,
  so they would make everyone look similar.

So adding or deleting comments, or changing indentation, no longer matters.

### Step 2: Tokenizing and normalizing (Part 3)
The clean code is broken into **tokens** (the smallest "words" of C++):
```
total = total + marks[i];   ->   total  =  total  +  marks  [  i  ]  ;
```
Then every token is **normalized**:

| Token type | Becomes | Example |
|---|---|---|
| C++ keyword / library word | stays the same | `int`, `for`, `if`, `cout`, `cin`, `endl` |
| Symbol / operator | stays the same | `(` `)` `{` `;` `<<` `==` `++` |
| Any other name (variable, function) | `VAR` | `total`, `marks`, `sum`, `score` |
| Number | `NUM` | `5`, `100`, `5.0` |
| Text in double quotes | `STR` | `"Enter marks: "` |
| Character in single quotes | `CHR` | `'a'` |

So both of these lines:
```
total = total + marks[i];      (s101)
sum = sum + score[k];          (s102)
```
become exactly the same thing: `VAR = VAR + VAR [ VAR ] ;`. **Renaming variables can't fool us.**

### Step 3: Chunks (Part 4)
One matching token means nothing (every program has `;`). So we compare **chunks**: groups
of **8 tokens in a row** (`CHUNK_SIZE = 8`). The chunks *overlap*: chunk 1 is tokens 1–8, chunk 2
is tokens 2–9, and so on. A file with 184 tokens has 184 − 8 + 1 = 177 chunks.

For every chunk of file A, we **linearly search** all chunks of file B. If the same 8 tokens
appear anywhere in B, that chunk counts as *matched*. Then we do the same from B's side.

> Why 8? We tested chunk sizes 6, 7, 8 and 10 on the sample files. With small chunks, very common
> patterns like `for ( int VAR = NUM ; VAR <` matched in totally unrelated programs and gave
> false alarms. With 8, unrelated programs drop to a few percent, but real copying still scores high.

### Step 4: The percentage
```
                 matched chunks of A  +  matched chunks of B
similarity  =  ---------------------------------------------  x 100
                    total chunks of A  +  total chunks of B
```
This is the same from both sides (A vs B = B vs A), and it goes down if one student added a lot
of extra code that the other doesn't have. Each result goes into the 2D array `matrix[i][j]`.

### Results on the sample files
```
              s101    s102    s103    s104    s105
  s101          --   90.3*   23.1    16.4     2.2
  s102       90.3*      --   33.0    23.6     2.0
  s103       23.1    33.0       --   66.0*    3.4
  s104       16.4    23.6    66.0*      --    3.6
  s105        2.2     2.0     3.4     3.6       --
```
- **s101 vs s102 = 90.3% (HIGH)**: same logic with renamed variables. It isn't 100% because s102
  added the extra "highest" feature.
- **s103 vs s104 = 66.0% (MEDIUM)**: they share the input loop and the "find the biggest" logic,
  but s104 then counts even/odd numbers and searches, while s103 finds the smallest and sum.
- **s105 vs everyone ≈ 2–4% (LOW)**: a completely original program.

### Step 5: Side-by-side view (option 5)
Both cleaned programs are printed in two columns. Each line is normalized on its own, and a `*`
is shown when that line's structure also appears somewhere in the other file. At the bottom it
says e.g. *"30 of 48 lines in s105 have a structural twin in s106"*.

---

## 5. Who did what

The program is one file (`main.cpp`) so it compiles in one click, but it is split into 4 clearly
marked parts. Each member kept their own commenting/naming habits:
- **Member 1** uses `camelCase` and full-sentence `//` comments
- **Member 2** uses `snake_case` and `/* */` comments
- **Member 3** uses `camelCase` with "Step 1, Step 2…" comments
- **Member 4** puts a boxed header comment above every function

All functions are fully written above where they are used, and `main()` is at the very bottom.
**There are no function prototypes anywhere.**

### PART 1: Data & File Management (Member 1), lines 28–825

| Function | What it does |
|---|---|
| `printLine()` / `printLine(int, char)` | Draws a line of dashes / any symbol (**overloaded**) |
| `trimSpaces` | Removes spaces, tabs and `\r` from both ends of a string |
| `toLowerText` | Makes IDs case-insensitive (`S101` = `s101`) |
| `isDigitChar`, `isAllDigits`, `textToNumber` | Check and convert typed numbers by hand (no `stoi`) |
| `containsChar` | Checks for forbidden characters like `|` or spaces |
| `readLine` | Reads a full line; returns `"0"` (cancel) if input ends |
| `readNumber` | **Validation loop**: keeps asking until a number in range is typed. Letters can't crash it |
| `askYesNo` | Validation loop for y/n questions |
| `waitForEnter` | "Press Enter to continue" pause |
| `statusToText`, `textToStatus` | Convert the `ReviewStatus` enum to/from text for saving |
| `splitByBar` | Splits a `a|b|c` line into parts (we can't use `<sstream>`) |
| `fileCanOpen`, `endsWithCpp` | Check the submitted file really exists and is a `.cpp` |
| `sortSubmissionsById` | **Insertion sort** by Student ID |
| `findSubmission` | **Binary search** by Student ID |
| `saveRegistry`, `saveCases` | Write the two text files |
| `loadRegistry`, `loadCases` | Read the files at startup; create empty ones if missing |
| `removeCasesForStudent` | Deletes all audit cases of a deleted student |
| `addSubmission` | Menu option 1 |
| `displaySubmissions` | Menu option 2 |
| `deleteSubmission` | Menu option 6 |

### PART 2: Code Cleaner (Member 2), lines 828–1070

| Function | What it does |
|---|---|
| `read_file_text` | Reads the whole `.cpp` file into one string |
| `remove_comments` | Goes character by character and removes `//` and `/* */` comments (but not inside quotes) |
| `squeeze_spaces` | Tabs → spaces, many spaces → one, trims the ends |
| `is_boilerplate_line` | Detects `#include` lines and `using namespace std;` |
| `clean_whitespace` | Cleans every line, drops blank and boilerplate lines |
| `get_clean_code` | **The main job of Part 2:** file name in → clean code out |
| `split_into_lines` | Cuts clean code into an array of lines (for the side-by-side view) |

### PART 3: Structure Normalizer (Member 3), lines 1073–1345

| Function / data | What it does |
|---|---|
| `CPP_KEYWORDS[]` | 1D array of 52 words that are **kept** (`int`, `for`, `cout`, …) |
| `TWO_CHAR_OPERATORS[]` | 1D array of operators like `<<`, `==`, `++` (so `<<` is one token, not two) |
| `struct NormalizedFile` | Holds a dynamic token array + count for one file |
| `isLetterChar`, `isWordChar` | Character checks (written by hand) |
| `isKeyword`, `isTwoCharOperator` | **Linear search** in the arrays above |
| `tokenizeCode` | Breaks code into tokens: words, numbers, quoted text, symbols |
| `normalizeToken` | One token → `VAR` / `NUM` / `STR` / `CHR` / itself |
| `normalizeAllTokens` | Normalizes the whole token array |
| `getNormalizedTokens` | **The main job of Part 3:** file name in → normalized tokens out (uses Part 2) |
| `normalizeLine` | Normalizes a single line (used for the `*` marks in the side-by-side view) |

### PART 4: Comparison Engine, Audit View & Main Menu (Member 4), lines 1348–2216

| Function | What it does |
|---|---|
| `getRiskLevel` | % → HIGH / MEDIUM / LOW |
| `calculatePercent(int, int)` / `calculatePercent(int, int, int, int)` | Percentage formulas (**overloaded**) |
| `countChunks` | Number of overlapping chunks in a file |
| `chunkMatchesAt` | Are two 8-token chunks identical? |
| `chunkFoundIn` | **Linear search** for a chunk anywhere in the other file |
| `countMatchingChunks` | How many chunks of A appear in B |
| `compareTokenLists` | Final similarity % of two files |
| `buildSimilarityMatrix` | Fills the **2D array**, using **dynamic memory** for each file's tokens |
| `findCase` | **Linear search** for an existing audit case (keeps old statuses) |
| `sortCasesBySimilarity` | **Bubble sort**, highest similarity first |
| `updateFlaggedCases` | Rebuilds the flagged list after a scan, keeps old statuses, sorts, saves |
| `fitToWidth` | Cuts long text so table columns stay straight |
| `printMatrix`, `printFlaggedCases` | Print the report tables |
| `runScanAndReport` | Menu option 3 |
| `searchByStudentId` | Menu option 4 |
| `lineFoundIn` | Linear search for a normalized line in the other file |
| `showSideBySide` | Two-column code view with `*` marks |
| `changeCaseStatus` | Pending / Cleared / Confirmed menu (case passed **by reference**) |
| `inspectFlaggedPair` | Menu option 5 |
| `printMainMenu`, `main` | The menu loop that runs until option 7 |

---

## 6. Programming Fundamentals concept checklist

Line numbers refer to `main.cpp`.

| Concept | Where it is used |
|---|---|
| **Variables, data types, constants** | `const int MAX_SUBS` (line 41), `const string REGISTRY_FILE` (47), `const int CHUNK_SIZE` (1361), `const double FLAG_THRESHOLD` (1362). Types used: `int`, `double`, `char`, `bool`, `string` |
| **if / else-if / nested if** | `addSubmission` validation chains (627–720), `getRiskLevel` (1371), nested ifs in `tokenizeCode` (1171) |
| **switch** | `statusToText` (295), `changeCaseStatus` (2030), main menu (2176) |
| **for loops** | Nested `for` loops filling the matrix in `buildSimilarityMatrix` (1501), `printMatrix` (1669) |
| **while loops** | `findSubmission` binary search (406), `remove_comments` (869), `tokenizeCode` (1171) |
| **do-while loops** | `readNumber` validation (215–251), the three input loops in `addSubmission` (627, 660, 689), main menu loop (2165) |
| **Input validation loops** | `readNumber` (209): letters, empty input, too-long numbers, out-of-range. `askYesNo` (257). `addSubmission` (610): empty, duplicate, spaces, `|`, too long, not `.cpp`, file won't open |
| **Functions with parameters and return values** | Almost everything, e.g. `compareTokenLists` (1478) returns a `double`, `findSubmission` (406) returns an index |
| **Pass-by-reference (`&`)** | `loadRegistry(..., int &count)` (471), `addSubmission(..., int &count)` (610), `deleteSubmission` (771), `read_file_text(..., bool &opened)` (844), `normalizeLine(..., int &tokenCount)` (1329), `changeCaseStatus(AuditCase &oneCase)` (2020) |
| **Function overloading** | `printLine()` (77) and `printLine(int, char)` (88); `calculatePercent(int, int)` (1388) and `calculatePercent(int, int, int, int)` (1404) |
| **1D arrays** | `CPP_KEYWORDS[]` (1092), `TWO_CHAR_OPERATORS[]` (1108), `string parts[3]` (486), `string lineTokens[300]` (1331) |
| **2D array** | `double matrix[MAX_SUBS][MAX_SUBS]` (2149), filled in `buildSimilarityMatrix` (1501), printed in `printMatrix` (1669) |
| **Structures** | `struct Submission` (59), `struct AuditCase` (67), `struct NormalizedFile` (1116) |
| **Array of structures** | `Submission submissions[MAX_SUBS]` (2141), `AuditCase` array (2145), `NormalizedFile` array (1504) |
| **Enumerated type** | `enum ReviewStatus { PENDING, CLEARED, CONFIRMED }` (51), used in `statusToText`, `textToStatus`, `changeCaseStatus` |
| **Pointers** | `AuditCase* selected = &cases[choice - 1];` then `selected->firstId` (2085); `string*` / `int*` arrays in `showSideBySide` (1918–1927); `string* tokens` inside `NormalizedFile` (1116) |
| **Dynamic memory (`new` / `delete[]`)** | `buildSimilarityMatrix`: `new NormalizedFile[count]` and `new string[MAX_TOKENS]` per file, all freed (1504–1555); `updateFlaggedCases` (1611/1645); `searchByStudentId` (1828–1838); `showSideBySide` (1918–2011); `main` creates the cases array (2145) and frees it before exiting (2212) |
| **File handling (`<fstream>`)** | Load at startup: `loadRegistry` (471), `loadCases` (544). Create if missing (478, 551). Save after every add / update / delete: `saveRegistry` (432), `saveCases` (451). Read student code: `read_file_text` (844) |
| **Searching** | **Binary search:** `findSubmission` (406). **Linear search:** `isKeyword` (1144), `chunkFoundIn` (1445), `findCase` (1563), `lineFoundIn` (1886), case search in `searchByStudentId` (1796) |
| **Sorting** | **Insertion sort:** `sortSubmissionsById` (387). **Bubble sort:** `sortCasesBySimilarity` (1580) |
| **Libraries** | Only `<iostream>`, `<fstream>`, `<string>`, `<iomanip>` (lines 20–23). `setw`, `left`, `right`, `fixed` and `setprecision` format the tables |

**Not used anywhere (as required):** classes/OOP, `vector`, `map`, `set`, `<algorithm>`, `<regex>`,
`<filesystem>`, `<sstream>`, templates, lambdas, `auto`, `try/catch`, function prototypes.
(The word `"class"` appears only as text inside the keyword list.)

---

## 7. Suggested live demo script

1. Run the program → it loads 5 submissions.
2. **Option 2** → show the table.
3. **Option 3** → show the matrix. Point out s101/s102 HIGH, s103/s104 MEDIUM, s105 LOW.
4. **Option 5** → pick case 1 (s101 vs s102). Show the side-by-side view: different variable
   names, but the lines are marked `*`. Change status to **Confirmed**.
5. **Option 4** → search `s101` → shows the case is now Confirmed.
6. **Option 1** → try to add `s101` again (duplicate is rejected), try a file that doesn't exist
   (rejected), then add a real one. For example, copy `s105.cpp` to `samples/s106.cpp` and add it:
   scan again and it scores 100% with s105.
7. Type `abc` at the menu → "Invalid input", no crash.
8. **Option 6** → delete the new record.
9. **Option 7** → exit, run again → the Confirmed status is still there (it was saved to `audit_cases.txt`).

---

## 8. Likely Q&A questions

**Q: Why replace variable names with `VAR`?**
So renaming `total` to `sum` doesn't hide copying. We compare the *structure* of the code, not the names.

**Q: Why not just compare line by line?**
A student can reformat code (braces on the same line, extra spaces, lines split differently).
Tokens ignore all formatting. `if(a>b){` and `if (a > b)\n{` give the same tokens.

**Q: Why remove `#include` lines?**
Every program has them, so they would push every pair's similarity up for no reason.

**Q: Why use overlapping chunks instead of single tokens?**
Single tokens like `;` or `int` appear in every program. A sequence of 8 tokens in the same order
is much less likely to match by accident.

**Q: Why is s101 vs s102 not 100%?**
s102 added an extra feature (tracking the highest score), so some of its chunks don't exist in s101.

**Q: Where is dynamic memory needed?**
Each file can have up to 4000 tokens and there can be 50 files. Instead of keeping huge fixed
arrays the whole time, `buildSimilarityMatrix` creates the token arrays with `new` only while
scanning and frees them with `delete[]` when done. The audit case array in `main` is also freed
before the program exits.

**Q: What if someone types letters in the menu?**
`readNumber` reads the whole line as text and checks every character is a digit before converting
it, so `cin` never enters a fail state and the program just asks again.

**Q: Why are submissions kept sorted?**
Insertion sort runs after every add (and after loading), which lets us use **binary search** to find an ID.

**Q: What are the limits?**
50 submissions, 4000 tokens per file, 500 lines per file. The checker finds *structural*
copying. It can't detect someone who completely rewrites the logic in a different way (for
example, changing a `for` loop into a `while` loop).
