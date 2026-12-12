#include <stdio.h>
#include "facture.h"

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

/* Prints one metered utility row (Electricity, Gas, or Water) */
void print_row(const char name[], Meter m, const char unit[],
               double before, double vat) {
    printf("%-14s %9.2f %9.2f %8.2f %-3s %10.2f %8.2f %10.2f\n",
           name, m.prev, m.curr, m.curr - m.prev, unit, before, vat, before + vat);
}

void display_bill(Bill bill) {
    /* 1. Compute amounts before tax (0 if service is not selected) */
    double elec  = bill.has_elec    ? electricity_amount(bill.elec.curr - bill.elec.prev) : 0.0;
    double gas   = bill.has_gas     ? gas_amount(bill.gas.curr - bill.gas.prev)           : 0.0;
    double water = bill.has_water   ? water_amount(bill.water.curr - bill.water.prev)     : 0.0;
    double tel   = bill.has_telecom ? phone_amount(bill.minutes, bill.mbps)               : 0.0;

    /* 2. Compute VAT and totals */
    double elec_vat  = compute_vat(elec, ELEC_VAT);
    double gas_vat   = compute_vat(gas, GAS_VAT);
    double water_vat = compute_vat(water, WATER_VAT);
    double tel_vat   = compute_vat(tel, TELECOM_VAT);

    double total_before = elec + gas + water + tel;
    double total_vat    = elec_vat + gas_vat + water_vat + tel_vat;

    /* 3. Print header, selected service rows, and totals */
    printf("\n==============================================================================\n");
    printf("                  UNIFIED UTILITY BILL (FACTURE UNIQUE)\n");
    printf("==============================================================================\n");
    printf("Customer : %s\nAccount  : %s\nPeriod   : %s\n",
           bill.name, bill.account, bill.period);
    printf("------------------------------------------------------------------------------\n");
    printf("%-14s %9s %9s %12s %10s %8s %10s\n",
           "Service", "Prev Idx", "Curr Idx", "Consumption", "Before Tax", "VAT", "Total");
    printf("------------------------------------------------------------------------------\n");

    if (bill.has_elec)  print_row("Electricity", bill.elec,  "kWh", elec,  elec_vat);
    if (bill.has_gas)   print_row("Gas",         bill.gas,   "m3",  gas,   gas_vat);
    if (bill.has_water) print_row("Water",       bill.water, "m3",  water, water_vat);
    if (bill.has_telecom)
        printf("%-14s %9s %9s %4.0fm/%2dMbps %10.2f %8.2f %10.2f\n",
               "Tel + Internet", "-", "-", bill.minutes, bill.mbps, tel, tel_vat, tel + tel_vat);

    printf("------------------------------------------------------------------------------\n");
    printf("%-47s %10.2f %8.2f %10.2f\n",
           "TOTAL (DA)", total_before, total_vat, total_before + total_vat);
    printf("==============================================================================\n\n");
}