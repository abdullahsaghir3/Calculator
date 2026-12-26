#include <windows.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <cstdlib>
using namespace std;

HWND display;              // the calculator screen (big line)
HWND typed;                // small line that shows what you type
double firstNumber = 0;    // number typed before the operator
char operation = 0;        // +  -  *  /  (0 means none)
bool newNumber = true;     // true: next digit starts a new number

string current = "0";      // number being typed, or the answer

string getText()
{
    return current;
}

void show(string value)
{
    current = value;
}

// Turn a number into text, without extra zeros
string toText(double number)
{
    ostringstream out;
    out << setprecision(12) << number;
    return out.str();
}

// Show the sum on the small line, e.g. "2 + 2"
void showTyped(string end)
{
    string line = toText(firstNumber) + " " + operation + " " + end;
    SetWindowTextA(typed, line.c_str());
}

// Do the pending calculation and show the answer
void calculate()
{
    double second = atof(getText().c_str());
    double result = 0;

    if (operation == '+') result = firstNumber + second;
    if (operation == '-') result = firstNumber - second;
    if (operation == '*') result = firstNumber * second;
    if (operation == '/')
    {
        if (second == 0)
        {
            show("Error");
            operation = 0;
            newNumber = true;
            return;
        }
        result = firstNumber / second;
    }

    if (result == 0) result = 0;        // avoids showing "-0"

    show(toText(result));
    operation = 0;
    newNumber = true;
}

// Each button's ID is its own character, e.g. '7' or '+'
void handleButton(char key)
{
    string value = getText();

    if (key == 'C')                      // clear everything
    {
        show("0");
        firstNumber = 0;
        operation = 0;
        newNumber = true;
    }
    else if (key >= '0' && key <= '9')   // digit
    {
        if (newNumber || value == "0")
            show(string(1, key));
        else if (value.length() < 11)
            show(value + key);
        newNumber = false;
    }
    else if (key == '.')                 // decimal point
    {
        if (newNumber)
            show("0.");
        else if (value.find('.') == string::npos)
            show(value + ".");
        newNumber = false;
    }
    else if (value == "Error")           // only digits, . and C work now
    {
        return;
    }
    else if (key == 'D')                 // delete last typed digit
    {
        if (newNumber)
        {
            if (operation != 0)          // remove the operator
            {
                show(toText(firstNumber));
                operation = 0;
                newNumber = false;
            }
            return;                      // don't edit an answer
        }

        value.erase(value.length() - 1);
        if (value.empty()) value = "0";
        show(value);
    }
    else if (key == '=')
    {
        if (operation != 0)
        {
            showTyped(getText() + " =");     // e.g. "2 + 2 ="
            calculate();
        }
    }
    else                                 // + - * /
    {
        // for 2 + 3 + 4, solve 2 + 3 first
        if (operation != 0 && !newNumber) calculate();
        if (getText() == "Error") return;

        firstNumber = atof(getText().c_str());
        operation = key;
        newNumber = true;
    }
}

// Update both lines after every click
void updateScreen(char key)
{
    string line = current;

    if (operation != 0)        // e.g. "2 + " and then "2 + 2"
    {
        line = toText(firstNumber) + " " + operation + " ";
        if (!newNumber) line += current;
    }

    SetWindowTextA(display, line.c_str());

    if (key != '=')            // small line is only used for the answer
        SetWindowTextA(typed, "");
}

// Create one button
void createButton(HWND window, const char* text, char id, int x, int y, int width)
{
    CreateWindowA("BUTTON", text,
        WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,   // we paint it ourselves
        x, y, width, 50,
        window, (HMENU)(INT_PTR)id, NULL, NULL);
}

