#include <Windows.h>
#include <stdlib.h>
#include <string>
#include <time.h>
#include <cmath>


//глобальные переменные
HWND g_hEditIterations; //поле для ввода количества итерация
HWND g_hButtonDraw; //кнопка для отрисовки
int g_points = 100000; //количество точек по умолчанию
bool g_drawFractal = false; //отрисован/не отрисован


///функция для отрисовки ковра Серпинского
void drawSierpinskiCarpet(HDC hdc, int x, int y, int size, int points) {

    int attractors[8][2] = { //точки-аттракторы (каждая точка - центр своего квадрата)
        {x, y}, //верхний левый
        {x + size / 3, y}, //верхний средний
        {x + 2 * size / 3, y}, //верхний правый
        {x, y + size / 3}, //средний левый
        {x + 2 * size / 3, y + size / 3}, //средний правый
        {x, y + 2 * size / 3}, //нижний левый
        {x + size / 3, y + 2 * size / 3}, //нижний средний
        {x + 2 * size / 3, y + 2 * size / 3} //нижний правый
    };

    //генерируем случайную точку
    int px = x + rand() % size;
    int py = y + rand() % size;

    for (int i = 0; i < points; i++) {
        int center = rand() % 8; //выбираем аттрактор

        px = (px + 2 * attractors[center][0]) / 3; //обновляем координату X
        py = (py + 2 * attractors[center][1]) / 3; //обновляем координату Y

        SetPixel(hdc, px, py, RGB(0, 0, 0)); //рисуем точку
    }
}


//функция-обработчик сообщений окна
LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE:

        //элементы управления пользовательского графическогоо интерфейса
        g_hEditIterations = CreateWindowEx(0, L"EDIT", NULL, WS_CHILD | WS_VISIBLE | WS_BORDER | ES_NUMBER, 10, 20, 100, 30, hwnd, NULL, NULL, NULL); //задаём в окне поле для ввода итераций

        SetWindowText(g_hEditIterations, L"100000"); // устанавливаем значение 100000

        g_hButtonDraw = CreateWindowEx(0, L"BUTTON", L"Построить", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 10, 60, 100, 30, hwnd, (HMENU)3, NULL, NULL); //~ кнопку "Построить"
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == 3) { //обработка нажатия кнопки "построить"
            char buffer[256];
            GetWindowTextA(g_hEditIterations, buffer, 256);
            g_points = atoi(buffer); //получаем количество итераций
            g_drawFractal = true; //фрактал отрисован, меняем флаг на true
            InvalidateRect(hwnd, NULL, TRUE); //перерисовываем окно
        }
        break;

    case WM_PAINT: //отрисовка
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        RECT rect;
        GetClientRect(hwnd, &rect);
        if (g_drawFractal) {
            int size = min(rect.right, rect.bottom) - 20; //размер квадрата ковра
            drawSierpinskiCarpet(hdc, (rect.right - size) / 2, (rect.bottom - size) / 2, size, g_points);
        }
        EndPaint(hwnd, &ps);
    }
    break;

    case WM_DESTROY: //закрытие окна
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, message, wParam, lParam);
    }
    return 0;
}

//главная функция для создания окна (включает обработки ошибок)
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSEX wc;
    HWND hwnd;
    MSG Msg;

    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = 0;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = L"FractalClass";
    wc.hIconSm = LoadIcon(NULL, IDI_APPLICATION);

    if (!RegisterClassEx(&wc)) {
        MessageBox(NULL, L"Window Registration Failed!", L"Error!", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    hwnd = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        L"FractalClass",
        L"Ковёр Серпинского",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1200, 900,
        NULL, NULL, hInstance, NULL);

    if (hwnd == NULL) {
        MessageBox(NULL, L"Window Creation Failed!", L"Error!", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    while (GetMessage(&Msg, NULL, 0, 0) > 0) {
        TranslateMessage(&Msg);
        DispatchMessage(&Msg);
    }

    return Msg.wParam;
}
