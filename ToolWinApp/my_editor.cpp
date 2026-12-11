#include "my_editor.h"

MyEditor::MyEditor(void) : pshape(nullptr), count(0), capacity(0),pCurShape(nullptr), 
xstart(0), ystart(0), xend(0), yend(0), isDrawing(false), scale(1.0), panX(0), panY(0), isPanMode(false), isPanning(false), lastPanPt{ 0, 0 } {}

MyEditor::~MyEditor() {
	if (pshape) {
		for (int i = 0; i < count; i++) {
			delete pshape[i];
		}
		delete[] pshape;
		pshape = nullptr;
	}
	if (pCurShape) {
		delete pCurShape;
		pCurShape = nullptr;
	}
}


void MyEditor::Start(Shape *pShape) {
	if (pCurShape) {
		delete pCurShape;
	}
	pCurShape = pShape;
	isDrawing = false;
	isPanMode = false;
	isPanning = false;
}

void MyEditor::SetupViewport(HDC hdc) const {
	SetMapMode(hdc, MM_ANISOTROPIC);
	SetWindowExtEx(hdc, 1000, 1000, nullptr);
	SetViewportExtEx(hdc, static_cast<int>(1000.0 * scale), static_cast<int>(1000.0 * scale), nullptr);
	SetViewportOrgEx(hdc, panX, panY, nullptr);
}

POINT MyEditor::ScreenToWorld(POINT pt) const {
	POINT worldPt;
	worldPt.x = static_cast<long>((pt.x - panX) / scale);
	worldPt.y = static_cast<long>((pt.y - panY) / scale);
	return worldPt;
}

void MyEditor::EnablePanMode() {
	if (pCurShape) {
		delete pCurShape;
		pCurShape = nullptr;
	}
	isDrawing = false;
	isPanMode = true;
	isPanning = false;
}

void MyEditor::ZoomIn(HWND hWnd) {
	if (scale < 8.0) {
		scale *= 1.25;
		InvalidateRect(hWnd, nullptr, TRUE);
	}
}

void MyEditor::ZoomOut(HWND hWnd) {
	if (scale > 0.2) {
		scale /= 1.25;
		InvalidateRect(hWnd, nullptr, TRUE);
	}
}

void MyEditor::AddShape(Shape* pShape) {
	if (count >= capacity) {
		int newCapacity = count + 10;
		Shape** newArray = new Shape * [newCapacity];
		for (int i = 0; i < count && i < newCapacity; ++i) {
				newArray[i] = pshape[i];
		}
		delete[] pshape;
		pshape = newArray;
		capacity = newCapacity;
	}
	pshape[count++] = pShape;
}

void MyEditor::DrawRubberTrace(HWND hWnd) {
	HDC hdc = GetDC(hWnd);
	SetupViewport(hdc);
	SetROP2(hdc, R2_NOTXORPEN);

	HPEN hPen = CreatePen(PS_DASH, 1, RGB(0, 0, 255));
	HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
	HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

	pCurShape->Set(xstart, ystart, xend, yend);
	pCurShape->Show(hdc);

	SelectObject(hdc, hOldBrush);
	SelectObject(hdc, hOldPen);
	DeleteObject(hPen);
	ReleaseDC(hWnd, hdc);
}

void MyEditor::OnLBdown(HWND hWnd) {
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);
	if (isPanMode) {
		isPanning = true;
		lastPanPt = pt;
		SetCapture(hWnd);
		return;
	}
	if (!pCurShape) return;
	POINT wpt = ScreenToWorld(pt);
	xstart = xend = wpt.x;
	ystart = yend = wpt.y;
	isDrawing = true;
	SetCapture(hWnd);
	DrawRubberTrace(hWnd);
}

void MyEditor::OnMouseMove(HWND hWnd) {
	POINT pt;
	GetCursorPos(&pt);
	ScreenToClient(hWnd, &pt);
	if (isPanMode && isPanning) {
		panX += pt.x - lastPanPt.x;
		panY += pt.y - lastPanPt.y;
		lastPanPt = pt;
		InvalidateRect(hWnd, nullptr, TRUE);
		return;
	}
	if (!pCurShape || !isDrawing) return;
	DrawRubberTrace(hWnd);
	POINT wpt = ScreenToWorld(pt);
	xend = wpt.x;
	yend = wpt.y;
	DrawRubberTrace(hWnd);
}

