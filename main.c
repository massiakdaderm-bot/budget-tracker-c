/*
 * main.c - Interactive menu version for Code::Blocks Console projects.
 * The core budget.c and fileio.c modules are kept unchanged.
 */
#include "budget.h"
#include "fileio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

static int read_line(const char *prompt, char *buffer, size_t size)
{
    int ch;
    size_t len;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) return 0;

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
    return 1;
}

static int read_int(const char *prompt, int *value)
{
    char line[64];
    char *end;
    long parsed;

    if (!read_line(prompt, line, sizeof(line))) return 0;
    errno = 0;
    parsed = strtol(line, &end, 10);
    while (*end == ' ' || *end == '\t') end++;
    if (line[0] == '\0' || *end != '\0' || errno == ERANGE ||
        parsed < 1 || parsed > INT_MAX) {
        printf("Invalid input. Enter a positive whole number.\n");
        return -1;
    }
    *value = (int)parsed;
    return 1;
}

static int save_all(Budget *budget)
{
    if (save_transactions(budget, DATA_FILE) < 0 ||
        save_config(budget, CONFIG_FILE) < 0) {
        printf("Warning: could not save all data. Check folder permissions.\n");
        return 0;
    }
    return 1;
}

static void print_menu(void)
{
    printf("\n========================================\n");
    printf("          POCKET BUDGET MANAGER         \n");
    printf("========================================\n");
    printf(" 1. Add transaction\n");
    printf(" 2. List all transactions\n");
    printf(" 3. Sort by date (oldest first)\n");
    printf(" 4. Sort by date (newest first)\n");
    printf(" 5. Sort by amount (lowest first)\n");
    printf(" 6. Sort by amount (highest first)\n");
    printf(" 7. Edit transaction\n");
    printf(" 8. Delete transaction\n");
    printf(" 9. Filter by category\n");
    printf("10. Overall summary\n");
    printf("11. Monthly summary\n");
    printf("12. Set monthly budget limit\n");
    printf(" 0. Save and exit\n");
    printf("----------------------------------------\n");
}

int main(void)
{
    Budget budget;
    int choice;
    int id;
    int input_status;
    char category[MAX_CATEGORY_LEN];
    char month[8];
    char *end;
    double limit;
    char amount_text[80];

    budget_init(&budget);
    load_config(&budget, CONFIG_FILE);
    load_transactions(&budget, DATA_FILE);

    printf("\nWelcome to Pocket Budget Manager!\n");

    for (;;) {
        print_menu();
        input_status = read_int("Choose an option: ", &choice);
        if (input_status == 0) break;
        if (input_status < 0) continue;

        switch (choice) {
            case 1:
                if (budget_add(&budget) == 0) {
                    save_all(&budget);
                    budget_check_limit(&budget);
                }
                break;
            case 2:
                budget_list(&budget, SORT_NONE);
                break;
            case 3:
                budget_list(&budget, SORT_DATE_ASC);
                break;
            case 4:
                budget_list(&budget, SORT_DATE_DESC);
                break;
            case 5:
                budget_list(&budget, SORT_AMOUNT_ASC);
                break;
            case 6:
                budget_list(&budget, SORT_AMOUNT_DESC);
                break;
            case 7:
                input_status = read_int("Transaction ID to edit: ", &id);
                if (input_status == 1 && budget_edit(&budget, id) == 0)
                    save_all(&budget);
                break;
            case 8:
                input_status = read_int("Transaction ID to delete: ", &id);
                if (input_status == 1 && budget_delete(&budget, id) == 0)
                    save_all(&budget);
                break;
            case 9:
                if (read_line("Category to search: ", category, sizeof(category)))
                    budget_filter(&budget, category);
                break;
            case 10:
                budget_summary(&budget);
                break;
            case 11:
                if (read_line("Month (YYYY-MM): ", month, sizeof(month)))
                    budget_monthly_summary(&budget, month);
                break;
            case 12:
                if (!read_line("Monthly expense limit (0 disables): ",
                               amount_text, sizeof(amount_text))) break;
                errno = 0;
                limit = strtod(amount_text, &end);
                while (*end == ' ' || *end == '\t') end++;
                if (amount_text[0] == '\0' || *end != '\0' ||
                    errno == ERANGE || limit < 0.0) {
                    printf("Invalid amount. Enter a number greater than or equal to 0.\n");
                } else {
                    budget_setlimit(&budget, limit);
                    save_all(&budget);
                }
                break;
            case 0:
                save_all(&budget);
                budget_free(&budget);
                printf("Data saved. Goodbye!\n");
                return 0;
            default:
                printf("Unknown option. Choose a number from 0 to 12.\n");
                break;
        }
    }

    save_all(&budget);
    budget_free(&budget);
    printf("\nData saved. Goodbye!\n");
    return 0;
}
