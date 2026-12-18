#include <windows.h>
#include "resource.h"

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
HINSTANCE g_hInst;
LPCTSTR lpszClass = TEXT("Menu");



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
	//WndClass.hIcon = LoadIcon(NULL, MAKEINTRESOURCE(IDC_ICON1));
	WndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	//WndClass.hCorsor = LoadCursor(NULL, MAKEINTRESOURCE(IDC_CURSOR1));
	WndClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	WndClass.lpszMenuName = MAKEINTRESOURCE(IDR_MENU2);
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

	// Load the accelerator table
	HACCEL hAccel = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDR_ACCELERATOR1));

	// Message loop: repeat until WM_QUIT is received
	while (GetMessage(&Message, NULL, 0, 0)) {
		//TranslateMessage(&Message);
		//DispatchMessage(&Message);

		if (!TranslateAccelerator(hWnd, hAccel, &Message)) {
			TranslateMessage(&Message);
			DispatchMessage(&Message);
		}
	}

	return (int)Message.wParam;
}


// Window procedure: callback function that handles messages sent by the OS
LRESULT CALLBACK WndProc(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam) {
	int nResult; // 메시지 박스 결과를 저장할 변수
	HDC hdc;

	switch (iMessage) {
	case WM_COMMAND: // wParam 하위 16비트(항목의 ID 접근)
		switch (LOWORD(wParam)) {
		case ID_FILE_OPEN:
			MessageBox(hWnd, TEXT("Clicked Open!"), TEXT("Menu"), MB_OK);
			break;
		case ID_FILE_CLOSE:
			DestroyWindow(hWnd);
			break;
		case ID_FILE_SAVE:
			MessageBox(hWnd, TEXT("Clicked Save!"), TEXT("Menu"), MB_OK);
			break;
		case ID_FILE_EDIT:
			MessageBox(hWnd, TEXT("Clicked Edit!"), TEXT("Menu"), MB_OK);
			break;
		case ID_EDIT_CUT:
			MessageBox(hWnd, TEXT("Clicked Cut!"), TEXT("Menu"), MB_OK);
			break;
		case ID_EDIT_COPY:
			MessageBox(hWnd, TEXT("Clicked Copy!"), TEXT("Menu"), MB_OK);
			break;
		case ID_EDIT_PASTE:
			MessageBox(hWnd, TEXT("Clicked Paste!"), TEXT("Menu"), MB_OK);
			break;
		}

		return 0;

	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}

	return DefWindowProc(hWnd, iMessage, wParam, lParam);
}