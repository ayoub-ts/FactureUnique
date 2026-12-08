#include <stdio.h>
#include <string.h>
#include "bill.h"

/* Computes cost across 3 progressive tiers */
double progressive_amount(double units, double limit1, double limit2,
                          double rate1, double rate2, double rate3) {
    if (units <= limit1)
        return units * rate1;
    else if (units <= limit2)
        return limit1 * rate1 + (units - limit1) * rate2;
    else
        return limit1 * rate1 + (limit2 - limit1) * rate2 + (units - limit2) * rate3;
}

double electricity_amount(double kwh) {
    return progressive_amount(kwh, ELEC_LIMIT_1, ELEC_LIMIT_2,
                              ELEC_RATE_1, ELEC_RATE_2, ELEC_RATE_3) + ELEC_FIXED_FEE;
}

double gas_amount(double m3) {
    return progressive_amount(m3, GAS_LIMIT_1, GAS_LIMIT_2,
                              GAS_RATE_1, GAS_RATE_2, GAS_RATE_3) + GAS_FIXED_FEE;
}

double water_amount(double m3) {
    double base = progressive_amount(m3, WATER_LIMIT_1, WATER_LIMIT_2,
                                     WATER_RATE_1, WATER_RATE_2, WATER_RATE_3);
    return base + (base * WATER_SANITATION) + WATER_FIXED_FEE;
}

double phone_amount(double minutes, int mbps) {
    double extra_min = (minutes > PHONE_FREE_MIN) ? (minutes - PHONE_FREE_MIN) : 0.0;
    double net_fee = 0.0;

    if (mbps == 4)       net_fee = NET_4_MBPS;
    else if (mbps == 8)  net_fee = NET_8_MBPS;
    else if (mbps == 20) net_fee = NET_20_MBPS;

    return PHONE_SUBSCRIPTION + (extra_min * PHONE_EXTRA_RATE) + net_fee;
}

double compute_vat(double amount, double vat_rate) {
    return amount * vat_rate;
}

/* Prints a right-aligned amount, using scientific notation if it exceeds width */
void print_num(double val, int width) {
    char buf[64];
    snprintf(buf, sizeof(buf), "%.2f", val);
    if ((int)strlen(buf) > width)
        snprintf(buf, sizeof(buf), "%.2e", val);
    printf("%*s", width, buf);
}

/* Prints Before Tax, VAT, and Total columns for one row */
void print_amounts(double ht, double vat) {
    print_num(ht, 10);
    printf("  ");
    print_num(vat, 8);
    printf("  ");
    print_num(ht + vat, 10);
    printf("\n");
}

/* Prints one metered utility row */
void print_meter_row(const char name[], Meter m, const char unit[],
                     double ht, double vat) {
    printf("%-14s  ", name);
    print_num(m.prev, 10);
    printf("  ");
    print_num(m.curr, 10);
    printf("  ");
    print_num(m.curr - m.prev, 8);
    printf(" %-3s  ", unit);
    print_amounts(ht, vat);
}

/* Prints the telephone and internet row */
void print_telecom_row(double minutes, int mbps, double ht, double vat) {
    char cons_buf[32];
    snprintf(cons_buf, sizeof(cons_buf), "%.0fm/%dMbps", minutes, mbps);
    if ((int)strlen(cons_buf) > 12)
        snprintf(cons_buf, sizeof(cons_buf), "%.1em/%dM", minutes, mbps);
    if ((int)strlen(cons_buf) > 12)
        snprintf(cons_buf, sizeof(cons_buf), "%.0em/%dM", minutes, mbps);
    printf("%-14s  %10s  %10s  %12s  ", "Tel + Internet", "-", "-", cons_buf);
    print_amounts(ht, vat);
}

void display_bill(Bill bill) {
    double total_ht = 0.0;
    double total_vat = 0.0;

    printf("\n======================================================================================\n");
    printf("                         UNIFIED UTILITY BILL (FACTURE UNIQUE)\n");
    printf("======================================================================================\n");
    printf("Customer : %s\n", bill.name);
    printf("Account  : %s\n", bill.account);
    printf("Period   : %s\n", bill.period);
    printf("--------------------------------------------------------------------------------------\n");
    printf("%-14s  %10s  %10s  %12s  %10s  %8s  %10s\n",
           "Service", "Prev Idx", "Curr Idx", "Consumption", "Before Tax", "VAT", "Total");
    printf("--------------------------------------------------------------------------------------\n");

    if (bill.has_elec) {
        double ht  = electricity_amount(bill.elec.curr - bill.elec.prev);
        double vat = compute_vat(ht, ELEC_VAT);
        print_meter_row("Electricity", bill.elec, "kWh", ht, vat);
        total_ht += ht;
        total_vat += vat;
    }

    if (bill.has_gas) {
        double ht  = gas_amount(bill.gas.curr - bill.gas.prev);
        double vat = compute_vat(ht, GAS_VAT);
        print_meter_row("Gas", bill.gas, "m3", ht, vat);
        total_ht += ht;
        total_vat += vat;
    }

    if (bill.has_water) {
        double ht  = water_amount(bill.water.curr - bill.water.prev);
        double vat = compute_vat(ht, WATER_VAT);
        print_meter_row("Water", bill.water, "m3", ht, vat);
        total_ht += ht;
        total_vat += vat;
    }

    if (bill.has_telecom) {
        double ht  = phone_amount(bill.minutes, bill.mbps);
        double vat = compute_vat(ht, TELECOM_VAT);
        print_telecom_row(bill.minutes, bill.mbps, ht, vat);
        total_ht += ht;
        total_vat += vat;
    }

    printf("--------------------------------------------------------------------------------------\n");
    printf("%-52s  ", "TOTAL (DA)");
    print_amounts(total_ht, total_vat);
    printf("======================================================================================\n\n");
}