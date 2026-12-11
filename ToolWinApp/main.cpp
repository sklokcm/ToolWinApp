#include "framework.h"
#include "main.h"

#define MAX_LOADSTRING 100

class EditorToolWin : public MyToolWinClass {
private:
    HWND hMainWnd = nullptr;
    MyEditor* pEditor = nullptr;
    int activeTool = 0;

public:
    void Setup(HWND hWnd, MyEditor* editor) {
        hMainWnd = hWnd;
        pEditor = editor;

        static const wchar_t* tips[10] = {
            L"Точка",
            L"Лінія",
            L"Прямокутник",
            L"Еліпс",
            L"Збільшити масштаб",
            L"Зменшити масштаб",
            L"Переміщення по полотну",
            L"Очистити полотно",
            L"Зберегти у файл",
            L"Завантажити з файлу"
        };
        
        static const bool checkable[10] = { true, true, true, true, false, false, true, false, false, false};

        SetButtonsBitmap(IDB_BITMAP1);
        SetTooltips(tips, 10);
        SetCheckableButtons(checkable, 10);
    }

    void Open(HINSTANCE inst, int cols, int rows) {
        if (Create(hMainWnd, inst, cols, rows)) {
            SetActiveButton(activeTool);
            OnButtonClick(activeTool);
        }
    }

protected:
    void OnButtonClick(int index) override {
        if (!pEditor || !hMainWnd) return;

        switch (index) {
        case 0: activeTool = 0; pEditor->Start(new PointShape()); break;
        case 1: activeTool = 1; pEditor->Start(new LineShape()); break;
        case 2: activeTool = 2; pEditor->Start(new RectShape()); break;
        case 3: activeTool = 3; pEditor->Start(new EllipseShape()); break;
        case 4: pEditor->ZoomIn(hMainWnd); break;
        case 5: pEditor->ZoomOut(hMainWnd); break;
        case 6: activeTool = 6; pEditor->EnablePanMode(); break;
        case 7: pEditor->Clear(hMainWnd); break;
        case 8: pEditor->Save(hMainWnd); break;
        case 9: pEditor->Load(hMainWnd); break;
        }
    }
};

HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name
MyEditor editor;                              
EditorToolWin toolWin;                        

ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_TOOLWINAPP, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_TOOLWINAPP));

    MSG msg;

    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}

ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TOOLWINAPP));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_TOOLWINAPP);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; 

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        toolWin.Setup(hWnd, &editor);
        break;
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            switch (wmId)
            {
            case IDM_TOOLWIN:
                toolWin.Open(hInst, 2, 5);
                break;
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_LBUTTONDOWN:
        editor.OnLBdown(hWnd);
        break;

    case WM_MOUSEMOVE:
        editor.OnMouseMove(hWnd);
        break;

    case WM_LBUTTONUP:
        editor.OnLBup(hWnd);
        break;

    case WM_PAINT:
        editor.OnPaint(hWnd);
        break;

    case WM_DESTROY:
        toolWin.Destroy();
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
