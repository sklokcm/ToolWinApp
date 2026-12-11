#pragma once
#include <windows.h>
#include "framework.h"
#include <commdlg.h>
#include <cstdio>
#include <cwchar>
#include "Resource.h"
#include "shape.h"

class MyEditor {
private:
	Shape **pshape;
	int count;
	int capacity;
	Shape* pCurShape;      

	long xstart, ystart, xend, yend;    
	bool isDrawing;

	double scale;
	int panX;
	int panY;
	bool isPanMode;
	bool isPanning;
	POINT lastPanPt;

	void AddShape(Shape* pShape);
	void DrawRubberTrace(HWND hWnd);
	void SetupViewport(HDC hdc) const;
	POINT ScreenToWorld(POINT pt) const;
	Shape* CreateShapeByName(const wchar_t* name);
public:
	MyEditor();
	~MyEditor();

	void Start(Shape* pShape);
	void EnablePanMode();

	void OnLBdown(HWND);
	void OnLBup(HWND);
	void OnMouseMove(HWND);
	void OnPaint(HWND);

	void Save(HWND hWnd);
	void Load(HWND hWnd);
	void ZoomIn(HWND hWnd);
	void ZoomOut(HWND hWnd);
	void Clear(HWND hWnd);
};



