/*
 * Name: Yousof Osman
 * Program: AC Rental Charge Calculator
 * Description: Prompts the user for an AC selection (1-4) and number of rental days (>= 0),
 *              then calculates and prints the rental charge using the given pricing rules,
 *              including weekly caps and the special first-day rule.
 */

#include <stdio.h>

#define NUM_TYPES 4

/* Pricing table indices (selection 1..4 maps to index 0..3) */
#define MINI_COOLER 0
#define MINI_XL     1
#define ONE_TON     2
#define FIVE_TON    3

/* Calculates the rental charge based on pricing rules. */
int calculate_charge(int first_day, int daily_rate, int weekly_max, int days)
{
    int charge = 0;
    int full_weeks = 0;
    int remaining_days = 0;

    if (days == 0) {
        return 0;
    }

    /* If rental is more than one week, first-day flat charge does NOT apply at all. */
    if (days > 7) {
        full_weeks = days / 7;
        remaining_days = days % 7;

        charge += full_weeks * weekly_max;

        /* Remaining time (< 1 week) uses daily_rate, capped by weekly_max if needed. */
        if (remaining_days > 0) {
            int remainder_cost = remaining_days * daily_rate;
            if (remainder_cost > weekly_max) {
                remainder_cost = weekly_max;
            }
            charge += remainder_cost;
        }
    } else {
        /* For 1..7 days: first day + (days-1)*daily_rate, capped by weekly_max. */
        charge = first_day + (days - 1) * daily_rate;
        if (charge > weekly_max) {
            charge = weekly_max;
        }
    }

    return charge;
}

int main(void)
{
    int selection = 0;
    int days = 0;
    int charge = 0;

    /* Use arrays for clean, readable mapping from selection to rates. */
    const int first_day_charge[NUM_TYPES] = {50, 60, 80, 200};
    const int daily_rate_after_first[NUM_TYPES] = {30, 35, 50, 120};
    const int weekly_max_charge[NUM_TYPES] = {160, 200, 280, 550};

    printf("Please select from four types of AC: 1, 2, 3, and 4\n");
    printf("Enter selection:");
    if (scanf("%d", &selection) != 1) {
        /* If input is not an integer, treat as invalid selection range. */
        printf("Invalid selection. Select from 1 to 4.\n");
        return 0;
    }

    if (selection < 1 || selection > 4) {
        printf("Invalid selection. Select from 1 to 4.\n");
        return 0;
    }

    printf("Enter days:");
    if (scanf("%d", &days) != 1) {
        /* If input is not an integer, treat as invalid days. */
        printf("Invalid days.\n");
        return 0;
    }

    if (days < 0) {
        printf("Invalid days.\n");
        return 0;
    }

    /* Convert selection (1..4) to array index (0..3). */
    {
        int idx = selection - 1;
        charge = calculate_charge(first_day_charge[idx],
                                  daily_rate_after_first[idx],
                                  weekly_max_charge[idx],
                                  days);
    }

    printf("Charge($): %d\n", charge);
    return 0;
}
