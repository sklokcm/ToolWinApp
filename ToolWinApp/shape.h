#pragma once
#include <windows.h>

class Shape {
protected:
    long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;

public:
    virtual ~Shape() = default;

    void Set(long x1, long y1, long x2, long y2);
    void Get(long& x1, long& y1, long& x2, long& y2) const;

    virtual void Show(HDC hdc) = 0;
    virtual Shape* Clone() const = 0;
    virtual const wchar_t* GetName() const = 0;
};

class PointShape : public Shape {
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override;
    const wchar_t* GetName() const override { return L"Point"; }
};

class LineShape : public Shape {
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override;
    const wchar_t* GetName() const override { return L"Line"; }
};

class RectShape : public Shape {
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override;
    const wchar_t* GetName() const override { return L"Rectangle"; }
};

class EllipseShape : public Shape {
public:
    void Show(HDC hdc) override;
    Shape* Clone() const override;
    const wchar_t* GetName() const override { return L"Ellipse"; }
};