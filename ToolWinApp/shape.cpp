#include "shape.h"

void Shape::Set(long x1, long y1, long x2, long y2) {
    xs1 = x1;
    ys1 = y1;
    xs2 = x2;
    ys2 = y2;
}

void Shape::Get(long& x1, long& y1, long& x2, long& y2) const {
    x1 = xs1;
    y1 = ys1;
    x2 = xs2;
    y2 = ys2;
}

void PointShape::Show(HDC hdc) {
    // Малюємо невеликий маркер 3x3, щоб точку було добре видно при будь-якому масштабі
    HBRUSH hBrush = CreateSolidBrush(RGB(0, 0, 0));
    RECT rc = { xs1 - 1, ys1 - 1, xs1 + 2, ys1 + 2 };
    FillRect(hdc, &rc, hBrush);
    DeleteObject(hBrush);
}

Shape* PointShape::Clone() const {
    return new PointShape();
}

void LineShape::Show(HDC hdc) {
    if (GetROP2(hdc) != R2_NOTXORPEN) {
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        MoveToEx(hdc, xs1, ys1, nullptr);
        LineTo(hdc, xs2, ys2);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
    else {
        MoveToEx(hdc, xs1, ys1, nullptr);
        LineTo(hdc, xs2, ys2);
    }
}

Shape* LineShape::Clone() const {
    return new LineShape();
}

void RectShape::Show(HDC hdc) {
    if (GetROP2(hdc) != R2_NOTXORPEN) {
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HBRUSH hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
        Rectangle(hdc, min(xs1, xs2), min(ys1, ys2), max(xs1, xs2), max(ys1, ys2));
        SelectObject(hdc, hOldPen);
        SelectObject(hdc, hOldBrush);
        DeleteObject(hPen);
    }
    else {
        Rectangle(hdc, xs1, ys1, xs2, ys2);
    }
}

Shape* RectShape::Clone() const {
    return new RectShape();
}

void EllipseShape::Show(HDC hdc) {
    if (GetROP2(hdc) != R2_NOTXORPEN) {
        HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        HBRUSH hBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
        HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
        Ellipse(hdc, min(xs1, xs2), min(ys1, ys2), max(xs1, xs2), max(ys1, ys2));
        SelectObject(hdc, hOldPen);
        SelectObject(hdc, hOldBrush);
        DeleteObject(hPen);
    }
    else {
        Ellipse(hdc, min(xs1, xs2), min(ys1, ys2), max(xs1, xs2), max(ys1, ys2));
    }
}

Shape* EllipseShape::Clone() const {
    return new EllipseShape();
}