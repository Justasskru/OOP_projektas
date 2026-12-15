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
            // Duomenų bazė laikoma šalia .exe failo
            shop = new ShopClient(Path.Combine(AppContext.BaseDirectory, "shop.db"));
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