void MyEditor::OnLBup(HWND hWnd) {
	if (isPanMode && isPanning) {
		isPanning = false;
		ReleaseCapture();
		return;
	}
	if (!pCurShape) return;
	if (!isDrawing) return;
	DrawRubberTrace(hWnd);
	isDrawing = false;
	ReleaseCapture();

	pCurShape->Set(xstart, ystart, xend, yend);
	AddShape(pCurShape);
	pCurShape = pCurShape->Clone();

	InvalidateRect(hWnd, NULL, TRUE);
}

void MyEditor::OnPaint(HWND hWnd) {
	PAINTSTRUCT ps;
	HDC hdc = BeginPaint(hWnd, &ps);
	SetupViewport(hdc);

	for (int i = 0; i < count; i++) {
		if (pshape[i]) {
			pshape[i]->Show(hdc);
		}
	}
	EndPaint(hWnd, &ps);
}


void MyEditor::Clear(HWND hWnd) {
	for (int i = 0; i < count; ++i) {
		delete pshape[i];
		pshape[i] = nullptr;
	}
	count = 0;
	scale = 1.0;
	panX = 0;
	panY = 0;
	InvalidateRect(hWnd, nullptr, TRUE);
}

Shape* MyEditor::CreateShapeByName(const wchar_t* name) {
	if (wcscmp(name, L"Point") == 0)             return new PointShape();
	if (wcscmp(name, L"Line") == 0)              return new LineShape();
	if (wcscmp(name, L"Rectangle") == 0)        return new RectShape();
	if (wcscmp(name, L"Ellipse") == 0)              return new EllipseShape();
	return nullptr;
}

void MyEditor::Save(HWND hWnd) {
	wchar_t fileName[MAX_PATH] = L"";
	OPENFILENAME ofn = { 0 };
	ofn.lStructSize = sizeof(ofn);
	ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
	ofn.lpstrFile = fileName;
	ofn.lpstrDefExt = L"txt";
	ofn.nMaxFile = MAX_PATH;

	if (!GetSaveFileNameW(&ofn)) return;

	FILE* f = nullptr;
	if (_wfopen_s(&f, fileName, L"wt, ccs=UTF-8") == 0 && f != nullptr) {
		fwprintf(f, L"Name\tx1\ty1\tx2\ty2\n");
		for (int i = 0; i < count; i++) {
			if (pshape[i]) {
				long x1, y1, x2, y2;
				pshape[i]->Get(x1, y1, x2, y2);
				fwprintf(f, L"%s\t%ld\t%ld\t%ld\t%ld\n",
					pshape[i]->GetName(), x1, y1, x2, y2);
			}
		}
		fclose(f);
	}

}

void MyEditor::Load(HWND hWnd) {
	wchar_t fileName[MAX_PATH] = L"";
	OPENFILENAME ofn = { 0 };
	ofn.lStructSize = sizeof(ofn);
	ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
	ofn.lpstrFile = fileName;
	ofn.lpstrDefExt = L"txt";
	ofn.nMaxFile = MAX_PATH;
	ofn.Flags = OFN_FILEMUSTEXIST;

	if (!GetOpenFileNameW(&ofn)) return;

	FILE* f = nullptr;
	if (_wfopen_s(&f, fileName, L"rt, ccs=UTF-8") == 0 && f != nullptr) {
		Clear(nullptr);
		wchar_t line[256];
		wchar_t name[64];
		long x1, y1, x2, y2;
		while (fgetws(line, _countof(line), f)) {
			if (swscanf_s(line, L"%63[^\t]\t%ld\t%ld\t%ld\t%ld",
				name, (unsigned)_countof(name), &x1, &y1, &x2, &y2) == 5) {
				Shape* pShape = CreateShapeByName(name);
				if (pShape) {
					pShape->Set(x1, y1, x2, y2);
					AddShape(pShape);
				}
			}
		}
		fclose(f);
		InvalidateRect(hWnd, nullptr, TRUE);
	}
}