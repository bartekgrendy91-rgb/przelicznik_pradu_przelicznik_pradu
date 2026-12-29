
#define UNICODE
#define _UNICODE

#include <windows.h>
#include <commctrl.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <cmath>

#pragma comment(lib, "Comctl32.lib")

#define ID_PROVIDER 101
#define ID_RATE     102
#define ID_POWER    103
#define ID_START    104
#define ID_PAUSE    105
#define ID_STOP     106
#define ID_CLOCK    107
#define ID_KWH      108
#define ID_PLN      109

using Clock = std::chrono::steady_clock;

HWND hProvider, hRate, hPower;
HWND hClock, hKwh, hPln;

HFONT hFont, hBoldFont, hClockFont;

Clock::time_point startTime;
double elapsed = 0;
bool running = false;

double GetNumber(HWND hwnd)
{
    wchar_t buffer[128];
    GetWindowTextW(hwnd, buffer, 128);

    wchar_t* end = nullptr;
    double value = wcstod(buffer, &end);

    if (end == buffer || !std::isfinite(value))
        return 0;

    return value;
}

double GetElapsed()
{
    double total = elapsed;

    if (running)
        total += std::chrono::duration<double>(
            Clock::now() - startTime
        ).count();

    return total;
}

std::wstring FormatTime(double seconds)
{
    long long total = (long long)seconds;

    long long h = total / 3600;
    long long m = (total % 3600) / 60;
    long long s = total % 60;

    std::wstringstream ss;

    ss << std::setfill(L'0')
       << std::setw(2) << h << L":"
       << std::setw(2) << m << L":"
       << std::setw(2) << s;

    return ss.str();
}

HWND CreateControl(
    HWND parent,
    const wchar_t* type,
    const wchar_t* text,
    DWORD style,
    int x, int y, int w, int h,
    int id
)
{
    HWND control = CreateWindowExW(
        0, type, text,
        WS_CHILD | WS_VISIBLE | style,
        x, y, w, h,
        parent,
        (HMENU)(INT_PTR)id,
        GetModuleHandleW(nullptr),
        nullptr
    );

    if (control && hFont)
        SendMessageW(control, WM_SETFONT, (WPARAM)hFont, TRUE);

    return control;
}

void Label(
    HWND parent,
    const wchar_t* text,
    int x, int y, int w, int h,
    bool bold = false
)
{
    HWND control = CreateControl(
        parent, L"STATIC", text,
        SS_LEFT,
        x, y, w, h, 0
    );

    if (bold)
        SendMessageW(control, WM_SETFONT, (WPARAM)hBoldFont, TRUE);
}

void UpdateDisplay()
{
    double seconds = GetElapsed();

    double power = GetNumber(hPower);
    double rate = GetNumber(hRate);

    double kwh = power * seconds / 3600000.0;
    double cost = kwh * rate;

    SetWindowTextW(hClock, FormatTime(seconds).c_str());

    std::wstringstream a, b;

    a << std::fixed << std::setprecision(3) << kwh;
    b << std::fixed << std::setprecision(2) << cost;

    SetWindowTextW(hKwh, a.str().c_str());
    SetWindowTextW(hPln, b.str().c_str());
}

void StartTimer(HWND hwnd)
{
    if (!running)
    {
        startTime = Clock::now();
        running = true;
        SetTimer(hwnd, 1, 1000, nullptr);
    }

    UpdateDisplay();
}

void PauseTimer(HWND hwnd)
{
    if (running)
    {
        elapsed += std::chrono::duration<double>(
            Clock::now() - startTime
        ).count();

        running = false;
        KillTimer(hwnd, 1);
    }

    UpdateDisplay();
}

void StopTimer(HWND hwnd)
{
    PauseTimer(hwnd);
    elapsed = 0;
    UpdateDisplay();
}

