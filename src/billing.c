#include "billing.h"
#include <string.h>
#include <strings.h>  // For strcasecmp

BillBreakdown calculate_bill(float subtotal, const char* promo_code) {
    BillBreakdown bill;
    bill.subtotal = subtotal;
    
    // Apply promo code discount
    float discount_rate = 0;
    if (promo_code != NULL && strlen(promo_code) > 0) {
        validate_promo_code(promo_code, &discount_rate);
    }
    
    bill.discount_amount = subtotal * discount_rate;
    float after_discount = subtotal - bill.discount_amount;
    
    // Calculate VAT (18%) and service charge (5%) on discounted amount
    bill.vat_amount = after_discount * 0.18;
    bill.service_amount = after_discount * 0.05;
    
    // Calculate grand total
    bill.grand_total = after_discount + bill.vat_amount + bill.service_amount;
    
    return bill;
}

int validate_promo_code(const char* code, float* discount_rate) {
    if (strcasecmp(code, "MEAL10") == 0) {
        *discount_rate = 0.10; // 10% discount
        return 1;
    } else if (strcasecmp(code, "VIP20") == 0) {
        *discount_rate = 0.20; // 20% discount
        return 1;
    }
    
    *discount_rate = 0.0;
    return 0;
}