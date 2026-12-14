# OOP_projektas

Konsolinė parduotuvė: prekių krepšelis, nuolaidos, imituojamas mokėjimas, čekis ir užsakymų istorija.

## Paleidimas

```bash
cmake -S . -B build
cmake --build build
./build/shop
```

Be CMake (g++):

```bash
g++ -std=c++17 -Isrc src/main.cpp src/Orders/*.cpp src/Repositories/*.cpp src/Services/*.cpp -o shop
```

Užsakymai saugomi faile `orders.csv` (aplanke, iš kurio paleista programa).

## Demo scenarijus

1. `1` → prekė `1`, kiekis `3` (Knyga).
2. `1` → prekė `2`, kiekis `1` (Ausinės).
3. `1` → prekė `4`, kiekis `1` (E-knyga).
4. `3` → nuolaida `3` (pirk 3, mokėk 2) → mokėjimas `1`, kortelė `1234 5678 9012 3456`.
5. Čekyje bendra suma turi būti **72.15 EUR**.
6. `4` - užsakymų istorija; `0` - išeiti.

Klaidų patikrinimas: apmokėti tuščią krepšelį, įvesti trumpą kortelės numerį, neigiamą kiekį.

## OOP ir SOLID

| Principas | Kur matyti |
|---|---|
| Inkapsuliacija | `Order` - prekių sąrašas privatus, keičiamas tik per `addItem()` |
| Paveldėjimas | `PhysicalProduct`, `DigitalProduct` paveldi `product` |
| Polimorfizmas | `OrderService::checkout` kviečia `pay()` bet kuriam mokėjimo būdui |
| SRP | `OrderPriceCalculator` skaičiuoja, `ReceiptPrinter` spausdina, `Order` saugo duomenis |
| OCP | Nauja nuolaida ar mokėjimas - nauja klasė ir viena eilutė sąraše `main()`; meniu ir `OrderService` nesikeičia |
| LSP | Abi prekių rūšys naudojamos per `product` |
| ISP | `IShippable` - tik fizinėms prekėms; `IPriceCalculator` ir `ILinePricer` atskirtos, nes servisui ir čekiui reikia skirtingų metodų |
| DIP | `OrderService`, `ReceiptPrinter` ir `FileOrderRepository` priklauso nuo sąsajų; konkrečios klasės parenkamos tik `main()` |
