#include "ShopOptions.h"
#include <algorithm>
#include <stdexcept>
#include "Discounts/NoDiscount.h"
#include "Discounts/PercentDiscount.h"
#include "Discounts/ThreeForTwoDiscount.h"
#include "Payments/CardPayment.h"
#include "Payments/CashPayment.h"
#include "Payments/PayPalPayment.h"

// SOLID - O: naujai nuolaidai ar mokėjimui pridedama viena eilutė šiuose sąrašuose.
std::vector<DiscountOption> makeDiscountOptions() {
    return {
        {"Be nuolaidos", [] { return std::make_unique<NoDiscount>(); }},
        {"Studento (10 %)", [] { return std::make_unique<PercentDiscount>(10, "Studento nuolaida"); }},
        {"Pirk 3, mokėk 2", [] { return std::make_unique<ThreeForTwoDiscount>(); }},
    };
}

std::vector<PaymentOption> makePaymentOptions() {
    return {
        {"Banko kortelė", "Kortelės numeris (16 skaitmenų)",
         [](const std::string& input) { return std::make_unique<CardPayment>(input); }},
        {"PayPal", "PayPal el. paštas",
         [](const std::string& input) { return std::make_unique<PayPalPayment>(input); }},
        {"Grynieji", "Įnešama suma (EUR)",
         [](const std::string& input) {
             return std::make_unique<CashPayment>(parseNumber(input).value_or(0.0));
         }},
    };
}

std::optional<double> parseNumber(const std::string& text) {
    std::string normalized = text;
    std::replace(normalized.begin(), normalized.end(), ',', '.');
    try {
        std::size_t used = 0;
        const double value = std::stod(normalized, &used);
        if (normalized.find_first_not_of(" \t\r", used) != std::string::npos) return std::nullopt;
        return value;
    } catch (const std::logic_error&) {
        return std::nullopt;
    }
}
