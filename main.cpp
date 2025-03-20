#include "nwpwin.h"
#include "res.h"

class edit : public vsite::nwp::window
{
public:
	std::string class_name() override { return "EDIT"; }
};

class button : public vsite::nwp::window
{
public:
	std::string class_name() override { return "BUTTON"; }
};

class list_box : public vsite::nwp::window
{
public:
	std::string class_name() override { return "LISTBOX"; }
};

class main_window : public vsite::nwp::window
{
	edit txt_edit;
	button add_btn;
	button remove_btn;
	list_box lst_box; // Ispravno dodan listbox kao član klase

protected:
	int on_create(CREATESTRUCT* pcs) override;
	void on_command(int id) override;
	void on_destroy() override;
};

int main_window::on_create(CREATESTRUCT* pcs)
{
	// Ispravno koristimo članove klase umjesto lokalnih varijabli
	txt_edit.create(*this, WS_CHILD | WS_VISIBLE | WS_BORDER | ES_AUTOHSCROLL, "", IDC_EDIT, 10, 10, 200, 25);
	add_btn.create(*this, WS_CHILD | WS_VISIBLE, "Add", IDC_ADD, 220, 10, 75, 25);
	remove_btn.create(*this, WS_CHILD | WS_VISIBLE | WS_DISABLED, "Remove", IDC_REMOVE, 220, 45, 75, 25);
	lst_box.create(*this, WS_CHILD | WS_VISIBLE | WS_BORDER | LBS_NOTIFY, "", IDC_LB, 10, 45, 200, 150);

	// Onemogućavamo dugme "Remove" na početku
	EnableWindow(remove_btn, FALSE);
	return 0;
}

void main_window::on_command(int id)
{
	switch (id)
	{
	case ID_FILE_EXIT:
		PostMessage(*this, WM_CLOSE, 0, 0);
		break;
	case ID_HELP_ABOUT:
		MessageBox(*this, "Simple ListBox Example", "About", MB_ICONINFORMATION | MB_OK);
		break;
	case IDC_ADD:
	{
		char buffer[128];
		GetDlgItemText(*this, IDC_EDIT, buffer, sizeof(buffer));

		// Dodajemo samo ako string NIJE prazan
		if (strlen(buffer) > 0) {
			SendDlgItemMessage(*this, IDC_LB, LB_ADDSTRING, 0, (LPARAM)buffer);
			EnableWindow(remove_btn, TRUE); // Omogućujemo dugme "Remove"
		}
	}
	break;
	case IDC_REMOVE:
	{
		int index = SendDlgItemMessage(*this, IDC_LB, LB_GETCURSEL, 0, 0);
		if (index != LB_ERR) {
			SendDlgItemMessage(*this, IDC_LB, LB_DELETESTRING, index, 0);
		}

		// Provjera koliko elemenata ostaje u listi
		int count = SendDlgItemMessage(*this, IDC_LB, LB_GETCOUNT, 0, 0);
		EnableWindow(remove_btn, count > 0);
	}
	break;
	}
}

void main_window::on_destroy()
{
	::PostQuitMessage(0);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int)
{
	main_window w;
	w.create(0, WS_OVERLAPPEDWINDOW | WS_VISIBLE, "NWP 2", (int)::LoadMenu(instance, MAKEINTRESOURCE(IDM_V2)));
	vsite::nwp::set_icons(instance, w, IDI_V2);
	vsite::nwp::application app;
	return app.run();
}
