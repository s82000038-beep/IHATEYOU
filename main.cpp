#include <windows.h>
#include <cwchar>

HWND hMainWnd, hEdit, hLabel, hTimerLabel, hBtn;
int secondsLeft = 7200;
bool unlocked = false;
HBRUSH hBgBrush;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        hLabel = CreateWindowW(L"STATIC", L"Виндовс заблокирован by sharkproject !", 
            WS_CHILD | WS_VISIBLE | SS_CENTER, 0, 0, 0, 0, hwnd, NULL, NULL, NULL);
        
        hTimerLabel = CreateWindowW(L"STATIC", L"Осталось: 02:00:00", 
            WS_CHILD | WS_VISIBLE | SS_CENTER, 0, 0, 0, 0, hwnd, NULL, NULL, NULL);

        hEdit = CreateWindowW(L"EDIT", L"", 
            WS_CHILD | WS_VISIBLE | WS_BORDER | ES_PASSWORD | ES_CENTER, 0, 0, 0, 0, hwnd, NULL, NULL, NULL);

        hBtn = CreateWindowW(L"BUTTON", L"Разблокировать", 
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 0, 0, 0, 0, hwnd, (HMENU)1, NULL, NULL);

        HFONT hFontBig = CreateFontW(40, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        HFONT hFontMid = CreateFontW(30, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        HFONT hFontSmall = CreateFontW(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");

        SendMessage(hLabel, WM_SETFONT, (WPARAM)hFontBig, TRUE);
        SendMessage(hTimerLabel, WM_SETFONT, (WPARAM)hFontMid, TRUE);
        SendMessage(hEdit, WM_SETFONT, (WPARAM)hFontSmall, TRUE);
        SendMessage(hBtn, WM_SETFONT, (WPARAM)hFontSmall, TRUE);
        SetTimer(hwnd, 1, 1000, NULL);
        break;
    }
    case WM_SIZE: {
        int w = LOWORD(lParam), h = HIWORD(lParam);
        SetWindowPos(hLabel, NULL, 0, h/2 - 150, w, 60, SWP_NOZORDER);
        SetWindowPos(hTimerLabel, NULL, 0, h/2 - 50, w, 50, SWP_NOZORDER);
        SetWindowPos(hEdit, NULL, w/2 - 200, h/2 + 50, 400, 50, SWP_NOZORDER);
        SetWindowPos(hBtn, NULL, w/2 - 100, h/2 + 130, 200, 50, SWP_NOZORDER);
        break;
    }
    case WM_TIMER: {
        if (wParam == 1 && secondsLeft > 0) {
            secondsLeft--;
            int h = secondsLeft / 3600, m = (secondsLeft % 3600) / 60, s = secondsLeft % 60;
            wchar_t buf[64];
            swprintf_s(buf, 64, L"Осталось: %02d:%02d:%02d", h, m, s);
            SetWindowTextW(hTimerLabel, buf);
        }
        if (wParam == 2) {
            KillTimer(hwnd, 2);
            SetWindowTextW(hLabel, L"Виндовс заблокирован by sharkproject !");
        }
        break;
    }
    case WM_CTLCOLORSTATIC: {
        HDC hdc = (HDC)wParam;
        SetTextColor(hdc, RGB(255, 255, 255));
        SetBkColor(hdc, RGB(10, 15, 25));
        return (LRESULT)hBgBrush;
    }
    case WM_COMMAND: {
        if (LOWORD(wParam) == 1) {
            wchar_t buf[64];
            GetWindowTextW(hEdit, buf, 64);
            if (wcscmp(buf, L"123") == 0) {
                unlocked = true;
                ShowCursor(TRUE);
                BlockInput(FALSE);
                DestroyWindow(hwnd);
            } else {
                SetWindowTextW(hLabel, L"НЕВЕРНЫЙ ПАРОЛЬ");
                SetWindowTextW(hEdit, L"");
                SetTimer(hwnd, 2, 500, NULL);
            }
        }
        break;
    }
    case WM_KEYDOWN: {
        if (wParam == VK_ESCAPE) return 0;
        if (wParam == VK_F4 && (GetKeyState(VK_MENU) & 0x8000)) return 0;
        break;
    }
    case WM_CLOSE: {
        if (!unlocked) return 0;
        break;
    }
    case WM_DESTROY: {
        PostQuitMessage(0);
        break;
    }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    hBgBrush = CreateSolidBrush(RGB(10, 15, 25));
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hbrBackground = hBgBrush;
    wc.lpszClassName = L"LockWindow";
    wc.hCursor = NULL;
    RegisterClassW(&wc);

    hMainWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        L"LockWindow", L"Windows Security",
        WS_POPUP | WS_VISIBLE,
        0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN),
        NULL, NULL, hInstance, NULL
    );

    BlockInput(TRUE);
    ShowCursor(FALSE);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
