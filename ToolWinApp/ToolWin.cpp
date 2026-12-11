#include "ToolWin.h"
#pragma comment(lib, "Comctl32.lib")
#pragma comment(lib, "Msimg32.lib")

MyToolWinClass::MyToolWinClass() = default;
MyToolWinClass::~MyToolWinClass() { Destroy(); }

void MyToolWinClass::SetTooltips(const wchar_t* const* tips, int count) {
	tooltips.clear();
	for (int i = 0; i < count; i++) {
		tooltips.emplace_back(tips[i] ? tips[i] : L"");
	}
}

void MyToolWinClass::SetCheckableButtons(const bool* check, int count) {
	checkable.assign(check, check + count);
	checked.assign(count, false);
}

void MyToolWinClass::SetActiveButton(int index) {
	for (size_t i = 0; i < checked.size(); ++i) {
		if (i < checkable.size() && checkable[i]) {
			checked[i] = (static_cast<int>(i) == index);
		}
	}
	for (HWND hBtn : buttons) {
		if (hBtn) InvalidateRect(hBtn, nullptr, FALSE);
	}
}

bool MyToolWinClass::Create(HWND parent, HINSTANCE inst, int cols, int rows, int buttonsize) {
	Destroy();
	hInst = inst;
	nx = cols;
	ny = rows;
	btnSize = buttonsize;

	INITCOMMONCONTROLSEX icex = { sizeof(icex), ICC_BAR_CLASSES };
	InitCommonControlsEx(&icex);

	WNDCLASSEXW wc = {};
	wc.cbSize = sizeof(WNDCLASSEXW);
	if (!GetClassInfoExW(hInst, L"MyToolWinClass_Window", &wc)) {
		wc.lpfnWndProc = WndProc;
		wc.hInstance = hInst;
		wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
		wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
		wc.lpszClassName = L"MyToolWinClass_Window";
		if (!RegisterClassExW(&wc)) return false;
	}

	DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
	DWORD exStyle = WS_EX_TOOLWINDOW;
	RECT rc = { 0, 0, nx * btnSize, ny * btnSize };
	AdjustWindowRectEx(&rc, style, FALSE, exStyle);

	int posX = 60, posY = 100;
	if (parent) {
		RECT parentRc = {};
		GetWindowRect(parent, &parentRc);
		posX = parentRc.left + 20;
		posY = parentRc.top + 60;
	}

	hWnd = CreateWindowExW(exStyle, L"MyToolWinClass_Window", L"Tools", style,
		posX, posY, rc.right - rc.left, rc.bottom - rc.top, parent, nullptr, hInst, this);

	if (!hWnd) return false;

	if (bitmapID != 0) {
		hBitmap = LoadBitmapW(hInst, MAKEINTRESOURCEW(bitmapID));
	}

	CreateButtons();
	ShowWindow(hWnd, SW_SHOW);
	return true;
}

void MyToolWinClass::Destroy() {
	buttons.clear();
	if (hTooltip) {
		DestroyWindow(hTooltip);
		hTooltip = nullptr;
	}
	if (hWnd) {
		HWND tmp = hWnd;
		hWnd = nullptr;
		DestroyWindow(tmp);
	}
	if (hBitmap) {
		DeleteObject(hBitmap);
		hBitmap = nullptr;
	}
}

void MyToolWinClass::CreateButtons() {
	int total = nx * ny;
	buttons.assign(total, nullptr);
	checkable.resize(total, false);
	checked.resize(total, false);

	hTooltip = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr,
		WS_POPUP | TTS_ALWAYSTIP,
		CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
		hWnd, nullptr, hInst, nullptr);

	if (hTooltip) {
		SetWindowPos(hTooltip, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
	}

	for (int r = 0; r < ny; ++r) {
		for (int c = 0; c < nx; ++c) {
			int idx = r * nx + c;
			HWND hBtn = CreateWindowExW(0, L"BUTTON", L"", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
				c * btnSize, r * btnSize, btnSize, btnSize,
				hWnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(2000 + idx)), hInst, nullptr);

			buttons[idx] = hBtn;

			if (hBtn && hTooltip) {
				TTTOOLINFOW ti = { sizeof(TTTOOLINFOW) };
				ti.cbSize = TTTOOLINFOW_V2_SIZE;
				ti.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
				ti.hwnd = hWnd;
				ti.uId = reinterpret_cast<UINT_PTR>(hBtn);
				ti.lpszText = LPSTR_TEXTCALLBACKW;
				SendMessageW(hTooltip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
			}
		}
	}
}

void MyToolWinClass::DrawButton(DRAWITEMSTRUCT* dis) {
	int idx = static_cast<int>(dis->CtlID) - 2000;
	bool active = (idx >= 0 && idx < static_cast<int>(checked.size()) && checked[idx]);
	bool pressed = (dis->itemState & ODS_SELECTED) || active;

	HBRUSH hBrush = active ? CreateSolidBrush(RGB(235, 240, 248)) : GetSysColorBrush(COLOR_BTNFACE);
	FillRect(dis->hDC, &dis->rcItem, hBrush);
	if (active) DeleteObject(hBrush);

	DrawEdge(dis->hDC, &dis->rcItem, pressed ? EDGE_SUNKEN : EDGE_RAISED, BF_RECT);

	if (hBitmap) {
		HDC hMemDC = CreateCompatibleDC(dis->hDC);
		HGDIOBJ hOld = SelectObject(hMemDC, hBitmap);
		int pad = 4, dst = btnSize - 8, off = pressed ? 1 : 0;
		COLORREF transColor = GetPixel(hMemDC, idx * 24, 0);

		TransparentBlt(dis->hDC, pad + off, pad + off, dst, dst,
			hMemDC, idx * 24, 0, 24, 24, transColor);

		SelectObject(hMemDC, hOld);
		DeleteDC(hMemDC);
	}
}

void MyToolWinClass::OnNotify(LPARAM lParam) {
	auto* pnmh = reinterpret_cast<LPNMHDR>(lParam);
	if (pnmh->code == TTN_NEEDTEXTW) {
		auto* lpttt = reinterpret_cast<LPNMTTDISPINFOW>(lParam);
		int idx = GetDlgCtrlID(reinterpret_cast<HWND>(lpttt->hdr.idFrom)) - 2000;
		if (idx >= 0 && idx < static_cast<int>(tooltips.size())) {
			lpttt->lpszText = const_cast<wchar_t*>(tooltips[idx].c_str());
		}
	}
}

void MyToolWinClass::HandleButtonCommand(int index) {
	if (index >= 0 && index < static_cast<int>(checkable.size()) && checkable[index])
		SetActiveButton(index);
	OnButtonClick(index);
}

LRESULT CALLBACK MyToolWinClass::WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	MyToolWinClass* pThis = (msg == WM_NCCREATE)
		? static_cast<MyToolWinClass*>(reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams)
		: reinterpret_cast<MyToolWinClass*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));

	if (msg == WM_NCCREATE)
		SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));

	if (pThis) {
		if (msg == WM_DRAWITEM) { pThis->DrawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lParam)); return TRUE; }
		if (msg == WM_COMMAND && HIWORD(wParam) == BN_CLICKED) { pThis->HandleButtonCommand(LOWORD(wParam) - 2000); return 0; }
		if (msg == WM_NOTIFY) { pThis->OnNotify(lParam); return 0; }
		if (msg == WM_CLOSE) { ShowWindow(hWnd, SW_HIDE); return 0; }
	}
	return DefWindowProcW(hWnd, msg, wParam, lParam);
}