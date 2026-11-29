#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 64
#define DATA_FILE "budget_tracker.dat"

typedef struct {
    char name[MAX_NAME_LEN];
    double spent;
    int is_canteen;   /* 1 = default canteen item, 0 = added other item in main list */
} ExpenseItem;

typedef struct {
    double budget;
    int count;
    int capacity;
    ExpenseItem *items;
} Tracker;

/* Initial main list items (institute canteen items) */
static const char *DEFAULT_CANTEEN_ITEMS[] = {
    "Samosa",
    "Chai",
    "Coffee",
    "Patties",
    "Sandwich",
    "Icecream",
    "Water"
};
#define DEFAULT_CANTEEN_COUNT (sizeof(DEFAULT_CANTEEN_ITEMS) / sizeof(DEFAULT_CANTEEN_ITEMS[0]))

void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard */
    }
}

void read_line(const char *prompt, char *buffer, size_t size) {
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, (int)size, stdin) == NULL) {
            buffer[0] = '\0';
            return;
        }
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            clear_input_buffer();
        }

        size_t start = 0;
        while (buffer[start] == ' ' || buffer[start] == '\t') {
            start++;
        }
        if (start > 0) {
            memmove(buffer, buffer + start, strlen(buffer + start) + 1);
        }

        if (strlen(buffer) > 0) {
            return;
        }
        printf("Input cannot be empty. Please try again.\n");
    }
}

double read_positive_amount(const char *prompt) {
    double val = 0.0;
    while (1) {
        printf("%s", prompt);
        if (scanf("%lf", &val) == 1) {
            clear_input_buffer();
            if (val > 0.0) {
                return val;
            }
            printf("Amount must be greater than 0.\n");
        } else {
            clear_input_buffer();
            printf("Invalid number. Please enter a valid amount.\n");
        }
    }
}

int read_int_in_range(const char *prompt, int min_val, int max_val) {
    int choice = 0;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &choice) == 1) {
            clear_input_buffer();
            if (choice >= min_val && choice <= max_val) {
                return choice;
            }
            printf("Please enter a number between %d and %d.\n", min_val, max_val);
        } else {
            clear_input_buffer();
            printf("Invalid input. Please enter a number.\n");
        }
    }
}

int equals_ignore_case(const char *a, const char *b) {
    while (*a && *b) {
        char ca = (*a >= 'A' && *a <= 'Z') ? (*a + ('a' - 'A')) : *a;
        char cb = (*b >= 'A' && *b <= 'Z') ? (*b + ('a' - 'A')) : *b;
        if (ca != cb) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int ensure_capacity(Tracker *tracker) {
    if (tracker->count < tracker->capacity) {
        return 1;
    }
    int new_cap = (tracker->capacity == 0) ? 16 : tracker->capacity * 2;
    ExpenseItem *resized = (ExpenseItem *)realloc(tracker->items, (size_t)new_cap * sizeof(ExpenseItem));
    if (resized == NULL) {
        printf("Memory allocation failed!\n");
        return 0;
    }
    tracker->items = resized;
    tracker->capacity = new_cap;
    return 1;
}

int find_item_index(const Tracker *tracker, const char *name) {
    for (int i = 0; i < tracker->count; i++) {
        if (equals_ignore_case(tracker->items[i].name, name)) {
            return i;
        }
    }
    return -1;
}

int add_item(Tracker *tracker, const char *name, double initial_spent, int is_canteen) {
    if (!ensure_capacity(tracker)) {
        return -1;
    }
    int idx = tracker->count;
    strncpy(tracker->items[idx].name, name, MAX_NAME_LEN - 1);
    tracker->items[idx].name[MAX_NAME_LEN - 1] = '\0';
    tracker->items[idx].spent = initial_spent;
    tracker->items[idx].is_canteen = is_canteen;
    tracker->count++;
    return idx;
}

void init_default_tracker(Tracker *tracker) {
    tracker->budget = 0.0;
    tracker->count = 0;
    tracker->capacity = 0;
    tracker->items = NULL;

    for (size_t i = 0; i < DEFAULT_CANTEEN_COUNT; i++) {
        add_item(tracker, DEFAULT_CANTEEN_ITEMS[i], 0.0, 1);
    }
}

int save_tracker(const Tracker *tracker, const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Warning: Could not open %s for saving.\n", filename);
        return 0;
    }
    fwrite(&tracker->budget, sizeof(double), 1, fp);
    fwrite(&tracker->count, sizeof(int), 1, fp);
    if (tracker->count > 0) {
        fwrite(tracker->items, sizeof(ExpenseItem), (size_t)tracker->count, fp);
    }
    fclose(fp);
    return 1;
}

int load_tracker(Tracker *tracker, const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return 0;
    }

    double budget = 0.0;
    int count = 0;
    if (fread(&budget, sizeof(double), 1, fp) != 1 ||
        fread(&count, sizeof(int), 1, fp) != 1 ||
        count < 0 || count > 10000) {
        fclose(fp);
        return 0;
    }

    tracker->budget = budget;
    tracker->count = 0;
    tracker->capacity = 0;
    tracker->items = NULL;

    if (count > 0) {
        tracker->items = (ExpenseItem *)malloc((size_t)count * sizeof(ExpenseItem));
        if (tracker->items == NULL) {
            fclose(fp);
            return 0;
        }
        tracker->capacity = count;
        size_t read_items = fread(tracker->items, sizeof(ExpenseItem), (size_t)count, fp);
        tracker->count = (int)read_items;
    }

    fclose(fp);

    for (size_t i = 0; i < DEFAULT_CANTEEN_COUNT; i++) {
        if (find_item_index(tracker, DEFAULT_CANTEEN_ITEMS[i]) == -1) {
            add_item(tracker, DEFAULT_CANTEEN_ITEMS[i], 0.0, 1);
        }
    }
    return 1;
}

