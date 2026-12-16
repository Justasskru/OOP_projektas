#include "ReceiptPrinter.h"
#include <iomanip>
#include <sstream>

void ReceiptPrinter::print(const Order& order, const std::string& discountName, double total,
                           const std::string& paymentName) const {
    std::ostringstream receipt;   // kad nepakeistume out_ formatavimo
    receipt << std::fixed << std::setprecision(2);
    receipt << "\n========== ČEKIS (užsakymas #" << order.getId() << ") ==========\n";

    for (const auto& item : order.getItems()) {
        const Product& p = item.getProduct();
        receipt << p.getName() << "  " << item.getQuantity() << " x " << p.getPrice()
                << " = " << pricer_.lineTotal(item) << " EUR\n";
        const double shipping = pricer_.lineShipping(item);
        if (shipping > 0)
            receipt << "  pristatymas: " << shipping << " EUR\n";
    }

    receipt << "------------------------------------------\n"
            << "Nuolaida: " << discountName << '\n'
            << "Mokėjimo būdas: " << paymentName << '\n'
            << "Iš viso: " << total << " EUR\n";
    out_ << receipt.str();
}
