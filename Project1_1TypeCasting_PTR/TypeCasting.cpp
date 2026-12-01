#include <windows.h>


void DisplayInfo(HWND hWnd, int type, INT_PTR Value) {
    TCHAR Info[128];
    switch (type) {
    case 1:
        wsprintf(Info, TEXT("나이는 %d입니다"), Value);
        break;
    case 2:
        // (TCHAR *)로 Value에 담긴 정수를 다시 문자열 주소(포인터)로 형변환
        wsprintf(Info, TEXT("이름은 %s입니다"), (TCHAR*)Value);
        break;  
    }
    MessageBox(hWnd, Info, TEXT("정보"), MB_OK);
}


int main() {
    // (INT_PTR)로 문자열의 '주소'를 정수형(INT_PTR)으로 캐스팅
    DisplayInfo(NULL, 2, (INT_PTR)TEXT("김철수"));
    return 0;
}