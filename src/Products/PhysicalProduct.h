#pragma once
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include "Product.h"
#include "interfaces/IShippable.h"

// Fizinė prekė - siunčiama, pristatymo kaina priklauso nuo svorio.
// OOP - PAVELDĖJIMAS: paveldi Product ir įgyvendina IShippable.
// SOLID - L: tinka visur, kur laukiama Product.
class PhysicalProduct : public Product, public IShippable {
    double weight_;

public:
    PhysicalProduct(std::string name, double price, double weight)
        : Product(std::move(name), price), weight_(weight) {}

    // OOP - POLIMORFIZMAS: savas getDescription() variantas.
    std::string getDescription() const override {
        std::ostringstream weight;
        weight << std::fixed << std::setprecision(2) << weight_;
        return getName() + " (fizinė prekė, " + weight.str() + " kg)";
    }
    double getWeight() const override { return weight_; }
    double calculateShippingCost() const override { return 2.0 + weight_ * 1.5; }
};
