#include <functional>
#include <iomanip>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Discounts/NoDiscount.h"
#include "Discounts/PercentDiscount.h"
#include "Discounts/ThreeForTwoDiscount.h"
#include "Orders/Order.h"
#include "Orders/OrderPriceCalculator.h"
#include "Payments/CardPayment.h"
#include "Payments/CashPayment.h"
#include "Payments/PayPalPayment.h"
#include "Products/ProductCatalog.h"
#include "Repositories/FileOrderRepository.h"
#include "Services/OrderService.h"
#include "Services/ReceiptPrinter.h"

namespace {

// Įvestis baigėsi (Ctrl+Z / Ctrl+D) - programa turi išeiti, o ne suktis cikle.
struct InputClosed {};

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw InputClosed{};
    return line;
}

// Priima tik skaičių be pašalinių simbolių.
std::optional<double> parseNumber(const std::string& text) {
    try {
        std::size_t used = 0;
        const double value = std::stod(text, &used);
        if (text.find_first_not_of(" \t\r", used) != std::string::npos) return std::nullopt;
        return value;
    } catch (const std::logic_error&) {
        return std::nullopt;
    }
}

int readInt(const std::string& prompt, int min, int max) {
    while (true) {
        const auto value = parseNumber(readLine(prompt));
        if (value && *value >= min && *value <= max && *value == static_cast<int>(*value))
            return static_cast<int>(*value);
        std::cout << "Įveskite sveiką skaičių nuo " << min << " iki " << max << ".\n";
    }
}

void printCatalog(const IProductCatalog& catalog) {
    std::cout << "\nPrekės:\n";
    for (int id = 1; id <= catalog.size(); ++id) {
        const product& p = *catalog.findById(id);
        std::cout << id << ". " << p.getDescription() << " - " << p.getPrice() << " EUR\n";
    }
}

void printCart(const Order& cart) {
    if (cart.isEmpty()) {
        std::cout << "Krepšelis tuščias.\n";
        return;
    }
    std::cout << "\nKrepšelis:\n";
    for (const auto& item : cart.getItems())
        std::cout << "- " << item.getProduct().getName() << " x " << item.getQuantity() << '\n';
}

void addToCart(const IProductCatalog& catalog, Order& cart) {
    printCatalog(catalog);
    const int id = readInt("Prekės numeris (0 - atgal): ", 0, catalog.size());
    if (id == 0) return;
    const int quantity = readInt("Kiekis: ", 1, 100);
    cart.addItem(*catalog.findById(id), quantity);
    std::cout << "Pridėta.\n";
}

// Meniu punktas: pavadinimas ir kaip sukurti objektą.
template <typename T>
struct Option {
    std::string name;
    std::function<std::unique_ptr<T>()> create;
};

// Meniu sudaromas iš sąrašo, todėl naujam variantui šios funkcijos keisti nereikia.
template <typename T>
std::unique_ptr<T> choose(const std::string& title, const std::vector<Option<T>>& options) {
    std::cout << '\n' << title << ":\n";
    int number = 1;
    for (const auto& option : options)
        std::cout << number++ << ". " << option.name << '\n';
    const int choice = readInt("Pasirinkimas: ", 1, static_cast<int>(options.size()));
    return options[static_cast<std::size_t>(choice - 1)].create();
}

struct Checkout {
    OrderService& service;
    const IPriceCalculator& calculator;
    const ReceiptPrinter& printer;
    const std::vector<Option<IDiscountStrategy>>& discounts;
    const std::vector<Option<IPaymentMethod>>& payments;
};

// true, jei užsakymas apmokėtas ir išsaugotas
bool checkout(Order& cart, const Checkout& shop) {
    if (cart.isEmpty()) {
        std::cout << "Krepšelis tuščias - nėra ką apmokėti.\n";
        return false;
    }
    const auto discount = choose("Nuolaida", shop.discounts);
    const double total = shop.calculator.calculate(cart, *discount);
    std::cout << discount->getName() << ". Mokėti (su pristatymu): " << total << " EUR\n";

    const auto payment = choose("Mokėjimo būdas", shop.payments);
    if (!shop.service.checkout(cart, *payment, *discount)) {
        std::cout << "Mokėjimas nepavyko - patikrinkite duomenis. Krepšelis išsaugotas.\n";
        return false;
    }
    shop.printer.print(cart, total, payment->getName());
    const std::string details = payment->getDetails();
    if (!details.empty()) std::cout << details << '\n';
    return true;
}

void printHistory(const IOrderRepository& repository) {
    const auto orders = repository.getAll();
    if (orders.empty()) {
        std::cout << "Užsakymų dar nėra.\n";
        return;
    }
    for (const auto& order : orders) {
        std::cout << "\nUžsakymas #" << order.getId() << ":\n";
        for (const auto& item : order.getItems())
            std::cout << "- " << item.getProduct().getName() << " x " << item.getQuantity() << '\n';
    }
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // lietuviškos raidės Windows konsolėje
#endif
    std::cout << std::fixed << std::setprecision(2);

    // Vienintelė vieta, kurioje parenkamos konkrečios realizacijos.
    const ProductCatalog catalog;
    // Saugoti tik atmintyje: InMemoryOrderRepository repository;
    FileOrderRepository repository("orders.csv", catalog);
    const OrderPriceCalculator calculator;
    OrderService service(repository, calculator);
    const ReceiptPrinter printer(calculator);

    // Nauja nuolaida ar mokėjimo būdas: nauja klasė ir viena eilutė šiame sąraše.
    const std::vector<Option<IDiscountStrategy>> discounts{
        {"Be nuolaidos", [] { return std::make_unique<NoDiscount>(); }},
        {"Studento (10 %)", [] { return std::make_unique<PercentDiscount>(10, "Studento nuolaida"); }},
        {"Pirk 3, mokėk 2", [] { return std::make_unique<ThreeForTwoDiscount>(); }},
    };
    const std::vector<Option<IPaymentMethod>> payments{
        {"Banko kortelė", [] {
             return std::make_unique<CardPayment>(readLine("Kortelės numeris (16 skaitmenų): "));
         }},
        {"PayPal", [] { return std::make_unique<PayPalPayment>(readLine("PayPal el. paštas: ")); }},
        {"Grynieji", [] {
             return std::make_unique<CashPayment>(
                 parseNumber(readLine("Įnešama suma (EUR): ")).value_or(0.0));
         }},
    };
    const Checkout shop{service, calculator, printer, discounts, payments};

    try {
        auto cart = std::make_unique<Order>();
        while (true) {
            std::cout << "\n1. Įdėti prekę\n2. Krepšelis\n3. Apmokėti\n"
                      << "4. Užsakymų istorija\n0. Išeiti\n";
            const int choice = readInt("Pasirinkimas: ", 0, 4);
            if (choice == 0) break;
            try {
                if (choice == 1) addToCart(catalog, *cart);
                else if (choice == 2) printCart(*cart);
                else if (choice == 3) {
                    if (checkout(*cart, shop))
                        cart = std::make_unique<Order>();
                } else printHistory(repository);
            } catch (const std::runtime_error& error) {
                std::cout << "Klaida: " << error.what() << '\n';
            }
        }
    } catch (const InputClosed&) {
        std::cout << '\n';
    }
}
