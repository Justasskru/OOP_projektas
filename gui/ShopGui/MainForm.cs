using System.Globalization;

namespace ShopGui;

// WinForms langas. Visa parduotuvės logika - C++ (per ShopClient), čia tik valdikliai.
public class MainForm : Form
{
    private readonly ShopClient _shop;
    private readonly IReadOnlyList<PaymentInfo> _payments;

    private readonly ListView _productList = MakeList("Nr.", "Prekė", "Kaina");
    private readonly NumericUpDown _quantity = new() { Minimum = 1, Maximum = 100, Value = 1, Width = 80 };
    private readonly ListView _cartList = MakeList("Prekė", "Kiekis", "Suma", "Pristatymas");
    private readonly ComboBox _discountBox = new() { DropDownStyle = ComboBoxStyle.DropDownList, Width = 260 };
    private readonly Label _totalLabel = MakeLabel("");
    private readonly ComboBox _paymentBox = new() { DropDownStyle = ComboBoxStyle.DropDownList, Width = 260 };
    private readonly Label _paymentPrompt = MakeLabel("");
    private readonly TextBox _paymentInput = new() { Width = 260 };
    private readonly TreeView _historyTree = new() { Dock = DockStyle.Fill };

    public MainForm(ShopClient shop)
    {
        _shop = shop;
        _payments = shop.Payments();
        BuildLayout();
        LoadChoices();
        RefreshCart();
        RefreshHistory();
    }

    // ===== Išdėstymas =====

