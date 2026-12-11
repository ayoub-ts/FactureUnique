#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bill.h"

/* Discards leftover characters in the input buffer up to newline */
void clear_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Reads a line of text and removes the trailing newline */
void read_text(const char prompt[], char text[]) {
    printf("%s", prompt);
    if (fgets(text, MAX_STR, stdin) == NULL) {
        printf("\n");
        exit(0);
    }
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n')
        text[len - 1] = '\0';
    else // The user typed more than 63 characters
        clear_buffer();
}

/* Reads an integer between min and max (inclusive) */
int read_int(const char prompt[], int min, int max) {
    int value, res;
    while (1) {
        printf("%s", prompt);
        res = scanf("%d", &value);
        if (res == EOF) {
            printf("\n");
            exit(0);
        }
        clear_buffer();
        if (res == 1 && value >= min && value <= max)
            return value;
        printf("  Invalid input. Enter a number between %d and %d.\n", min, max);
    }
}

/* Reads a decimal number >= min */
double read_double(const char prompt[], double min) {
    double value;
    int res;
    while (1) {
        printf("%s", prompt);
        res = scanf("%lf", &value);
        if (res == EOF) {
            printf("\n");
            exit(0);
        }
        clear_buffer();
        if (res == 1 && value >= min)
            return value;
        printf("  Invalid input. Enter a value >= %.2f.\n", min);
    }
}

/* Reads previous and current meter readings (ensuring curr >= prev) */
Meter read_meter(const char name[], const char unit[]) {
    Meter m;
    printf("\n--- %s (%s) ---\n", name, unit);
    m.prev = read_double("  Previous index : ", 0.0);
    m.curr = read_double("  Current index  : ", m.prev);
    return m;
}

/* Collects customer info and service data, then prints the bill */
void create_new_bill(void) {
    Bill bill = {0};

    printf("\n--- Customer Information ---\n");
    read_text("  Customer name  : ", bill.name);
    read_text("  Account number : ", bill.account);
    read_text("  Billing period : ", bill.period);

    while (1) {
        printf("\n--- Select Services (1 = Yes, 0 = No) ---\n");
        bill.has_elec    = read_int("  Include Electricity?          ", 0, 1);
        bill.has_gas     = read_int("  Include Gas?                  ", 0, 1);
        bill.has_water   = read_int("  Include Water?                ", 0, 1);
        bill.has_telecom = read_int("  Include Telephone + Internet? ", 0, 1);

        if (bill.has_elec || bill.has_gas || bill.has_water || bill.has_telecom)
            break;
        printf("  Please select at least one service.\n");
    }

    if (bill.has_elec)  bill.elec  = read_meter("Electricity", "kWh");
    if (bill.has_gas)   bill.gas   = read_meter("Gas", "m3");
    if (bill.has_water) bill.water = read_meter("Water", "m3");

    if (bill.has_telecom) {
        printf("\n--- Telephone & Internet ---\n");
        bill.minutes = read_double("  Total call minutes        : ", 0.0);
        while (1) {
            bill.mbps = read_int("  Internet package (4/8/20) : ", 4, 20);
            if (bill.mbps == 4 || bill.mbps == 8 || bill.mbps == 20)
                break;
            printf("  Invalid package. Choose 4, 8, or 20 Mbps.\n");
        }
    }

    display_bill(bill);
}

int main(void) {
    int choice;
    while (1) {
        printf("=== FactureUnique: Multi-Utility Unified Bill ===\n");
        printf("  1. Create a new bill\n");
        printf("  0. Exit\n");

        choice = read_int("Select an option: ", 0, 1);
        if (choice == 1)
            create_new_bill();
        else
            break;
    }
    return 0;
}
