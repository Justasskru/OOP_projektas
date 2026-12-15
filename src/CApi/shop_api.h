#pragma once
// C sąsaja parduotuvei - ją kviečia C# WinForms programa (P/Invoke, gui/ShopGui).
// Visos eilutės UTF-8. Grąžinamos `const char*` galioja iki kito kvietimo su tuo pačiu `ShopHandle`.
// Sąrašai grąžinami JSON masyvais. C++ išimtys per šią ribą nepereina.

#ifdef _WIN32
#define SHOP_API __declspec(dllexport)
#else
#define SHOP_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ShopHandle ShopHandle;

// NULL, jei nepavyko; priežastis - shop_open_error().
SHOP_API ShopHandle* shop_open(const char* databasePath);
SHOP_API const char* shop_open_error(void);
SHOP_API void shop_close(ShopHandle* shop);

// Čekio arba klaidos tekstas po paskutinio kvietimo.
SHOP_API const char* shop_last_message(ShopHandle* shop);

// JSON; NULL klaidos atveju (žr. shop_last_message).
SHOP_API const char* shop_products_json(ShopHandle* shop);   // [{"id","description","price"}]
SHOP_API const char* shop_discounts_json(ShopHandle* shop);  // ["pavadinimas", ...]
SHOP_API const char* shop_payments_json(ShopHandle* shop);   // [{"name","inputPrompt"}]
SHOP_API const char* shop_cart_json(ShopHandle* shop);       // [{"name","quantity","lineTotal","shipping"}]
SHOP_API const char* shop_history_json(ShopHandle* shop);    // [{"id","lines":[...]}]

// 1 - pavyko, 0 - ne (žr. shop_last_message).
SHOP_API int shop_add_to_cart(ShopHandle* shop, int productId, int quantity);
SHOP_API void shop_clear_cart(ShopHandle* shop);
SHOP_API int shop_total(ShopHandle* shop, int discountIndex, double* total);
// 1 - apmokėta, shop_last_message() grąžina čekį; 0 - ne, ten klaidos tekstas.
SHOP_API int shop_checkout(ShopHandle* shop, int discountIndex, int paymentIndex,
                           const char* paymentInput);

#ifdef __cplusplus
}
#endif