    private void BuildLayout()
    {
        Text = "Parduotuvė";
        Font = new Font("Segoe UI", 10f);
        ClientSize = new Size(1150, 620);
        MinimumSize = new Size(900, 500);
        StartPosition = FormStartPosition.CenterScreen;

        // Prekės
        _productList.DoubleClick += (_, _) => AddSelectedProduct();
        var productBottom = MakeBottomPanel();
        productBottom.Controls.Add(MakeLabel("Kiekis:"));
        productBottom.Controls.Add(_quantity);
        productBottom.Controls.Add(MakeButton("Įdėti į krepšelį", AddSelectedProduct));

        // Krepšelis ir apmokėjimas
        _totalLabel.Font = new Font(Font, FontStyle.Bold);
        _discountBox.SelectedIndexChanged += (_, _) => RefreshTotal();
        _paymentBox.SelectedIndexChanged += (_, _) => OnPaymentChanged();

        var buttons = new FlowLayoutPanel { AutoSize = true, WrapContents = false };
        buttons.Controls.Add(MakeButton("Apmokėti", Pay));
        buttons.Controls.Add(MakeButton("Išvalyti krepšelį", ClearCart));

        var cartBottom = MakeBottomPanel();
        cartBottom.Controls.AddRange(new Control[]
        {
            MakeLabel("Nuolaida:"), _discountBox, _totalLabel,
            MakeLabel("Mokėjimo būdas:"), _paymentBox, _paymentPrompt, _paymentInput, buttons,
        });

        // Trys stulpeliai
        var table = new TableLayoutPanel
        {
            Dock = DockStyle.Fill, Padding = new Padding(6), ColumnCount = 3, RowCount = 1,
        };
        table.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 36));
        table.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 36));
        table.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 28));
        table.RowStyles.Add(new RowStyle(SizeType.Percent, 100));
        table.Controls.Add(MakeGroup("Prekės", _productList, productBottom), 0, 0);
        table.Controls.Add(MakeGroup("Krepšelis", _cartList, cartBottom), 1, 0);
        table.Controls.Add(MakeGroup("Užsakymų istorija", _historyTree, null), 2, 0);
        Controls.Add(table);
    }

    private static ListView MakeList(params string[] columns)
    {
        var list = new ListView
        {
            View = View.Details, FullRowSelect = true, MultiSelect = false,
            HideSelection = false, Dock = DockStyle.Fill,
        };
        foreach (var column in columns) list.Columns.Add(column, -2);
        return list;
    }

    private static FlowLayoutPanel MakeBottomPanel() => new()
    {
        Dock = DockStyle.Bottom, FlowDirection = FlowDirection.TopDown, WrapContents = false,
        AutoSize = true, AutoSizeMode = AutoSizeMode.GrowAndShrink, Padding = new Padding(0, 6, 0, 0),
    };

    // Užpildantis valdiklis + apatinė juosta grupėje.
    private static GroupBox MakeGroup(string title, Control fill, Control? bottom)
    {
        var group = new GroupBox { Text = title, Dock = DockStyle.Fill, Padding = new Padding(8) };
        if (bottom != null) group.Controls.Add(bottom);
        group.Controls.Add(fill);
        fill.BringToFront();   // Fill išdėstomas paskutinis ir užima likusią vietą
        return group;
    }

    private static Button MakeButton(string text, Action onClick)
    {
        var button = new Button { Text = text, AutoSize = true, Padding = new Padding(8, 2, 8, 2) };
        button.Click += (_, _) => onClick();
        return button;
    }

    private static Label MakeLabel(string text) =>
        new() { Text = text, AutoSize = true, Margin = new Padding(3, 6, 3, 0) };

    private static string Money(double amount) =>
        amount.ToString("F2", CultureInfo.InvariantCulture) + " EUR";

    // ===== Duomenys =====

    private void LoadChoices()
    {
        _productList.BeginUpdate();
        foreach (var product in _shop.Products())
        {
            var row = new ListViewItem(product.Id.ToString()) { Tag = product.Id };
            row.SubItems.Add(product.Description);
            row.SubItems.Add(Money(product.Price));
            _productList.Items.Add(row);
        }
        _productList.AutoResizeColumns(ColumnHeaderAutoResizeStyle.ColumnContent);
        _productList.EndUpdate();

        foreach (var name in _shop.Discounts()) _discountBox.Items.Add(name);
        foreach (var payment in _payments) _paymentBox.Items.Add(payment.Name);
        _discountBox.SelectedIndex = 0;
        _paymentBox.SelectedIndex = 0;
    }

    private void RefreshCart()
    {
        _cartList.BeginUpdate();
        _cartList.Items.Clear();
        foreach (var line in _shop.Cart())
        {
            var row = new ListViewItem(line.Name);
            row.SubItems.Add(line.Quantity.ToString());
            row.SubItems.Add(Money(line.LineTotal));
            row.SubItems.Add(line.Shipping > 0 ? Money(line.Shipping) : "-");
            _cartList.Items.Add(row);
        }
        _cartList.AutoResizeColumns(ColumnHeaderAutoResizeStyle.HeaderSize);
        _cartList.EndUpdate();
        RefreshTotal();
    }

    private void RefreshTotal()
    {
        if (_discountBox.SelectedIndex < 0) return;
        _totalLabel.Text = "Mokėti (su pristatymu): " + Money(_shop.Total(_discountBox.SelectedIndex));
    }

    private void RefreshHistory()
    {
        _historyTree.BeginUpdate();
        _historyTree.Nodes.Clear();
        try
        {
            foreach (var order in _shop.History())
            {
                var node = _historyTree.Nodes.Add($"Užsakymas #{order.Id}");
                foreach (var line in order.Lines)
                    node.Nodes.Add($"{line.Name} x {line.Quantity}");
            }
        }
        catch (ShopException error)
        {
            ShowError(error.Message);
        }
        if (_historyTree.Nodes.Count == 0) _historyTree.Nodes.Add("Užsakymų dar nėra.");
        _historyTree.EndUpdate();
    }

    private void ShowError(string message) =>
        MessageBox.Show(this, message, "Klaida", MessageBoxButtons.OK, MessageBoxIcon.Warning);

    // ===== Veiksmai =====

    private void AddSelectedProduct()
    {
        if (_productList.SelectedItems.Count == 0)
        {
            ShowError("Pasirinkite prekę sąraše.");
            return;
        }
        try
        {
            _shop.AddToCart((int)_productList.SelectedItems[0].Tag!, (int)_quantity.Value);
            RefreshCart();
        }
        catch (ShopException error)
        {
            ShowError(error.Message);
        }
    }

    private void ClearCart()
    {
        _shop.ClearCart();
        RefreshCart();
    }

    private void OnPaymentChanged()
    {
        if (_paymentBox.SelectedIndex < 0) return;
        _paymentPrompt.Text = _payments[_paymentBox.SelectedIndex].InputPrompt + ":";
        _paymentInput.Clear();
    }

    private void Pay()
    {
        var result = _shop.Checkout(_discountBox.SelectedIndex, _paymentBox.SelectedIndex, _paymentInput.Text);
        if (!result.Success)
        {
            ShowError(result.Message);
            return;
        }
        MessageBox.Show(this, result.Message.Trim(), "Čekis", MessageBoxButtons.OK, MessageBoxIcon.Information);
        _paymentInput.Clear();
        RefreshCart();
        RefreshHistory();
    }
}
