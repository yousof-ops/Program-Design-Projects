/*
 * Name: Yousof Osman
 * Program: AC Rental Charge Calculator (Project 3)
 * Description: Calculates the rental cost of air conditioners using
 *              three arrays to store pricing data (first day, daily rate,
 *              and weekly maximum). Validates user input and prints the
 *              total charge following the specified rules.
 */

#include <stdio.h>

#define NUM_TYPES 4

/* Calculates the rental charge using array-based pricing. */
int calculate_charge(int first_day, int daily_rate, int weekly_max, int days)
{
    int charge = 0;
    int full_weeks = 0;
    int remaining_days = 0;

    if (days == 0) {
        return 0;
    }

    /* First-day charge does NOT apply if rental exceeds one week */
    if (days > 7) {
        full_weeks = days / 7;
        remaining_days = days % 7;

        charge += full_weeks * weekly_max;

        if (remaining_days > 0) {
            int remainder_cost = remaining_days * daily_rate;
            if (remainder_cost > weekly_max) {
                remainder_cost = weekly_max;
            }
            charge += remainder_cost;
        }
    } else {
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

    /* Pricing arrays (index 0 corresponds to selection 1, etc.) */
    int first_day_charge[NUM_TYPES] = {50, 60, 80, 200};
    int daily_rate_after_first[NUM_TYPES] = {30, 35, 50, 120};
    int weekly_max_charge[NUM_TYPES] = {160, 200, 280, 550};

    printf("Please select from four types of AC: 1, 2, 3, and 4\n");
    printf("Enter selection:");
    if (scanf("%d", &selection) != 1 || selection < 1 || selection > 4) {
        printf("Invalid selection. Select from 1 to 4.\n");
        return 0;
    }

    printf("Enter days:");
    if (scanf("%d", &days) != 1 || days < 0) {
        printf("Invalid days.\n");
        return 0;
    }

    /* Convert selection (1–4) to array index (0–3) */
    charge = calculate_charge(
        first_day_charge[selection - 1],
        daily_rate_after_first[selection - 1],
        weekly_max_charge[selection - 1],
        days
    );

    printf("Charge($): %d\n", charge);

    return 0;
}
