#include <stdio.h>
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

/* Column layout of the bill table (78 characters wide) */
#define DOUBLE_LINE "=============================================================================="
#define SINGLE_LINE "------------------------------------------------------------------------------"
#define ROW_FORMAT  "%-14s %9.2f %9.2f %8.2f %-3s %10.2f %8.2f %10.2f\n"

void display_bill(Bill bill) {
    double before, vat;
    double total_before = 0.0;
    double total_vat = 0.0;

    printf("\n" DOUBLE_LINE "\n");
    printf("                  UNIFIED UTILITY BILL (FACTURE UNIQUE)\n");
    printf(DOUBLE_LINE "\n");
    printf("Customer : %s\n", bill.name);
    printf("Account  : %s\n", bill.account);
    printf("Period   : %s\n", bill.period);
    printf(SINGLE_LINE "\n");
    printf("%-14s %9s %9s %12s %10s %8s %10s\n",
           "Service", "Prev Idx", "Curr Idx", "Consumption", "Before Tax", "VAT", "Total");
    printf(SINGLE_LINE "\n");

    if (bill.has_elec) {
        before = electricity_amount(bill.elec.curr - bill.elec.prev);
        vat = compute_vat(before, ELEC_VAT);
        printf(ROW_FORMAT, "Electricity", bill.elec.prev, bill.elec.curr,
               bill.elec.curr - bill.elec.prev, "kWh", before, vat, before + vat);
        total_before += before;
        total_vat += vat;
    }

    if (bill.has_gas) {
        before = gas_amount(bill.gas.curr - bill.gas.prev);
        vat = compute_vat(before, GAS_VAT);
        printf(ROW_FORMAT, "Gas", bill.gas.prev, bill.gas.curr,
               bill.gas.curr - bill.gas.prev, "m3", before, vat, before + vat);
        total_before += before;
        total_vat += vat;
    }

    if (bill.has_water) {
        before = water_amount(bill.water.curr - bill.water.prev);
        vat = compute_vat(before, WATER_VAT);
        printf(ROW_FORMAT, "Water", bill.water.prev, bill.water.curr,
               bill.water.curr - bill.water.prev, "m3", before, vat, before + vat);
        total_before += before;
        total_vat += vat;
    }

    if (bill.has_telecom) {
        before = phone_amount(bill.minutes, bill.mbps);
        vat = compute_vat(before, TELECOM_VAT);
        /* No indices for telecom: show minutes and package instead */
        printf("%-14s %9s %9s %4.0fm/%2dMbps %10.2f %8.2f %10.2f\n", "Tel + Internet",
               "-", "-", bill.minutes, bill.mbps, before, vat, before + vat);
        total_before += before;
        total_vat += vat;
    }

    printf(SINGLE_LINE "\n");
    /* 14 + 9 + 9 + 12 + 3 spaces = 47 characters before the "Before Tax" column */
    printf("%-47s %10.2f %8.2f %10.2f\n", "TOTAL (DA)",
           total_before, total_vat, total_before + total_vat);
    printf(DOUBLE_LINE "\n\n");
}