void CreateApplication(HWND hwnd)
{
    hFont = CreateFontW(
        16, 0, 0, 0, FW_NORMAL,
        FALSE, FALSE, FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,
        DEFAULT_PITCH,
        L"Segoe UI"
    );

    hBoldFont = CreateFontW(
        16, 0, 0, 0, FW_SEMIBOLD,
        FALSE, FALSE, FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,
        DEFAULT_PITCH,
        L"Segoe UI"
    );

    hClockFont = CreateFontW(
        30, 0, 0, 0, FW_BOLD,
        FALSE, FALSE, FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,
        FIXED_PITCH,
        L"Consolas"
    );

    // NAWIGACJA

    Label(hwnd,
        L"Programy  >  Narzedzia  >  PRZELICZNIK PRADU",
        18, 12, 600, 22);

    // NAGLOWEK

    Label(hwnd,
        L"Przelicznik zuzycia energii elektrycznej",
        20, 52, 650, 25, true);

    Label(hwnd,
        L"Monitoruj czas pracy urzadzenia, zuzycie energii i koszty.",
        20, 79, 650, 20);

    // USTAWIENIA

    CreateControl(hwnd, L"BUTTON",
        L"Ustawienia i parametry urzadzenia",
        BS_GROUPBOX, 15, 110, 690, 235, 0);

    Label(hwnd, L"Dostawca pradu:", 35, 143, 180, 20, true);

    hProvider = CreateControl(
        hwnd, L"EDIT", L"PGE Lublin",
        WS_BORDER | ES_AUTOHSCROLL,
        35, 165, 300, 25, ID_PROVIDER);

    Label(hwnd, L"Stawka (PLN/kWh):", 35, 202, 180, 20, true);

    hRate = CreateControl(
        hwnd, L"EDIT", L"0.75",
        WS_BORDER | ES_AUTOHSCROLL,
        35, 224, 150, 25, ID_RATE);

    Label(hwnd, L"Moc urzadzenia (W):", 220, 202, 180, 20, true);

    hPower = CreateControl(
        hwnd, L"EDIT", L"200",
        WS_BORDER | ES_AUTOHSCROLL,
        220, 224, 150, 25, ID_POWER);

    // PRZYCISKI

    CreateControl(hwnd, L"BUTTON", L"> Start",
        BS_PUSHBUTTON, 35, 275, 100, 30, ID_START);

    CreateControl(hwnd, L"BUTTON", L"|| Pauza",
        BS_PUSHBUTTON, 145, 275, 100, 30, ID_PAUSE);

    CreateControl(hwnd, L"BUTTON", L"X Stop",
        BS_PUSHBUTTON, 255, 275, 100, 30, ID_STOP);

    // ZEGAR

    CreateControl(hwnd, L"BUTTON",
        L"Czas pracy urzadzenia",
        BS_GROUPBOX, 15, 355, 690, 90, 0);

    hClock = CreateControl(
        hwnd, L"STATIC", L"00:00:00",
        SS_CENTER, 30, 380, 660, 45, ID_CLOCK);

    SendMessageW(hClock, WM_SETFONT,
        (WPARAM)hClockFont, TRUE);

    // SALDO

    CreateControl(hwnd, L"BUTTON",
        L"Saldo i podsumowanie zuzycia",
        BS_GROUPBOX, 15, 455, 690, 115, 0);

    Label(hwnd, L"Zuzycie energii (kWh):",
        35, 485, 230, 20, true);

    hKwh = CreateControl(
        hwnd, L"STATIC", L"0.000",
        SS_LEFT, 35, 510, 250, 30, ID_KWH);

    hPln = CreateControl(
        hwnd, L"STATIC", L"0.00",
        SS_LEFT, 350, 510, 250, 30, ID_PLN);

    Label(hwnd, L"Naliczony koszt (PLN):",
        350, 485, 230, 20, true);

    // STOPKA

    Label(hwnd,
        L"PRZELICZNIK PRADU v.0.02 | BartekLive | Program lokalny",
        18, 590, 650, 20);
}

LRESULT CALLBACK WindowProcedure(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
)
{
    switch (msg)
    {
        case WM_CREATE:
            CreateApplication(hwnd);
            UpdateDisplay();
            return 0;

        case WM_COMMAND:

            switch (LOWORD(wParam))
            {
                case ID_START:
                    StartTimer(hwnd);
                    return 0;

                case ID_PAUSE:
                    PauseTimer(hwnd);
                    return 0;

                case ID_STOP:
                    StopTimer(hwnd);
                    return 0;
            }

            if (
                (LOWORD(wParam) == ID_RATE ||
                 LOWORD(wParam) == ID_POWER) &&
                HIWORD(wParam) == EN_CHANGE
            )
            {
                UpdateDisplay();
            }

            return 0;

        case WM_TIMER:
            UpdateDisplay();
            return 0;

        case WM_CTLCOLORSTATIC:
        {
            HDC dc = (HDC)wParam;
            HWND control = (HWND)lParam;

            SetBkColor(dc, RGB(255,255,255));
            SetTextColor(dc, RGB(40,40,40));

            if (control == hClock || control == hKwh)
                SetTextColor(dc, RGB(35,85,120));

            if (control == hPln)
                SetTextColor(dc, RGB(45,115,60));

            static HBRUSH brush =
                CreateSolidBrush(RGB(255,255,255));

            return (LRESULT)brush;
        }

        case WM_CLOSE:
            KillTimer(hwnd, 1);
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:

            if (hFont) DeleteObject(hFont);
            if (hBoldFont) DeleteObject(hBoldFont);
            if (hClockFont) DeleteObject(hClockFont);

            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(
    HINSTANCE instance,
    HINSTANCE,
    PWSTR,
    int show
)
{
    INITCOMMONCONTROLSEX icc = {};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_STANDARD_CLASSES;

    InitCommonControlsEx(&icc);

    const wchar_t CLASS_NAME[] =
        L"BartekLivePowerCalculator";

    WNDCLASSW wc = {};

    wc.lpfnWndProc = WindowProcedure;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground =
        CreateSolidBrush(RGB(255,255,255));

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"PRZELICZNIK PRADU v.0.02 - BartekLive",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        750,
        670,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    if (!hwnd)
        return 0;

    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);

    MSG msg = {};

    while (GetMessageW(&msg, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return (int)msg.wParam;
}

