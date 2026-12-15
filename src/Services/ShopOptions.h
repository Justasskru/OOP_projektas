#pragma once
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "interfaces/IDiscountStrategy.h"
#include "interfaces/IPaymentMethod.h"

// Nuolaidų ir mokėjimo būdų sąrašai, bendri konsolei ir grafinei sąsajai.
// Nauja nuolaida ar mokėjimas: nauja klasė ir viena eilutė ShopOptions.cpp.

struct DiscountOption {
    std::string name;
    std::function<std::unique_ptr<IDiscountStrategy>()> create;
};

struct PaymentOption {
    std::string name;
    std::string inputPrompt;   // ko paklausti vartotojo (kortelės nr., el. paštas, suma)
    std::function<std::unique_ptr<IPaymentMethod>(const std::string& input)> create;
};

std::vector<DiscountOption> makeDiscountOptions();
std::vector<PaymentOption> makePaymentOptions();

// Skaičius be pašalinių simbolių; priima ir kablelį (12,50).
std::optional<double> parseNumber(const std::string& text);
