namespace ShopGui;

internal static class Program
{
    [STAThread]
    private static void Main()
    {
        ApplicationConfiguration.Initialize();

        ShopClient shop;
        try
        {
            // Ta pati duomenų bazė kaip konsolės: shop.db aplanke, iš kurio paleista programa
            shop = new ShopClient("shop.db");
        }
        catch (Exception error) when (error is ShopException or DllNotFoundException or BadImageFormatException)
        {
            MessageBox.Show(error.Message, "Nepavyko paleisti", MessageBoxButtons.OK, MessageBoxIcon.Error);
            return;
        }

        using (shop)
            Application.Run(new MainForm(shop));
    }
}
