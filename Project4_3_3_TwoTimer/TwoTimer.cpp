#include <windows.h> // Win32 API 기본 헤더 파일


LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);	// 윈도우 프로시저 함수 전방 선언 (윈도우로 들어오는 메시지를 처리)
HINSTANCE g_hInst;										// 현재 프로그램의 인스턴스 핸들을 전역으로 보관
LPCTSTR lpszClass = TEXT("TwoTimer");						// 윈도우 클래스 이름 및 창 제목으로 사용할 문자열


// Win32 GUI 프로그램의 진입점 함수 (SAL 주석 _In_, _In_opt_ 포함)
// hInstance     : 현재 실행 중인 프로그램 인스턴스 핸들
// hPrevInstance : 이전 인스턴스 핸들 (호환성용, 항상 NULL)
// lpszCmdParam  : 실행 시 전달된 명령줄 인수 문자열
// nCmdShow      : 윈도우 화면 표시 방식 (일반, 최대화, 최소화 등)
int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpszCmdParam, _In_ int nCmdShow) {
	HWND hWnd;        // 생성될 윈도우의 핸들
	MSG Message;      // 메시지 큐에서 꺼낸 메시지를 담을 구조체
	WNDCLASS WndClass;// 윈도우 클래스 속성을 정의할 구조체
	g_hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장


	// 윈도우 클래스 구조체 초기화
	WndClass.style = CS_HREDRAW | CS_VREDRAW;						// 가로/세로 크기 변경 시 창 전체 다시 그리기
	WndClass.lpfnWndProc = WndProc;								    // 메시지를 처리할 윈도우 프로시저 함수 지정
	WndClass.cbClsExtra = 0;										// 클래스 추가 메모리 크기 (사용 안 함)
	WndClass.cbWndExtra = 0;										// 윈도우 추가 메모리 크기 (사용 안 함)
	WndClass.hInstance = hInstance;							        // 이 클래스를 등록하는 인스턴스 핸들
	WndClass.hIcon = LoadIcon(NULL, IDI_APPLICATION);	            // 프로그램 아이콘 (기본 아이콘)
	WndClass.hCursor = LoadCursor(NULL, IDC_ARROW);				    // 마우스 커서 (기본 화살표)
	WndClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);	// 배경 브러시 (흰색)
	WndClass.lpszMenuName = NULL;									// 메뉴 리소스 이름 (메뉴 없음)
	WndClass.lpszClassName = lpszClass;								// 윈도우 클래스 이름 지정
	RegisterClass(&WndClass);										// 운영체제에 윈도우 클래스 등록


	// 등록한 클래스를 바탕으로 실제 윈도우 생성
	hWnd = CreateWindow(
		lpszClass,													// 등록된 윈도우 클래스 이름
		lpszClass,													// 타이틀 바에 표시될 창 제목
		WS_OVERLAPPEDWINDOW,										// 기본 창 스타일 (제목 표시줄, 테두리, 최대/최소화/닫기 버튼 포함)
		CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, // 위치(x, y) 및 크기(너비, 높이) 기본값
		NULL,														// 부모 윈도우 핸들 (없음)
		(HMENU)NULL,												// 메뉴 핸들 (없음)
		hInstance,													// 프로그램 인스턴스 핸들
		NULL);														// 추가 생성 매개변수 (없음)
	ShowWindow(hWnd, nCmdShow);										// 생성한 윈도우를 화면에 표시


	// 메시지 루프: WM_QUIT 메시지가 들어올 때까지 반복
	while (GetMessage(&Message, NULL, 0, 0)) {
		TranslateMessage(&Message);									// 키보드 입력 메시지를 문자 메시지(WM_CHAR)로 변환
		DispatchMessage(&Message);									// 메시지를 해당 윈도우의 WndProc으로 전달
	}

	return (int)Message.wParam;
}


// 윈도우 프로시저: 운영체제가 전달한 메시지를 종류별로 처리하는 콜백 함수
LRESULT CALLBACK WndProc(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam) {
	HDC hdc;														// 화면 출력에 사용할 디바이스 컨텍스트(DC) 핸들
	PAINTSTRUCT ps;													// 그리기 영역 정보를 담는 구조체
	SYSTEMTIME st;													// 현재 시스템 시간 정보를 담는 구조체
	static TCHAR sTime[128];											// 출력할 문자열을 담을 버퍼 (정적 메모리로 선언하여 함수 호출 간 유지)
	static RECT rt = { 100, 100, 400, 120 };						// 문자열 출력 영역을 정의하는 사각형 구조체 (정적 메모리로 선언하여 함수 호출 간 유지)
	static int count = 0;
	static TCHAR sCount[64] = TEXT("Counter: 0");
	static RECT rtCount = { 100, 130, 400, 150 };

	switch (iMessage) {
	case WM_CREATE:
		SetTimer(hWnd, 1, 1000, NULL);								// 1초(1000ms)마다 WM_TIMER 메시지를 발생시키는 타이머 설정
		SetTimer(hWnd, 2, 2000, NULL);								// 2초(2000ms)마다 WM_TIMER 메시지를 발생시키는 타이머 설정
		SendMessage(hWnd, WM_TIMER, 1, 0);							// 타이머 1에 대한 WM_TIMER 메시지를 강제로 발생시켜 초기 문자열 출력
		return 0;
	case WM_TIMER:
		switch (wParam) {
		case 1:
			GetLocalTime(&st);
			wsprintf(sTime, TEXT("Current Time: %02d:%02d:%02d"), st.wHour, st.wMinute, st.wSecond);
			InvalidateRect(hWnd, &rt, TRUE);					// 지정된 영역을 다시 그리도록 요청
			break;
		case 2:
			count++;
			wsprintf(sCount, TEXT("Counter: %d"), count);
			InvalidateRect(hWnd, &rtCount, TRUE);
			MessageBeep(0);
			break;
		}
		return 0;
	case WM_PAINT:													// 창 화면을 다시 그려야 할 때 발생하는 메시지
		hdc = BeginPaint(hWnd, &ps);								// 그리기 시작 및 DC 핸들 획득
		TextOut(hdc, 100, 100, sTime, lstrlen(sTime));				// 좌표 (100, 100) 위치에 문자열 출력
		TextOut(hdc, 100, 130, sCount, lstrlen(sCount));			// 좌표 (100, 130) 위치에 문자열 출력
		EndPaint(hWnd, &ps);										// 그리기 종료 및 DC 해제
		return 0;
	case WM_DESTROY:												// 창이 닫혀 파괴될 때 발생하는 메시지
		KillTimer(hWnd, 1);											// 타이머 1 해제
		KillTimer(hWnd, 2);											// 타이머 2 해제
		PostQuitMessage(0);											// 메시지 큐에 WM_QUIT을 넣어 메시지 루프 종료
		return 0;
	}

	return DefWindowProc(hWnd, iMessage, wParam, lParam);
}