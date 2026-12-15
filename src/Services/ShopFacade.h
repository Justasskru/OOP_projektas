#pragma once
#include <memory>
#include <string>
#include <vector>

// Fasadas grafinei sąsajai (WinForms): viena paprasta klasė vietoje katalogo,
// krepšelio, nuolaidų, mokėjimų ir SQLite saugyklos.
// Antraštėje tik standartiniai tipai (C++14), kad ją galėtų įtraukti C++/CLI kodas;
// visa logika - ShopFacade.cpp (pimpl).

struct ProductInfo {
    int id;
    std::string description;
    double price;
};

struct LineInfo {
    std::string name;
    int quantity;
    double lineTotal;
    double shipping;
};

struct OrderInfo {
    int id;
    std::vector<LineInfo> lines;
};

struct PaymentInfo {
    std::string name;
    std::string inputPrompt;
};

struct CheckoutResult {
    bool success;
    std::string message;   // čekis, jei pavyko, kitaip - klaidos aprašymas
};

class ShopFacade {
    struct Impl;
    std::unique_ptr<Impl> impl_;

public:
    explicit ShopFacade(const std::string& databasePath);   // meta std::runtime_error
    ~ShopFacade();
    ShopFacade(const ShopFacade&) = delete;
    ShopFacade& operator=(const ShopFacade&) = delete;

    std::vector<ProductInfo> products() const;
    std::vector<std::string> discounts() const;
    std::vector<PaymentInfo> payments() const;

    bool addToCart(int productId, int quantity);   // false - nėra prekės arba blogas kiekis
    void clearCart();
    std::vector<LineInfo> cart() const;
    double total(int discountIndex) const;          // su nuolaida ir pristatymu

    CheckoutResult checkout(int discountIndex, int paymentIndex, const std::string& paymentInput);
    std::vector<OrderInfo> history() const;         // meta std::runtime_error
};
