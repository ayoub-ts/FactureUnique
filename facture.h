#ifndef FACTURE_H
#define FACTURE_H

/* Electricity tariffs (Annex A) */
#define ELEC_LIMIT_1        100.0
#define ELEC_LIMIT_2        300.0
#define ELEC_RATE_1         2.00
#define ELEC_RATE_2         4.00
#define ELEC_RATE_3         6.00
#define ELEC_FIXED_FEE      100.00
#define ELEC_VAT            0.09

/* Gas tariffs (Annex A) */
#define GAS_LIMIT_1         100.0
#define GAS_LIMIT_2         300.0
#define GAS_RATE_1          1.50
#define GAS_RATE_2          3.00
#define GAS_RATE_3          4.50
#define GAS_FIXED_FEE       50.00
#define GAS_VAT             0.09

/* Water tariffs (Annex A) */
#define WATER_LIMIT_1       20.0
#define WATER_LIMIT_2       40.0
#define WATER_RATE_1        6.00
#define WATER_RATE_2        20.00
#define WATER_RATE_3        40.00
#define WATER_SANITATION    0.10
#define WATER_FIXED_FEE     100.00
#define WATER_VAT           0.09

/* Telephone + Internet tariffs (Annex A) */
#define PHONE_SUBSCRIPTION  600.00
#define PHONE_FREE_MIN      100.0
#define PHONE_EXTRA_RATE    3.00
#define NET_4_MBPS          1000.00
#define NET_8_MBPS          1500.00
#define NET_20_MBPS         2500.00
#define TELECOM_VAT         0.19

#define MAX_STR             64

/* Previous and current meter readings */
typedef struct {
    double prev;
    double curr;
} Meter;

/* Customer details and chosen services */
typedef struct {
    char name[MAX_STR];
    char account[MAX_STR];
    char period[MAX_STR];

    int has_elec;
    Meter elec;

    int has_gas;
    Meter gas;

    int has_water;
    Meter water;

    int has_telecom;
    double minutes;
    int mbps;
} Bill;

double electricity_amount(double kwh);
double gas_amount(double m3);
double water_amount(double m3);
double phone_amount(double minutes, int mbps);
double compute_vat(double amount, double vat_rate);
void display_bill(Bill bill);

#endif