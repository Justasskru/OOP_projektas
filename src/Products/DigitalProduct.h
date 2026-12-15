#pragma once
#include <string>
#include <utility>
#include "Product.h"

// Skaitmeninė prekė - nesiunčiama, todėl neįgyvendina IShippable.
class DigitalProduct : public Product {
    std::string downloadUrl_;

public:
    DigitalProduct(std::string name, double price, std::string downloadUrl)
        : Product(std::move(name), price), downloadUrl_(std::move(downloadUrl)) {}

    std::string getDescription() const override { return getName() + " (skaitmeninė prekė)"; }
    const std::string& getDownloadUrl() const { return downloadUrl_; }
};