// Paint one button with its color
void drawButton(DRAWITEMSTRUCT* button)
{
    int id = button->CtlID;
    COLORREF color = RGB(65, 70, 100);                      // numbers
    if (id == '+' || id == '-' || id == '*' || id == '/')
        color = RGB(255, 149, 0);                           // operators
    if (id == 'C') color = RGB(230, 70, 70);                // clear
    if (id == 'D') color = RGB(140, 90, 200);               // delete
    if (id == '=') color = RGB(40, 170, 100);               // equals

    if (button->itemState & ODS_SELECTED)                   // pressed: darker
        color = RGB(GetRValue(color) * 7 / 10,
                    GetGValue(color) * 7 / 10,
                    GetBValue(color) * 7 / 10);

    HBRUSH brush = CreateSolidBrush(color);
    FillRect(button->hDC, &button->rcItem, brush);
    DeleteObject(brush);

    char text[10];
    GetWindowTextA(button->hwndItem, text, 10);
    SetBkMode(button->hDC, TRANSPARENT);
    SetTextColor(button->hDC, RGB(255, 255, 255));
    DrawTextA(button->hDC, text, -1, &button->rcItem,
              DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    static HBRUSH screenBrush = CreateSolidBrush(RGB(200, 240, 220));

    switch (message)
    {
        case WM_CREATE:
        {
            typed = CreateWindowA("STATIC", "",
                WS_VISIBLE | WS_CHILD | SS_RIGHT | SS_CENTERIMAGE,
                15, 10, 310, 30, window, NULL, NULL, NULL);

            display = CreateWindowA("STATIC", "0",
                WS_VISIBLE | WS_CHILD | SS_RIGHT | SS_CENTERIMAGE,
                15, 40, 310, 50, window, NULL, NULL, NULL);

            HFONT font = CreateFontA(24, 0, 0, 0, FW_BOLD, 0, 0, 0,
                DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
            SendMessageA(display, WM_SETFONT, (WPARAM)font, TRUE);

            HFONT smallFont = CreateFontA(18, 0, 0, 0, FW_NORMAL, 0, 0, 0,
                DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
            SendMessageA(typed, WM_SETFONT, (WPARAM)smallFont, TRUE);

            const char* names[] = { "7", "8", "9", "/",
                                    "4", "5", "6", "*",
                                    "1", "2", "3", "-",
                                    "0", ".", "C", "+" };

            for (int i = 0; i < 16; i++)
                createButton(window, names[i], names[i][0],
                             15 + (i % 4) * 80, 100 + (i / 4) * 60, 70);

            createButton(window, "DEL", 'D', 15, 340, 150);
            createButton(window, "=", '=', 175, 340, 150);
            return 0;
        }

        case WM_COMMAND:                 // a button was clicked
            handleButton((char)LOWORD(wParam));
            updateScreen((char)LOWORD(wParam));
            return 0;

        case WM_DRAWITEM:                // a button needs painting
        {
            DRAWITEMSTRUCT* button = (DRAWITEMSTRUCT*)lParam;
            HFONT font = CreateFontA(24, 0, 0, 0, FW_BOLD, 0, 0, 0,
                DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
            HGDIOBJ old = SelectObject(button->hDC, font);
            drawButton(button);
            SelectObject(button->hDC, old);
            DeleteObject(font);
            return TRUE;
        }

        case WM_CTLCOLORSTATIC:          // color of the screen
            SetTextColor((HDC)wParam, RGB(20, 40, 40));
            SetBkColor((HDC)wParam, RGB(200, 240, 220));
            return (LRESULT)screenBrush;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcA(window, message, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow)
{
    WNDCLASSA wc = {};
    wc.hInstance = hInstance;
    wc.lpszClassName = "CalculatorWindow";
    wc.lpfnWndProc = WindowProcedure;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(30, 32, 48));   // dark background
    RegisterClassA(&wc);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT size = { 0, 0, 340, 405 };      // space inside the window
    AdjustWindowRect(&size, style, FALSE);

    HWND window = CreateWindowA("CalculatorWindow", "My Basic Calculator", style,
        300, 150, size.right - size.left, size.bottom - size.top,
        NULL, NULL, hInstance, NULL);
    ShowWindow(window, nCmdShow);

    MSG message = {};
    while (GetMessageA(&message, NULL, 0, 0))
    {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
    return 0;
}
