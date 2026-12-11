#pragma once
#include <Windows.h>
#include <CommCtrl.h>
#include <string>
#include <vector>


class MyToolWinClass {
public:
	MyToolWinClass();
	virtual ~MyToolWinClass();

	void SetButtonsBitmap(UINT id) { bitmapID = id; }
	void SetTooltips(const wchar_t* const* tips, int count);
	void SetCheckableButtons(const bool* check, int count);
	void SetActiveButton(int index);

	bool Create(HWND parent, HINSTANCE inst, int cols, int rows, int buttonsize = 32);
	void Destroy();

protected:
	virtual void OnButtonClick(int index) {}

private:
	static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

	void CreateButtons();
	void DrawButton(DRAWITEMSTRUCT* dis);
	void HandleButtonCommand(int index);
	void OnNotify(LPARAM lParam);

	HWND hWnd = nullptr;
	HWND hTooltip = nullptr;
	HINSTANCE hInst = nullptr;
	int nx = 0, ny = 0, btnSize = 32;

	UINT bitmapID = 0;
	HBITMAP hBitmap = nullptr;

	std::vector<HWND> buttons;
	std::vector<std::wstring> tooltips;
	std::vector<bool> checkable;
	std::vector<bool> checked;
};