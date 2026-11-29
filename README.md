FOCP PROJECT 
MADE BY SWASTIK AGARWAL(26U020126)
        ARPIT TIWARI (26U020127)
        AYUSH MUNDA (26U020128)
SUBJECT CODE - CSE-1003



# Canteen Budget Tracker

A lightweight command-line expense and budget tracker written in C. It comes pre-loaded with common institute canteen items (Samosa, Chai, Coffee, etc.) and saves your data between sessions.

Made as a 1st semester Fundamentals of Computer Programming (FOCP) project.

## Features

- Set and update your total budget
- Log expenses against a main list of canteen items: Samosa, Chai, Coffee, Patties, Sandwich, Icecream, Water
- Add custom items through "Other Expense". They are saved to the main list for future runs
- Case-insensitive duplicate detection, so "chai" and "Chai" count as one item
- Summary view showing total spent, remaining budget, or the amount over budget
- Automatic saving to a binary file (`budget_tracker.dat`)
- Input validation and dynamic memory growth using `realloc`

## How to Build and Run

You need a C compiler such as GCC.

```bash
gcc -Wall -Wextra -o tracker FOCP_project_1st_sem.c
./tracker
```

On Windows (Command Prompt or PowerShell):

```bash
gcc -Wall -Wextra -o tracker.exe FOCP_project_1st_sem.c
tracker.exe
```

## How to Use

On the first run, the program asks for your total budget. Then you see this menu:

```
1. Add Expense (Select from Main List / Canteen)
2. Add Other Expense (Adds new title to Main List)
3. View Summary & Budget Status
4. Update Total Budget
5. Exit
```

1. **Add Expense:** pick an item by its number, then enter the amount you paid.
2. **Add Other Expense:** type a new item name and an amount. The item is added to the main list.
3. **View Summary:** see spending per item, total expenses, and remaining or over-budget amount.
4. **Update Total Budget:** change your budget at any time.
5. **Exit:** saves your data and shows the final summary.

## Data Storage

All data is saved automatically in `budget_tracker.dat` in the same folder as the program. Delete this file to reset everything.

## Concepts Used

- Structs and dynamic arrays
- File handling (`fopen`, `fread`, `fwrite`)
- Dynamic memory (`malloc`, `realloc`, `free`)
- String handling and input validation

## Author

[ayushrnc](https://github.com/ayushrnc)
