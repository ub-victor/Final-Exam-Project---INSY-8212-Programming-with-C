#ifndef BILLING_H
#define BILLING_H

typedef struct {
    float subtotal;
    float vat_amount;
    float service_amount;
    float discount_amount;
    float grand_total;
} BillBreakdown;

// Calculate complete bill
BillBreakdown calculate_bill(float subtotal, const char* promo_code);

// Validate promo codes
int validate_promo_code(const char* code, float* discount_rate);

#endif