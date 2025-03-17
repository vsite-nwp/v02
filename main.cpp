#include "nwpwin.h"
#include "res.h"

// Klase za child prozore
class edit_box : public vsite::nwp::window {
protected:
    std::string class_name() override { return "EDIT"; }
};

class button : public vsite::nwp::window {
protected:
    std::string class_name() override { return "BUTTON"; }
};

class list_box : public vsite::nwp::window {
protected:
    std::string class_name() override { return "LISTBOX"; }
};

class main_window : public vsite::nwp::window
{
    edit_box edit;
    button add, remove;
    list_box list;

protected:
    int on_create(CREATESTRUCT* pcs) override;
    void on_command(int id) override;
    void on_destroy() override;
};

int main_window::on_create(CREATESTRUCT* pcs)
{
    edit.create(*this, WS_CHILD | WS_VISIBLE | WS_BORDER, "", IDC_EDIT, 10, 10, 200, 20);
    add.create(*this, WS_CHILD | WS_VISIBLE, "Add", IDC_ADD, 220, 10, 80, 20);
    remove.create(*this, WS_CHILD | WS_VISIBLE | WS_DISABLED, "Remove", IDC_REMOVE, 310, 10, 80, 20);
    list.create(*this, WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL, "", IDC_LB, 10, 40, 380, 150);
    return 0;
}

void main_window::on_command(int id) {
    switch (id) {
    case ID_FILE_EXIT:
        DestroyWindow(*this);
        break;
    case ID_HELP_ABOUT:
        MessageBox(*this, "NWP LAB 2", "About", MB_OK);
        break;
    case IDC_ADD: {
        char text[128];
        GetDlgItemText(*this, IDC_EDIT, text, sizeof(text));
        if (strlen(text) > 0) {
            SendDlgItemMessage(*this, IDC_LB, LB_ADDSTRING, 0, (LPARAM)text);
            EnableWindow(GetDlgItem(*this, IDC_REMOVE), TRUE);
        }
        break;
    }
    case IDC_REMOVE: {
        int sel = SendDlgItemMessage(*this, IDC_LB, LB_GETCURSEL, 0, 0);
        if (sel != LB_ERR) {
            SendDlgItemMessage(*this, IDC_LB, LB_DELETESTRING, sel, 0);
            if (SendDlgItemMessage(*this, IDC_LB, LB_GETCOUNT, 0, 0) == 0) {
                EnableWindow(GetDlgItem(*this, IDC_REMOVE), FALSE);
            }
        }
        break;
    }
    }
}

void main_window::on_destroy() {
    PostQuitMessage(0);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int)
{
    main_window w;
    w.create(0, WS_OVERLAPPEDWINDOW | WS_VISIBLE, "NWP 2", (int)LoadMenu(instance, MAKEINTRESOURCE(IDM_V2)));
    vsite::nwp::set_icons(instance, w, IDI_V2);
    vsite::nwp::application app;
    return app.run();
}
