// WinForms programos įėjimo taškas (C++/CLI, kompiliuojama su /clr).
#include <exception>
#include "MainForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThread]
int main(array<String^>^) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    ShopFacade* shop = nullptr;
    try {
        shop = new ShopFacade("shop.db");   // ta pati duomenų bazė kaip konsolinės programos
    } catch (const std::exception& error) {
        MessageBox::Show(ShopGui::toManaged(error.what()), L"Nepavyko paleisti",
                         MessageBoxButtons::OK, MessageBoxIcon::Error);
        return 1;
    }

    Application::Run(gcnew ShopGui::MainForm(shop));   // langas pats atlaisvina `shop`
    return 0;
}
