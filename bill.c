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

void display_bill(Bill bill) {
    double total_ht = 0.0;
    double total_vat = 0.0;

    printf("\n==============================================================================\n");
    printf("                      UNIFIED UTILITY BILL (FACTURE UNIQUE)\n");
    printf("==============================================================================\n");
    printf("Customer : %s\n", bill.name);
    printf("Account  : %s\n", bill.account);
    printf("Period   : %s\n\n", bill.period);

    printf("%-14s %9s %9s %-12s %10s %8s %10s\n",
           "Service", "Prev Idx", "Curr Idx", "Consumption", "Before Tax", "VAT", "Total");
    printf("------------------------------------------------------------------------------\n");

    if (bill.has_elec) {
        double cons = bill.elec.curr - bill.elec.prev;
        double ht   = electricity_amount(cons);
        double vat  = compute_vat(ht, ELEC_VAT);
        printf("%-14s %9.2f %9.2f %8.2f %-3s %10.2f %8.2f %10.2f\n",
               "Electricity", bill.elec.prev, bill.elec.curr, cons, "kWh", ht, vat, ht + vat);
        total_ht += ht;
        total_vat += vat;
    }

    if (bill.has_gas) {
        double cons = bill.gas.curr - bill.gas.prev;
        double ht   = gas_amount(cons);
        double vat  = compute_vat(ht, GAS_VAT);
        printf("%-14s %9.2f %9.2f %8.2f %-3s %10.2f %8.2f %10.2f\n",
               "Gas", bill.gas.prev, bill.gas.curr, cons, "m3", ht, vat, ht + vat);
        total_ht += ht;
        total_vat += vat;
    }

    if (bill.has_water) {
        double cons = bill.water.curr - bill.water.prev;
        double ht   = water_amount(cons);
        double vat  = compute_vat(ht, WATER_VAT);
        printf("%-14s %9.2f %9.2f %8.2f %-3s %10.2f %8.2f %10.2f\n",
               "Water", bill.water.prev, bill.water.curr, cons, "m3", ht, vat, ht + vat);
        total_ht += ht;
        total_vat += vat;
    }

    if (bill.has_telecom) {
        double ht  = phone_amount(bill.minutes, bill.mbps);
        double vat = compute_vat(ht, TELECOM_VAT);
        printf("%-14s %9s %9s %4.0fm/%2dMbps %10.2f %8.2f %10.2f\n",
               "Tel + Internet", "-", "-", bill.minutes, bill.mbps, ht, vat, ht + vat);
        total_ht += ht;
        total_vat += vat;
    }

    printf("------------------------------------------------------------------------------\n");
    printf("%-47s %10.2f %8.2f %10.2f\n",
           "TOTAL (DA)", total_ht, total_vat, total_ht + total_vat);
    printf("==============================================================================\n\n");
}