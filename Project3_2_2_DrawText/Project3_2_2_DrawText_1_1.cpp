#include <windows.h>
#include "resource2.h"

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
HINSTANCE g_hInst;
LPCTSTR lpszClass = TEXT("DrawText");



int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpszCmdParam, _In_ int nCmdShow) {
	HWND hWnd;
	MSG Message;
	WNDCLASS WndClass;
	g_hInst = hInstance;


	// Initialize the window class structure
	WndClass.style = CS_HREDRAW | CS_VREDRAW;
	WndClass.lpfnWndProc = WndProc;
	WndClass.cbClsExtra = 0;
	WndClass.cbWndExtra = 0;
	WndClass.hInstance = hInstance;
	WndClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	WndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	WndClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	WndClass.lpszMenuName = MAKEINTRESOURCE(IDR_MENU1);					// resource.h에서 정의된 메뉴 ID를 사용하여 메뉴를 지정
	WndClass.lpszClassName = lpszClass;
	RegisterClass(&WndClass);


	// Create the actual window based on the registered class
	hWnd = CreateWindow(
		lpszClass,
		lpszClass,
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
		NULL,
		(HMENU)NULL,
		hInstance,
		NULL);
	ShowWindow(hWnd, nCmdShow);


	// Message loop: repeat until WM_QUIT is received
	while (GetMessage(&Message, NULL, 0, 0)) {
		TranslateMessage(&Message);
		DispatchMessage(&Message);
	}

	return (int)Message.wParam;
}


// Window procedure: callback function that handles messages sent by the OS
LRESULT CALLBACK WndProc(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam) {
	HDC hdc;
	PAINTSTRUCT ps;
	RECT rt = { 100, 100, 400, 300 };
	// LPCTSTR *str would be a double pointer
	LPCTSTR str = TEXT("Ah, I really want to get off work. After getting home, doing a shoulder workout, and having dinner, "
		"I will call my girlfriend, play some Overwatch, "
		"and I wonder if I can still make it to my board game meetup. "
		"Ah, the day is way too short.");

	switch (iMessage) {
	case WM_COMMAND:							   // wParam 하위 16비트(항목의 ID 접근)
		switch (LOWORD(wParam)) {
		case ID_FILE_OPEN:
			MessageBox(hWnd, TEXT("Clicked Open!"), TEXT("Menu"), MB_OK);
			break;
		case ID_FILE_CLOSE:
			DestroyWindow(hWnd);
			break;
		case ID_FUNC_RECOVER:
			MessageBox(hWnd, TEXT("Clicked Recover!"), TEXT("Menu"), MB_OK);
			UpdateWindow(hWnd);
			SendMessage(hWnd, WM_LBUTTONDOWN, 0, 0); 
			break;
		}
		return 0;
	case WM_LBUTTONDOWN:
	//case WM_PAINT:
		//hdc = BeginPaint(hWnd, &ps);
		//DrawText(hdc, str, -1, &rt, DT_LEFT | DT_WORDBREAK);
		//EndPaint(hWnd, &ps);
		hdc = GetDC(hWnd);
		DrawText(hdc, str, -1, &rt, DT_LEFT | DT_WORDBREAK);
		ReleaseDC(hWnd, hdc);
		return 0;
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}

	return DefWindowProc(hWnd, iMessage, wParam, lParam);
}