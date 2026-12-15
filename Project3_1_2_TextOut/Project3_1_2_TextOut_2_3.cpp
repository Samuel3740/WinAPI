#include <windows.h>
#include "resource.h"

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK ChildProc(HWND, UINT, WPARAM, LPARAM);

HINSTANCE g_hInst;
LPCTSTR lpszWindow = TEXT("ClassName");
LPCTSTR lpszClass = TEXT("ParentsName");
LPCTSTR lpszChildClass = TEXT("Child");

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdParam, int nCmdShow) {
	HWND hWnd;
	MSG Message;
	WNDCLASS WndClass;
	g_hInst = hInstance;

	// 1. 부모 윈도우 클래스 등록
	WndClass.style = CS_HREDRAW | CS_VREDRAW;
	WndClass.lpfnWndProc = WndProc;
	WndClass.cbClsExtra = 0;
	WndClass.cbWndExtra = 0;
	WndClass.hInstance = hInstance;
	WndClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);
	//WndClass.hIcon = LoadIcon(NULL, IDI_ASTERISK);
	//WndClass.hIcon = LoadIcon(NULL, IDI_ERROR);
	//WndClass.hIcon = LoadIcon(NULL, IDI_EXCLAMATION);
	//WndClass.hIcon = LoadIcon(NULL, IDI_QUESTION);
	WndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	//WndClass.hCursor = LoadCursor(NULL, IDC_CROSS);
	//WndClass.hCursor = LoadCursor(NULL, IDC_IBEAM);
	//WndClass.hCursor = LoadCursor(NULL, IDC_NO);
	//WndClass.hCursor = LoadCursor(NULL, IDC_WAIT);
	WndClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	WndClass.lpszMenuName = MAKEINTRESOURCE(IDR_MENU1);
	WndClass.lpszClassName = lpszClass;
	RegisterClass(&WndClass);

	// 2. 자식 윈도우 클래스 등록 (배경색과 프로시저만 다르게 설정)컴픁
	WndClass.lpfnWndProc = ChildProc;
	//WndClass.hbrBackground = (HBRUSH)GetStockObject(LTGRAY_BRUSH);
	//WndClass.hbrBackground = CreateSolidBrush(RGB(255, 0, 0)); 
	WndClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	WndClass.lpszMenuName = NULL;
	WndClass.lpszClassName = lpszChildClass;
	RegisterClass(&WndClass);

	// 3. 부모 윈도우 생성
	hWnd = CreateWindow(lpszClass, lpszWindow, WS_OVERLAPPEDWINDOW | WS_VSCROLL,
		CW_USEDEFAULT, CW_USEDEFAULT, 500, 400,
		NULL, (HMENU)NULL, hInstance, NULL);
	ShowWindow(hWnd, nCmdShow);

	while (GetMessage(&Message, NULL, 0, 0)) {
		TranslateMessage(&Message);
		DispatchMessage(&Message);
	}

	return (int)Message.wParam;
}

// 부모 윈도우 프로시저
LRESULT CALLBACK WndProc(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam) {
	HDC hdc;
	PAINTSTRUCT ps;
	TCHAR str[] = TEXT("Parent Window Plant");	   // 화면에 출력할 문자열

	switch (iMessage) {
	case WM_CREATE:
		// 부모가 생성될 때 자식 윈도우 생성
		CreateWindow(
			lpszChildClass,						   // 자식 클래스 이름
			NULL,								   // 타이틀바 없음
			WS_CHILD | WS_VISIBLE | WS_BORDER,	   // 자식 스타일 필수
			//TEXT("Child Title"),                 // 1. NULL 대신 타이틀바에 표시할 제목 입력
			//WS_CHILD | WS_VISIBLE | WS_CAPTION,  // 2. WS_CAPTION 추가 (타이틀바 + 테두리 포함)
			50, 50, 250, 150,					   // 부모 클라이언트 영역 기준 좌표/크기
			hWnd,								   // 부모 윈도우 핸들 전달
			(HMENU)100,							   // 자식 윈도우 고유 ID
			g_hInst,
			NULL
		);
		return 0;
	case WM_COMMAND:							   // wParam 하위 16비트(항목의 ID 접근)
		switch (LOWORD(wParam)) {
		case ID_MENU_OPEN:
			MessageBox(hWnd, TEXT("Clicked Open!"), TEXT("Menu"), MB_OK);
			break;
		case ID_MENU_CLOSE:
			DestroyWindow(hWnd);
			break;
		case ID_MENU_RECOVER:
			MessageBox(hWnd, TEXT("Clicked Recover!"), TEXT("Menu"), MB_OK);
			UpdateWindow(GetDlgItem(hWnd, 100));                         // 무효 영역(0인 영역)이 없으면 스킵, 있으면 WM_PAINT 호출
			SendMessage(GetDlgItem(hWnd, 100), WM_LBUTTONDOWN, 0, 0);    // 자식 윈도우에게 메시지 전달
			break;
		}
		return 0;
	case WM_PAINT:
		hdc = BeginPaint(hWnd, &ps);
		TextOut(hdc, 10, 10, str, lstrlen(str));
		EndPaint(hWnd, &ps);
		return 0;
	case WM_LBUTTONDOWN:
		MessageBeep(0);
		return 0;
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProc(hWnd, iMessage, wParam, lParam);
}

// 자식 윈도우 프로시저
LRESULT CALLBACK ChildProc(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam) {
	HDC hdc;
	PAINTSTRUCT ps;
	TCHAR str[] = TEXT("Child Window");

	switch (iMessage) {
	case WM_LBUTTONDOWN:											// 마우스 왼쪽 버튼이 눌렸을 때 발생하는 메시지
		hdc = GetDC(hWnd);
		TextOut(hdc, 100, 100, TEXT("Beautiful Korea"), 15);
		ReleaseDC(hWnd, hdc);
		return 0;
	case WM_DESTROY:												// 창이 닫혀 파괴될 때 발생하는 메시지
		PostQuitMessage(0);											// 메시지 큐에 WM_QUIT을 넣어 메시지 루프 종료
		return 0;
	}
	return DefWindowProc(hWnd, iMessage, wParam, lParam);
}