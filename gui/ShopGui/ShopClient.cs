using System.Runtime.InteropServices;
using System.Text.Json;

namespace ShopGui;

// Duomenys, gaunami iš C++ (JSON -> C# įrašai).
public record ProductInfo(int Id, string Description, double Price);
public record LineInfo(string Name, int Quantity, double LineTotal, double Shipping);
public record OrderInfo(int Id, List<LineInfo> Lines);
public record PaymentInfo(string Name, string InputPrompt);
public record CheckoutResult(bool Success, string Message);

public class ShopException(string message) : Exception(message);

// C funkcijos iš shop_native.dll (src/CApi/shop_api.h).
internal static class NativeMethods
{
    private const string Library = "shop_native";

    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr shop_open([MarshalAs(UnmanagedType.LPUTF8Str)] string databasePath);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr shop_open_error();
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern void shop_close(IntPtr shop);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr shop_last_message(IntPtr shop);

    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr shop_products_json(IntPtr shop);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr shop_discounts_json(IntPtr shop);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr shop_payments_json(IntPtr shop);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr shop_cart_json(IntPtr shop);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern IntPtr shop_history_json(IntPtr shop);

    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern int shop_add_to_cart(IntPtr shop, int productId, int quantity);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern void shop_clear_cart(IntPtr shop);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern int shop_total(IntPtr shop, int discountIndex, out double total);
    [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
    public static extern int shop_checkout(IntPtr shop, int discountIndex, int paymentIndex,
                                           [MarshalAs(UnmanagedType.LPUTF8Str)] string paymentInput);
}

// C# pusės fasadas: paslepia P/Invoke ir JSON, forma dirba tik su šia klase.
public sealed class ShopClient : IDisposable
{
    private static readonly JsonSerializerOptions JsonOptions = new(JsonSerializerDefaults.Web);
    private IntPtr _handle;

    public ShopClient(string databasePath)
    {
        _handle = NativeMethods.shop_open(databasePath);
        if (_handle == IntPtr.Zero)
            throw new ShopException(Text(NativeMethods.shop_open_error()));
    }

    public IReadOnlyList<ProductInfo> Products() => Read<List<ProductInfo>>(NativeMethods.shop_products_json);
    public IReadOnlyList<string> Discounts() => Read<List<string>>(NativeMethods.shop_discounts_json);
    public IReadOnlyList<PaymentInfo> Payments() => Read<List<PaymentInfo>>(NativeMethods.shop_payments_json);
    public IReadOnlyList<LineInfo> Cart() => Read<List<LineInfo>>(NativeMethods.shop_cart_json);
    public IReadOnlyList<OrderInfo> History() => Read<List<OrderInfo>>(NativeMethods.shop_history_json);

    public void AddToCart(int productId, int quantity)
    {
        if (NativeMethods.shop_add_to_cart(Handle, productId, quantity) == 0)
            throw new ShopException(LastMessage());
    }

    public void ClearCart() => NativeMethods.shop_clear_cart(Handle);

    public double Total(int discountIndex)
    {
        if (NativeMethods.shop_total(Handle, discountIndex, out double total) == 0)
            throw new ShopException(LastMessage());
        return total;
    }

    public CheckoutResult Checkout(int discountIndex, int paymentIndex, string paymentInput)
    {
        bool success = NativeMethods.shop_checkout(Handle, discountIndex, paymentIndex, paymentInput) != 0;
        return new CheckoutResult(success, LastMessage());
    }

    public void Dispose()
    {
        if (_handle == IntPtr.Zero) return;
        NativeMethods.shop_close(_handle);
        _handle = IntPtr.Zero;
    }

    private IntPtr Handle =>
        _handle != IntPtr.Zero ? _handle : throw new ObjectDisposedException(nameof(ShopClient));

    private string LastMessage() => Text(NativeMethods.shop_last_message(Handle));

    private T Read<T>(Func<IntPtr, IntPtr> query)
    {
        IntPtr json = query(Handle);
        if (json == IntPtr.Zero) throw new ShopException(LastMessage());
        return JsonSerializer.Deserialize<T>(Text(json), JsonOptions)
               ?? throw new ShopException("Tušti duomenys iš C++ bibliotekos.");
    }

    private static string Text(IntPtr utf8) => Marshal.PtrToStringUTF8(utf8) ?? string.Empty;
}
