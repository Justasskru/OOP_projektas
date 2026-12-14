#include "FileOrderRepository.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

FileOrderRepository::FileOrderRepository(std::string path, const IProductCatalog& catalog)
    : path_(std::move(path)), catalog_(catalog) {
    getAll();   // perskaičius seną failą, nauji užsakymų ID tęsiasi toliau
}

void FileOrderRepository::save(const Order& order) {
    std::ofstream file(path_, std::ios::app);
    if (!file)
        throw std::runtime_error("Nepavyko atidaryti failo: " + path_);

    for (const auto& item : order.getItems())
        file << order.getId() << ';' << catalog_.idOf(item.getProduct()) << ';'
             << item.getQuantity() << '\n';

    file.flush();
    if (!file)
        throw std::runtime_error("Nepavyko įrašyti į failą: " + path_);
}

std::vector<Order> FileOrderRepository::getAll() const {
    std::vector<Order> orders;
    std::ifstream file(path_);
    if (!file) return orders;   // failo dar nėra - užsakymų nėra

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream row(line);
        int orderId = 0, productId = 0, quantity = 0;
        char first = 0, second = 0;
        if (!(row >> orderId >> first >> productId >> second >> quantity) ||
            first != ';' || second != ';')
            continue;   // sugadinta eilutė praleidžiama

        const product* found = catalog_.findById(productId);
        if (!found || orderId <= 0 || quantity <= 0) continue;

        if (orders.empty() || orders.back().getId() != orderId)
            orders.emplace_back(orderId);
        orders.back().addItem(*found, quantity);
    }
    return orders;
}

std::optional<Order> FileOrderRepository::findById(int id) const {
    for (const auto& order : getAll())
        if (order.getId() == id) return order;
    return std::nullopt;
}
