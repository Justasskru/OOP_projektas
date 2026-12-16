#include "ShopFacade.h"
#include <sstream>
#include <stdexcept>
#include "Database/SqliteDatabase.h"
#include "Orders/Order.h"
#include "Orders/OrderPriceCalculator.h"
#include "Products/SqliteProductCatalog.h"
#include "Repositories/SqliteOrderRepository.h"
#include "Services/OrderService.h"
#include "Services/ReceiptPrinter.h"
#include "Services/ShopOptions.h"

// Narių tvarka svarbi: duomenų bazė turi būti sukurta pirma ir sunaikinta paskutinė.
struct ShopFacade::Impl {
    SqliteDatabase database;
    SqliteProductCatalog catalog;
    SqliteOrderRepository repository;
    OrderPriceCalculator calculator;
    OrderService service;
    std::vector<DiscountOption> discountOptions = makeDiscountOptions();
    std::vector<PaymentOption> paymentOptions = makePaymentOptions();
    Order cart;   // dar neišsaugotas užsakymas

    // DEPENDENCY INJECTION: čia sukurti objektai sujungiami tarpusavyje.
    explicit Impl(const std::string& path)
        : database(path),
          catalog(database),
          repository(database, catalog),
          service(repository, calculator) {}

    std::vector<LineInfo> lines(const Order& order) const {
        std::vector<LineInfo> result;
        for (const auto& item : order.getItems())
            result.push_back({item.getProduct().getName(), item.getQuantity(),
                              calculator.lineTotal(item), calculator.lineShipping(item)});
        return result;
    }

    const DiscountOption& discountAt(int index) const {
        if (index < 0 || index >= static_cast<int>(discountOptions.size()))
            throw std::out_of_range("Nėra tokios nuolaidos");
        return discountOptions[static_cast<std::size_t>(index)];
    }
};

ShopFacade::ShopFacade(const std::string& databasePath)
    : impl_(std::make_unique<Impl>(databasePath)) {}

ShopFacade::~ShopFacade() = default;

std::vector<ProductInfo> ShopFacade::products() const {
    std::vector<ProductInfo> result;
    for (const int id : impl_->catalog.ids()) {
        const Product* p = impl_->catalog.findById(id);
        result.push_back({id, p->getDescription(), p->getPrice()});
    }
    return result;
}

std::vector<std::string> ShopFacade::discounts() const {
    std::vector<std::string> result;
    for (const auto& option : impl_->discountOptions) result.push_back(option.name);
    return result;
}

std::vector<PaymentInfo> ShopFacade::payments() const {
    std::vector<PaymentInfo> result;
    for (const auto& option : impl_->paymentOptions)
        result.push_back({option.name, option.inputPrompt});
    return result;
}

bool ShopFacade::addToCart(int productId, int quantity) {
    const Product* found = impl_->catalog.findById(productId);
    if (!found || quantity <= 0) return false;
    impl_->cart.addItem(*found, quantity);
    return true;
}

void ShopFacade::clearCart() { impl_->cart.clear(); }

std::vector<LineInfo> ShopFacade::cart() const { return impl_->lines(impl_->cart); }

double ShopFacade::total(int discountIndex) const {
    const auto discount = impl_->discountAt(discountIndex).create();
    return impl_->calculator.calculate(impl_->cart, *discount);
}

CheckoutResult ShopFacade::checkout(int discountIndex, int paymentIndex,
                                    const std::string& paymentInput) {
    Order& cart = impl_->cart;
    if (cart.isEmpty()) return {false, "Krepšelis tuščias - nėra ką apmokėti."};
    if (paymentIndex < 0 || paymentIndex >= static_cast<int>(impl_->paymentOptions.size()))
        return {false, "Pasirinkite mokėjimo būdą."};

    try {
        const auto discount = impl_->discountAt(discountIndex).create();
        const auto payment =
            impl_->paymentOptions[static_cast<std::size_t>(paymentIndex)].create(paymentInput);
        const double total = impl_->calculator.calculate(cart, *discount);

        if (!impl_->service.checkout(cart, *payment, *discount))
            return {false, "Mokėjimas nepavyko - patikrinkite mokėjimo duomenis. Krepšelis nepakeistas."};

        std::ostringstream receipt;
        ReceiptPrinter(impl_->calculator, receipt)
            .print(cart, discount->getName(), total, payment->getName());
        const std::string details = payment->getDetails();
        if (!details.empty()) receipt << details << '\n';

        cart = Order();   // naujas krepšelis kitam užsakymui
        return {true, receipt.str()};
    } catch (const std::exception& error) {
        return {false, std::string("Klaida: ") + error.what()};
    }
}

std::vector<OrderInfo> ShopFacade::history() const {
    std::vector<OrderInfo> result;
    for (const auto& order : impl_->repository.getAll())
        result.push_back({order.getId(), impl_->lines(order)});
    return result;
}
