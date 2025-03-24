#include "nwpwin.h"
#include "res.h"

class button : public vsite::nwp::window
{
	std::string class_name() override { return "button"; }
};

class edit : public vsite::nwp::window
{
	std::string class_name() override { return "edit"; }
};

class list_box : public vsite::nwp::window
{
	std::string class_name() override { return "listBox"; }
};

class main_window : public vsite::nwp::window
{
	button b1, b2;
	edit e;
	list_box lb;
protected:
	int on_create(CREATESTRUCT* pcs) override;
	void on_command(int id) override;
	void on_destroy() override;
};

int main_window::on_create(CREATESTRUCT* pcs)
{
	b1.create(*this, WS_CHILD | WS_VISIBLE, "Add", IDC_ADD, 200, 100, 100, 30);
	b2.create(*this, WS_CHILD | WS_VISIBLE, "Remove", IDC_REMOVE, 200, 140, 100, 30);
	EnableWindow(b2, FALSE);
	e.create(*this, WS_CHILD | WS_VISIBLE | WS_BORDER, 0, IDC_EDIT, 200, 60, 100, 30);
	lb.create(*this, WS_CHILD | WS_VISIBLE | WS_BORDER, "Test", IDC_LB, 50, 60, 100, 150);
	return 0;
}

void main_window::on_command(int id){
	switch(id){
		case ID_FILE_EXIT:
			on_destroy();
			break;
		case ID_HELP_ABOUT:
			MessageBox(*this, "Press 'Add' to add string to list box and 'Remove' to remove it", "Help", MB_ICONINFORMATION | MB_OK);
			break;
		case IDC_ADD:
			char txt[10];
			GetDlgItemText(*this, IDC_EDIT, txt, sizeof(txt));
			SendDlgItemMessage(*this, IDC_LB, LB_ADDSTRING, 0, (LPARAM)txt);
			EnableWindow(b2, TRUE);
			break;
		case IDC_REMOVE:
			int s = SendMessage(lb, LB_GETCURSEL, 0, 0);
			SendMessage(lb, LB_DELETESTRING, s, 0);
			int n = SendMessage(lb, LB_GETCOUNT, 0, 0);
			if (n == 0)
				EnableWindow(b2, FALSE);
			break;
	}
}

void main_window::on_destroy(){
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