/* Select an existing item from the single Main List and add amount */
void handle_main_list_expense(Tracker *tracker) {
    if (tracker->count == 0) {
        printf("Main list is empty.\n");
        return;
    }

    printf("\n--- Main List (Canteen & Added Items) ---\n");
    for (int i = 0; i < tracker->count; i++) {
        printf("%2d. %-18s (Spent: %.2f)\n",
               i + 1, tracker->items[i].name, tracker->items[i].spent);
    }

    int pick = read_int_in_range("Select item number: ", 1, tracker->count);
    double amount = read_positive_amount("Enter amount paid for this item: ");

    tracker->items[pick - 1].spent += amount;
    save_tracker(tracker, DATA_FILE);

    printf("Added %.2f to %s. Total spent on %s: %.2f\n",
           amount, tracker->items[pick - 1].name,
           tracker->items[pick - 1].name, tracker->items[pick - 1].spent);
}

/* Add a new title + amount, and add it into the Main List for future runs */
void handle_other_expense(Tracker *tracker) {
    char title[MAX_NAME_LEN];
    read_line("\nEnter title of the other item (e.g., Cold Coffee): ", title, sizeof(title));
    double amount = read_positive_amount("Enter amount to add: ");

    int existing_idx = find_item_index(tracker, title);
    if (existing_idx != -1) {
        tracker->items[existing_idx].spent += amount;
        printf("'%s' is already in the main list. Added %.2f (Total: %.2f).\n",
               tracker->items[existing_idx].name, amount, tracker->items[existing_idx].spent);
    } else {
        int new_idx = add_item(tracker, title, amount, 0);
        if (new_idx != -1) {
            printf("'%s' added to the main list with %.2f for future use.\n",
                   tracker->items[new_idx].name, tracker->items[new_idx].spent);
        }
    }
    save_tracker(tracker, DATA_FILE);
}

void print_summary(const Tracker *tracker) {
    double total_spent = 0.0;

    printf("\n================ EXPENSE & BUDGET SUMMARY ================\n");
    printf("%-4s %-22s %14s\n", "#", "Main List Item", "Spent");
    printf("----------------------------------------------------------\n");

    for (int i = 0; i < tracker->count; i++) {
        printf("%-4d %-22s %14.2f\n",
               i + 1, tracker->items[i].name, tracker->items[i].spent);
        total_spent += tracker->items[i].spent;
    }

    printf("----------------------------------------------------------\n");
    printf("Total Expenses      : %.2f\n", total_spent);

    if (tracker->budget > 0.0) {
        double remaining = tracker->budget - total_spent;
        printf("Total Budget        : %.2f\n", tracker->budget);
        if (remaining >= 0.0) {
            printf("Remaining Budget    : %.2f\n", remaining);
        } else {
            printf("Over Budget By      : %.2f\n", -remaining);
        }
    } else {
        printf("Total Budget        : Not set\n");
    }
    printf("==========================================================\n");
}

void free_tracker(Tracker *tracker) {
    free(tracker->items);
    tracker->items = NULL;
    tracker->count = 0;
    tracker->capacity = 0;
}

int main(void) {
    Tracker tracker;

    if (!load_tracker(&tracker, DATA_FILE)) {
        init_default_tracker(&tracker);
    }

    printf("=== Expense & Budget Tracker ===\n");
    if (tracker.budget <= 0.0) {
        tracker.budget = read_positive_amount("Enter your total budget: ");
        save_tracker(&tracker, DATA_FILE);
    }

    while (1) {
        printf("\n1. Add Expense (Select from Main List / Canteen)\n");
        printf("2. Add Other Expense (Adds new title to Main List)\n");
        printf("3. View Summary & Budget Status\n");
        printf("4. Update Total Budget\n");
        printf("5. Exit\n");

        int choice = read_int_in_range("Choose an option: ", 1, 5);

        switch (choice) {
            case 1:
                handle_main_list_expense(&tracker);
                break;
            case 2:
                handle_other_expense(&tracker);
                break;
            case 3:
                print_summary(&tracker);
                break;
            case 4:
                tracker.budget = read_positive_amount("Enter new total budget: ");
                save_tracker(&tracker, DATA_FILE);
                printf("Budget updated to %.2f.\n", tracker.budget);
                break;
            case 5:
                save_tracker(&tracker, DATA_FILE);
                print_summary(&tracker);
                free_tracker(&tracker);
                printf("Saved to %s. Exiting.\n", DATA_FILE);
                return 0;
            default:
                break;
        }
    }
}