#pragma once
#include <string>
#include <utility>

// Bazinė prekės klasė. Konkrečios rūšys: PhysicalProduct, DigitalProduct.
// OOP - ABSTRAKCIJA: bendra bazinė klasė, jos objekto sukurti negalima.
// OOP - INKAPSULIACIJA: name_ ir price_ privatūs, iš išorės tik skaitomi.
class Product {
    std::string name_;
    double price_;

public:
    Product(std::string name, double price) : name_(std::move(name)), price_(price) {}
    virtual ~Product() = default;

    const std::string& getName() const { return name_; }
    double getPrice() const { return price_; }

    // OOP - ABSTRAKCIJA: grynai virtualus metodas, realizuoja vaikinės klasės.
    virtual std::string getDescription() const = 0;
};
