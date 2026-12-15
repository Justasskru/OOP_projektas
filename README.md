# OOP_projektas

Parduotuvė (konsolė ir WinForms langas): prekių krepšelis, nuolaidos, imituojamas mokėjimas, čekis ir užsakymų istorija. Prekės ir užsakymai saugomi SQLite duomenų bazėje.

## Paleidimas

Reikia SQLite bibliotekos: macOS ji jau yra (Xcode Command Line Tools), Linux - `sudo apt install libsqlite3-dev`, Windows naudojama sistemos `winsqlite3` (yra Windows 10/11 SDK), nieko diegti nereikia.

```bash
cmake -S . -B build
cmake --build build
./build/shop
```

Be CMake (g++):

```bash
g++ -std=c++17 -Isrc src/main.cpp src/Orders/*.cpp src/Repositories/*.cpp src/Services/*.cpp src/Products/*.cpp src/Database/*.cpp -lsqlite3 -o shop
```

### WinForms langas (C#, .NET 8, tik Windows)

Langas parašytas C# (`gui/ShopGui`), o visa logika lieka C++: ji sukompiliuojama į `shop_native.dll`, kurią C# kviečia per P/Invoke.

Reikia: Visual Studio 2022 su *Desktop development with C++* ir .NET 8 SDK (`dotnet --version`). CMake ir specialus Visual Studio terminalas **nereikalingi** - užtenka paprasto cmd:

```bash
cd OOP_projektas
dotnet run --project gui\ShopGui
```

`dotnet` pats paleidžia [build_native.bat](build_native.bat), kuris susiranda Visual Studio ir sukompiliuoja C++ kodą (tik jei C++ failai pasikeitė). Šalia sukuriama ir konsolinė programa `build\shop.exe`. Lango duomenų bazė `shop.db` laikoma šalia `ShopGui.exe` (`gui\ShopGui\bin\...`).

Langas: kairėje prekės (dvigubas spragtelėjimas arba „Įdėti į krepšelį“), viduryje krepšelis, nuolaida, suma ir mokėjimas, dešinėje užsakymų istorija. Po apmokėjimo parodomas čekis.

Sluoksniai: `MainForm.cs` (valdikliai) → `ShopClient.cs` (C# fasadas, P/Invoke + JSON) → `src/CApi/shop_api.cpp` (C funkcijos) → `ShopFacade` → C++ klasės.

### Duomenų bazė

Duomenų bazė `shop.db` sukuriama aplanke, iš kurio paleista programa. Pirmą kartą į ją įrašomos numatytosios prekės.

| Lentelė | Stulpeliai |
|---|---|
| `products` | `id`, `type` (`physical`/`digital`), `name`, `price`, `weight`, `url` |
| `orders` | `id`, `created_at` |
| `order_items` | `order_id`, `product_id`, `quantity` |

Duomenis galima peržiūrėti: `sqlite3 shop.db "SELECT * FROM order_items;"`. Norint pradėti iš naujo, užtenka ištrinti `shop.db`.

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
| OCP | Nauja nuolaida ar mokėjimas - nauja klasė ir viena eilutė `Services/ShopOptions.cpp`; meniu, langas ir `OrderService` nesikeičia |
| LSP | Abi prekių rūšys naudojamos per `product` |
| ISP | `IShippable` - tik fizinėms prekėms; `IPriceCalculator` ir `ILinePricer` atskirtos, nes servisui ir čekiui reikia skirtingų metodų |
| Fasadas | `ShopFacade` (C++) ir `ShopClient` (C#) - langas nežino apie SQLite, katalogą ar mokėjimų klases |
| DIP | `OrderService`, `ReceiptPrinter`, `FileOrderRepository` ir `SqliteOrderRepository` priklauso nuo sąsajų; konkrečios klasės parenkamos tik `main()` |
| OCP (sąsaja) | WinForms langas pridėtas nekeičiant nuolaidų, mokėjimų ir saugyklos klasių; nuolaidų ir mokėjimų sąrašas bendras (`Services/ShopOptions.cpp`) |
| OCP (saugykla) | SQLite pridėta naujomis klasėmis `SqliteProductCatalog` ir `SqliteOrderRepository`; `OrderService` ir meniu nepakeisti |
