#include <stdio.h>
#include <conio.h>
#include <stdlib.h>

int main() {
	// clrscr(); // Turbo C 전용 비표준 함수로 MSVC <conio.h>에 미존재
	system("cls");

	// getch();  // 비표준 이름(deprecated) -> SDL 검사 환경에서 C4996 오류
	getch();    // ISO 규칙에 따라 컴파일러 확장 함수는 '_' 접두어 사용
}