// Konsolinė parduotuvė. Visa logika - ShopFacade (tas pats, kurį naudoja WinForms langas).
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Services/ShopFacade.h"
#include "Services/ShopOptions.h"

namespace {

// Įvestis baigėsi (Ctrl+Z / Ctrl+D) - programa turi išeiti, o ne suktis cikle.
struct InputClosed {};

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw InputClosed{};
    return line;
}

int readInt(const std::string& prompt, int min, int max) {
    while (true) {
        const auto value = parseNumber(readLine(prompt));
        if (value && *value >= min && *value <= max && *value == static_cast<int>(*value))
            return static_cast<int>(*value);
        std::cout << "Įveskite sveiką skaičių nuo " << min << " iki " << max << ".\n";
    }
}

// Meniu iš sąrašo; grąžina pasirinkto elemento indeksą (nuo 0).
int choose(const std::string& title, const std::vector<std::string>& names) {
    std::cout << '\n' << title << ":\n";
    for (std::size_t i = 0; i < names.size(); ++i) std::cout << i + 1 << ". " << names[i] << '\n';
    return readInt("Pasirinkimas: ", 1, static_cast<int>(names.size())) - 1;
}

void printLines(const std::vector<LineInfo>& lines) {
    for (const auto& line : lines)
        std::cout << "- " << line.name << " x " << line.quantity << " = " << line.lineTotal << " EUR\n";
}

void addToCart(ShopFacade& shop) {
    std::cout << "\nPrekės:\n";
    int maxId = 0;
    for (const auto& p : shop.products()) {
        std::cout << p.id << ". " << p.description << " - " << p.price << " EUR\n";
        if (p.id > maxId) maxId = p.id;
    }
    const int id = readInt("Prekės numeris (0 - atgal): ", 0, maxId);
    if (id == 0) return;
    const int quantity = readInt("Kiekis: ", 1, 100);
    std::cout << (shop.addToCart(id, quantity) ? "Pridėta.\n" : "Tokios prekės nėra.\n");
}

void printCart(const ShopFacade& shop) {
    const auto lines = shop.cart();
    if (lines.empty()) {
        std::cout << "Krepšelis tuščias.\n";
        return;
    }
    std::cout << "\nKrepšelis:\n";
    printLines(lines);
}

void checkout(ShopFacade& shop) {
    if (shop.cart().empty()) {
        std::cout << "Krepšelis tuščias - nėra ką apmokėti.\n";
        return;
    }
    const int discount = choose("Nuolaida", shop.discounts());
    std::cout << "Mokėti (su pristatymu): " << shop.total(discount) << " EUR\n";

    const auto payments = shop.payments();
    std::vector<std::string> names;
    for (const auto& payment : payments) names.push_back(payment.name);
    const int payment = choose("Mokėjimo būdas", names);
    const std::string input =
        readLine(payments[static_cast<std::size_t>(payment)].inputPrompt + ": ");

    const CheckoutResult result = shop.checkout(discount, payment, input);
    std::cout << result.message;
    if (!result.message.empty() && result.message.back() != '\n') std::cout << '\n';
}

void printHistory(const ShopFacade& shop) {
    const auto orders = shop.history();
    if (orders.empty()) {
        std::cout << "Užsakymų dar nėra.\n";
        return;
    }
    for (const auto& order : orders) {
        std::cout << "\nUžsakymas #" << order.id << ":\n";
        printLines(order.lines);
    }
}

void run(ShopFacade& shop) {
    while (true) {
        std::cout << "\n1. Įdėti prekę\n2. Krepšelis\n3. Apmokėti\n4. Išvalyti krepšelį\n"
                  << "5. Užsakymų istorija\n0. Išeiti\n";
        const int choice = readInt("Pasirinkimas: ", 0, 5);
        if (choice == 0) return;
        try {
            switch (choice) {
                case 1: addToCart(shop); break;
                case 2: printCart(shop); break;
                case 3: checkout(shop); break;
                case 4: shop.clearCart(); std::cout << "Krepšelis išvalytas.\n"; break;
                case 5: printHistory(shop); break;
            }
        } catch (const std::exception& error) {
            std::cout << "Klaida: " << error.what() << '\n';
        }
    }
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // lietuviškos raidės Windows konsolėje
    SetConsoleCP(CP_UTF8);
#endif
    std::cout << std::fixed << std::setprecision(2);

    try {
        ShopFacade shop("shop.db");   // ta pati duomenų bazė kaip WinForms lango
        run(shop);
    } catch (const InputClosed&) {
        std::cout << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Klaida: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
