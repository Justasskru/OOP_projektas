#pragma once
// C++/CLI WinForms langas. Visa parduotuvės logika - native C++ (ShopFacade),
// čia tik valdikliai ir teksto konvertavimas tarp std::string (UTF-8) ir System::String.
#include <exception>
#include <string>
#include "Services/ShopFacade.h"

namespace ShopGui {

using namespace System;
using namespace System::Drawing;
using namespace System::Globalization;
using namespace System::Windows::Forms;

inline String^ toManaged(const std::string& text) {
    if (text.empty()) return String::Empty;
    return gcnew String(const_cast<signed char*>(reinterpret_cast<const signed char*>(text.data())),
                        0, static_cast<int>(text.size()), System::Text::Encoding::UTF8);
}

inline std::string toNative(String^ text) {
    if (String::IsNullOrEmpty(text)) return std::string();
    array<Byte>^ bytes = System::Text::Encoding::UTF8->GetBytes(text);
    pin_ptr<Byte> pinned = &bytes[0];
    return std::string(reinterpret_cast<const char*>(pinned), bytes->Length);
}

inline String^ money(double amount) {
    return amount.ToString(L"F2", CultureInfo::InvariantCulture) + L" EUR";
}

ref class MainForm : public Form {
    ShopFacade* shop_;   // native objektas; atlaisvinamas destruktoriuje / finalizatoriuje

    ListView^ productList_;
    NumericUpDown^ quantity_;
    ListView^ cartList_;
    ComboBox^ discountBox_;
    Label^ totalLabel_;
    ComboBox^ paymentBox_;
    Label^ paymentPrompt_;
    TextBox^ paymentInput_;
    TreeView^ historyTree_;

public:
    explicit MainForm(ShopFacade* shop) : shop_(shop) {
        buildLayout();
        loadChoices();
        refreshCart();
        refreshHistory();
    }

protected:
    ~MainForm() { this->!MainForm(); }
    !MainForm() {
        delete shop_;
        shop_ = nullptr;
    }

private:
    // ===== Valdiklių išdėstymas =====

    static ListView^ makeList(... array<String^>^ columns) {
        ListView^ list = gcnew ListView();
        list->View = View::Details;
        list->FullRowSelect = true;
        list->MultiSelect = false;
        list->HideSelection = false;
        list->Dock = DockStyle::Fill;
        for each (String^ column in columns) list->Columns->Add(column, -2);
        return list;
    }

    static FlowLayoutPanel^ makeBottomPanel() {
        FlowLayoutPanel^ panel = gcnew FlowLayoutPanel();
        panel->Dock = DockStyle::Bottom;
        panel->FlowDirection = FlowDirection::TopDown;
        panel->WrapContents = false;
        panel->AutoSize = true;
        panel->AutoSizeMode = Windows::Forms::AutoSizeMode::GrowAndShrink;
        panel->Padding = Windows::Forms::Padding(0, 6, 0, 0);
        return panel;
    }

    // Užpildantis valdiklis + apatinė juosta grupėje.
    static GroupBox^ makeGroup(String^ title, Control^ fill, Control^ bottom) {
        GroupBox^ group = gcnew GroupBox();
        group->Text = title;
        group->Dock = DockStyle::Fill;
        group->Padding = Windows::Forms::Padding(8);
        if (bottom != nullptr) group->Controls->Add(bottom);
        group->Controls->Add(fill);
        fill->BringToFront();   // Fill išdėstomas paskutinis ir užima likusią vietą
        return group;
    }

    static Button^ makeButton(String^ text, EventHandler^ onClick) {
        Button^ button = gcnew Button();
        button->Text = text;
        button->AutoSize = true;
        button->Padding = Windows::Forms::Padding(8, 2, 8, 2);
        button->Click += onClick;
        return button;
    }

    static Label^ makeLabel(String^ text) {
        Label^ label = gcnew Label();
        label->Text = text;
        label->AutoSize = true;
        label->Margin = Windows::Forms::Padding(3, 6, 3, 0);
        return label;
    }

    void buildLayout() {
        Text = L"Parduotuvė";
        Font = gcnew Drawing::Font(L"Segoe UI", 10.0f);
        ClientSize = Drawing::Size(1150, 620);
        MinimumSize = Drawing::Size(900, 500);
        StartPosition = FormStartPosition::CenterScreen;

        // --- Prekės ---
        productList_ = makeList(L"Nr.", L"Prekė", L"Kaina");
        productList_->DoubleClick += gcnew EventHandler(this, &MainForm::onAddClick);

        quantity_ = gcnew NumericUpDown();
        quantity_->Minimum = Decimal(1);
        quantity_->Maximum = Decimal(100);
        quantity_->Value = Decimal(1);
        quantity_->Width = 80;

        FlowLayoutPanel^ productBottom = makeBottomPanel();
        productBottom->Controls->Add(makeLabel(L"Kiekis:"));
        productBottom->Controls->Add(quantity_);
        productBottom->Controls->Add(
            makeButton(L"Įdėti į krepšelį", gcnew EventHandler(this, &MainForm::onAddClick)));

        // --- Krepšelis ir apmokėjimas ---
        cartList_ = makeList(L"Prekė", L"Kiekis", L"Suma", L"Pristatymas");

        discountBox_ = gcnew ComboBox();
        discountBox_->DropDownStyle = ComboBoxStyle::DropDownList;
        discountBox_->Width = 260;
        discountBox_->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::onDiscountChanged);

        totalLabel_ = makeLabel(String::Empty);
        totalLabel_->Font = gcnew Drawing::Font(Font, FontStyle::Bold);

        paymentBox_ = gcnew ComboBox();
        paymentBox_->DropDownStyle = ComboBoxStyle::DropDownList;
        paymentBox_->Width = 260;
        paymentBox_->SelectedIndexChanged += gcnew EventHandler(this, &MainForm::onPaymentChanged);

        paymentPrompt_ = makeLabel(String::Empty);
        paymentInput_ = gcnew TextBox();
        paymentInput_->Width = 260;

        FlowLayoutPanel^ buttons = gcnew FlowLayoutPanel();
        buttons->AutoSize = true;
        buttons->WrapContents = false;
        buttons->Controls->Add(makeButton(L"Apmokėti", gcnew EventHandler(this, &MainForm::onPayClick)));
        buttons->Controls->Add(
            makeButton(L"Išvalyti krepšelį", gcnew EventHandler(this, &MainForm::onClearClick)));

        FlowLayoutPanel^ cartBottom = makeBottomPanel();
        cartBottom->Controls->Add(makeLabel(L"Nuolaida:"));
        cartBottom->Controls->Add(discountBox_);
        cartBottom->Controls->Add(totalLabel_);
        cartBottom->Controls->Add(makeLabel(L"Mokėjimo būdas:"));
        cartBottom->Controls->Add(paymentBox_);
        cartBottom->Controls->Add(paymentPrompt_);
        cartBottom->Controls->Add(paymentInput_);
        cartBottom->Controls->Add(buttons);

        // --- Užsakymų istorija ---
        historyTree_ = gcnew TreeView();
        historyTree_->Dock = DockStyle::Fill;

        // --- Trys stulpeliai ---
        TableLayoutPanel^ table = gcnew TableLayoutPanel();
        table->Dock = DockStyle::Fill;
        table->Padding = Windows::Forms::Padding(6);
        table->ColumnCount = 3;
        table->RowCount = 1;
        table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 36));
        table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 36));
        table->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 28));
        table->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100));
        table->Controls->Add(makeGroup(L"Prekės", productList_, productBottom), 0, 0);
        table->Controls->Add(makeGroup(L"Krepšelis", cartList_, cartBottom), 1, 0);
        table->Controls->Add(makeGroup(L"Užsakymų istorija", historyTree_, nullptr), 2, 0);
        Controls->Add(table);
    }

    // ===== Duomenys į valdiklius =====

    void loadChoices() {
        productList_->BeginUpdate();
        for (const auto& p : shop_->products()) {
            ListViewItem^ row = gcnew ListViewItem(p.id.ToString());
            row->Tag = p.id;
            row->SubItems->Add(toManaged(p.description));
            row->SubItems->Add(money(p.price));
            productList_->Items->Add(row);
        }
        productList_->AutoResizeColumns(ColumnHeaderAutoResizeStyle::ColumnContent);
        productList_->EndUpdate();

        for (const auto& name : shop_->discounts()) discountBox_->Items->Add(toManaged(name));
        for (const auto& payment : shop_->payments()) paymentBox_->Items->Add(toManaged(payment.name));
        discountBox_->SelectedIndex = 0;
        paymentBox_->SelectedIndex = 0;
    }

    static void fillLines(ListView^ list, const std::vector<LineInfo>& lines) {
        list->BeginUpdate();
        list->Items->Clear();
        for (const auto& line : lines) {
            ListViewItem^ row = gcnew ListViewItem(toManaged(line.name));
            row->SubItems->Add(line.quantity.ToString());
            row->SubItems->Add(money(line.lineTotal));
            row->SubItems->Add(line.shipping > 0 ? money(line.shipping) : gcnew String(L"-"));
            list->Items->Add(row);
        }
        list->AutoResizeColumns(ColumnHeaderAutoResizeStyle::HeaderSize);
        list->EndUpdate();
    }

    void refreshCart() {
        fillLines(cartList_, shop_->cart());
        refreshTotal();
    }

    void refreshTotal() {
        if (discountBox_->SelectedIndex < 0) return;
        totalLabel_->Text = L"Mokėti (su pristatymu): " + money(shop_->total(discountBox_->SelectedIndex));
    }

    void refreshHistory() {
        historyTree_->BeginUpdate();
        historyTree_->Nodes->Clear();
        try {
            for (const auto& order : shop_->history()) {
                TreeNode^ node = historyTree_->Nodes->Add(L"Užsakymas #" + order.id.ToString());
                for (const auto& line : order.lines)
                    node->Nodes->Add(toManaged(line.name) + L" x " + line.quantity.ToString());
            }
        } catch (const std::exception& error) {
            showError(toManaged(error.what()));
        }
        if (historyTree_->Nodes->Count == 0) historyTree_->Nodes->Add(L"Užsakymų dar nėra.");
        historyTree_->EndUpdate();
    }

    void showError(String^ message) {
        MessageBox::Show(this, message, L"Klaida", MessageBoxButtons::OK, MessageBoxIcon::Warning);
    }

    // ===== Įvykiai =====

    void onAddClick(Object^, EventArgs^) {
        if (productList_->SelectedItems->Count == 0) {
            showError(L"Pasirinkite prekę sąraše.");
            return;
        }
        const int id = safe_cast<int>(productList_->SelectedItems[0]->Tag);
        if (!shop_->addToCart(id, Decimal::ToInt32(quantity_->Value))) {
            showError(L"Nepavyko įdėti prekės.");
            return;
        }
        refreshCart();
    }

    void onClearClick(Object^, EventArgs^) {
        shop_->clearCart();
        refreshCart();
    }

    void onDiscountChanged(Object^, EventArgs^) { refreshTotal(); }

    void onPaymentChanged(Object^, EventArgs^) {
        const int index = paymentBox_->SelectedIndex;
        if (index < 0) return;
        paymentPrompt_->Text = toManaged(shop_->payments()[static_cast<std::size_t>(index)].inputPrompt) + L":";
        paymentInput_->Clear();
    }

    void onPayClick(Object^, EventArgs^) {
        const CheckoutResult result = shop_->checkout(
            discountBox_->SelectedIndex, paymentBox_->SelectedIndex, toNative(paymentInput_->Text));
        if (!result.success) {
            showError(toManaged(result.message));
            return;
        }
        MessageBox::Show(this, toManaged(result.message)->Trim(), L"Čekis",
                         MessageBoxButtons::OK, MessageBoxIcon::Information);
        paymentInput_->Clear();
        refreshCart();
        refreshHistory();
    }
};

}  // namespace ShopGui
