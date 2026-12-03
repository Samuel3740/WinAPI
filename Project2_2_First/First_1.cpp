#include <windows.h>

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
	WndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
	WndClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	WndClass.lpszMenuName = NULL;
	WndClass.lpszClassName = lpszClass;
	RegisterClass(&WndClass);

	// 2. 자식 윈도우 클래스 등록 (배경색과 프로시저만 다르게 설정)
	WndClass.lpfnWndProc = ChildProc;
	WndClass.hbrBackground = (HBRUSH)GetStockObject(LTGRAY_BRUSH);
	WndClass.lpszClassName = lpszChildClass;
	RegisterClass(&WndClass);

	// 3. 부모 윈도우 생성
	hWnd = CreateWindow(lpszClass, lpszWindow, WS_OVERLAPPEDWINDOW,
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
	TCHAR str[] = TEXT("Parent Window Plant");	  // 화면에 출력할 문자열

	switch (iMessage) {
	case WM_CREATE:
		// 부모가 생성될 때 자식 윈도우 생성
		CreateWindow(
			lpszChildClass,                   // 자식 클래스 이름
			NULL,                             // 타이틀바 없음
			WS_CHILD | WS_VISIBLE | WS_BORDER,// 자식 스타일 필수
			//TEXT("Child Title"),                 // 1. NULL 대신 타이틀바에 표시할 제목 입력
			//WS_CHILD | WS_VISIBLE | WS_CAPTION,  // 2. WS_CAPTION 추가 (타이틀바 + 테두리 포함)
			50, 50, 250, 150,                 // 부모 클라이언트 영역 기준 좌표/크기
			hWnd,                             // 부모 윈도우 핸들 전달
			(HMENU)100,                       // 자식 윈도우 고유 ID
			g_hInst,
			NULL
		);
		return 0;
	case WM_PAINT:
		hdc = BeginPaint(hWnd, &ps);
		TextOut(hdc, 10, 10, str, lstrlen(str));
		EndPaint(hWnd, &ps);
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
	case WM_PAINT:
		hdc = BeginPaint(hWnd, &ps);
		TextOut(hdc, 10, 10, str, lstrlen(str));
		EndPaint(hWnd, &ps);
		return 0;
	}
	return DefWindowProc(hWnd, iMessage, wParam, lParam);
}