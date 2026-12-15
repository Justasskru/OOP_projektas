# OOP_projektas

Parduotuvė: prekių krepšelis, nuolaidos, imituojamas mokėjimas, čekis ir užsakymų istorija. Prekės ir užsakymai saugomi SQLite duomenų bazėje. Yra dvi sąsajos - konsolė ir WinForms langas; abi naudoja tą pačią C++ logiką ir tą pačią duomenų bazę.

## Paleidimas Windows (paprastas cmd)

Reikia: Visual Studio 2022 su *Desktop development with C++* ir .NET 8 SDK (`dotnet --version`). CMake ir specialus Visual Studio terminalas nereikalingi.

WinForms langas:

```bash
cd OOP_projektas
dotnet run --project gui\ShopGui
```

`dotnet` pats paleidžia [build_native.bat](build_native.bat), kuris susiranda Visual Studio ir sukompiliuoja C++ kodą (tik jei C++ failai pasikeitė). Kartu sukuriama ir konsolinė programa:

```bash
build\shop.exe
```

C++ dalį galima sukompiliuoti ir atskirai: `build_native.bat`.

## Paleidimas macOS / Linux (tik konsolė)

Reikia SQLite: macOS ji jau yra, Linux - `sudo apt install libsqlite3-dev`.

```bash
cmake -S . -B build
cmake --build build
./build/shop
```

## Duomenų bazė

`shop.db` sukuriama aplanke, iš kurio paleista programa (paleidus abi programas iš projekto aplanko, jos mato tuos pačius užsakymus). Pirmą kartą į ją įrašomos numatytosios prekės. Užsakymo ID suteikia duomenų bazė, kai užsakymas apmokamas.

| Lentelė | Stulpeliai |
|---|---|
| `products` | `id`, `type` (`physical`/`digital`), `name`, `price`, `weight`, `url` |
| `orders` | `id`, `created_at` |
| `order_items` | `order_id`, `product_id`, `quantity` |

Norint pradėti iš naujo, užtenka ištrinti `shop.db`.

## Projekto struktūra

| Aplankas | Kas jame |
|---|---|
| `src/Products` | `Product` ir jos rūšys `PhysicalProduct`, `DigitalProduct`; katalogas iš SQLite |
| `src/Orders` | `Order` (krepšelis/užsakymas), `OrderItem`, `OrderPriceCalculator` |
| `src/Discounts` | nuolaidos: `NoDiscount`, `PercentDiscount`, `ThreeForTwoDiscount` |
| `src/Payments` | mokėjimai: `CardPayment`, `PayPalPayment`, `CashPayment` |
| `src/Repositories` | `SqliteOrderRepository` - užsakymų saugojimas |
| `src/Database` | `SqliteDatabase`, `SqliteStatement`, `SqliteTransaction` - darbas su SQLite |
| `src/Services` | `OrderService` (apmokėjimas), `ReceiptPrinter` (čekis), `ShopOptions` (nuolaidų ir mokėjimų sąrašas), `ShopFacade` |
| `src/interfaces` | sąsajos (`IProductCatalog`, `IOrderRepository`, `IDiscountStrategy`, `IPaymentMethod`, ...) |
| `src/CApi` | C funkcijos, per kurias C# pasiekia `ShopFacade` |
| `src/main.cpp` | konsolės meniu |
| `gui/ShopGui` | C# WinForms langas |

Sluoksniai: konsolė (`main.cpp`) arba langas (`MainForm.cs` → `ShopClient.cs` → `src/CApi`) → `ShopFacade` → C++ klasės → SQLite.

## Demo scenarijus (konsolė)

1. `1` → prekė `1`, kiekis `3` (Knyga).
2. `1` → prekė `2`, kiekis `1` (Ausinės).
3. `1` → prekė `4`, kiekis `1` (E-knyga).
4. `3` → nuolaida `3` (pirk 3, mokėk 2) → mokėjimas `1`, kortelė `1234 5678 9012 3456`.
5. Čekyje bendra suma turi būti **72.15 EUR**.
6. `5` - užsakymų istorija; `0` - išeiti.

Lange tas pats: pasirinkite prekes, nuolaidą „Pirk 3, mokėk 2“, banko kortelę ir spauskite „Apmokėti“.

Klaidų patikrinimas: apmokėti tuščią krepšelį, įvesti trumpą kortelės numerį, per mažą grynųjų sumą, neigiamą kiekį.

## OOP ir SOLID

| Principas | Kur matyti |
|---|---|
| Inkapsuliacija | `Order` - prekių sąrašas privatus, keičiamas tik per `addItem()`/`clear()`; ID suteikiamas vieną kartą (`assignId`) |
| Paveldėjimas | `PhysicalProduct`, `DigitalProduct` paveldi `Product` |
| Polimorfizmas | `OrderService::checkout` kviečia `pay()` bet kuriam mokėjimo būdui; `apply()` bet kuriai nuolaidai |
| SRP | `OrderPriceCalculator` skaičiuoja, `ReceiptPrinter` spausdina, `Order` saugo duomenis, `SqliteOrderRepository` saugo į DB |
| OCP | Nauja nuolaida ar mokėjimas - nauja klasė ir viena eilutė `Services/ShopOptions.cpp`; konsolė, langas ir `OrderService` nesikeičia |
| LSP | Abi prekių rūšys naudojamos per `Product` |
| ISP | `IShippable` - tik fizinėms prekėms; `IPriceCalculator` ir `ILinePricer` atskirtos, nes servisui ir čekiui reikia skirtingų metodų |
| DIP | `OrderService`, `ReceiptPrinter` ir `SqliteOrderRepository` priklauso nuo sąsajų; konkrečios klasės sujungiamos tik `ShopFacade` |
| Fasadas | `ShopFacade` (C++) ir `ShopClient` (C#) - konsolė ir langas nežino apie SQLite, katalogą ar mokėjimų klases |
| Strategija | Nuolaidos (`IDiscountStrategy`) ir mokėjimai (`IPaymentMethod`) parenkami vykdymo metu |
