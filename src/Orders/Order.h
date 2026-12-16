#pragma once
#include <vector>
#include "OrderItem.h"

// Užsakymas (kol neapmokėtas - krepšelis).
// ID suteikia saugykla, kai užsakymas išsaugomas; iki tol ID = 0.
// OOP - INKAPSULIACIJA: id_ ir items_ privatūs, keičiami tik per metodus.
// SOLID - S: klasė tik saugo užsakymo prekes, kainos neskaičiuoja.
class Order {
    int id_ = 0;
    std::vector<OrderItem> items_;

public:
    Order() = default;
    explicit Order(int id);   // jau išsaugotam užsakymui (nuskaitant iš saugyklos)

    void addItem(const Product& item, int quantity);   // ta pati prekė - didinamas kiekis
    void clear() { items_.clear(); }

    // Kviečia tik saugykla; ID galima suteikti vieną kartą.
    void assignId(int id);

    int getId() const { return id_; }
    bool isSaved() const { return id_ != 0; }
    bool isEmpty() const { return items_.empty(); }
    const std::vector<OrderItem>& getItems() const { return items_; }
};
