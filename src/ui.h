/*
 * ui.h - 화면을 그리는 도구들(색, 폰트, 글자, 박스, 버튼)의 "목록"(선언)
 * 실제 코드는 ui.c 에 있다. 함수 이름 앞에 ui_ 를 붙인 이유: C 는 모든 파일의 함수 이름이 하나로 합쳐져서, 앞으로 결합할 코드와 이름이 겹치면 오류가 남
 */
#ifndef UI_H
#define UI_H

#include "raylib.h"   //Color, Font, Rectangle 타입을 쓰기 위해

//색: PPT 시안의 색.  정의는 ui.c, 여기서는 '다른 파일에 있다(extern)'고만 알림
extern const Color C_BG, C_CARD, C_LINE, C_HEADER, C_PANEL, C_PURPLE, C_TEXT, C_GRAY;

//폰트 4개: fSmall=작은 설명(20)  fBtn=버튼·헤더(24)  fMid=인식 결과·온도(34)  fBig=가열 시간(68)
extern Font fSmall, fBtn, fMid, fBig;

void ui_init(void);       //폰트 만들기. InitWindow() 로 창을 연 뒤에 한 번 부름
void ui_shutdown(void);   //폰트 반납. 프로그램 끝날 때 한 번

//글자 한 줄을 (x, y) 왼쪽 위 기준으로 그린다
void ui_text(Font f, const char *s, float x, float y, float size, Color c);

//글자를 사각형 r 의 정가운데에 그린다
void ui_text_center(Font f, const char *s, Rectangle r, float size, Color c);

//모서리가 둥근 사각형 (radius = 반지름 픽셀)
void ui_box(Rectangle r, float radius, Color c);

//버튼을 그리고, 이번 프레임에 클릭이 끝났으면 1 을 돌려준다. primary=1 이면 보라색 버튼
int ui_button(Rectangle r, const char *label, int primary);

//초를 "2분 10초" 같은 글자로 바꿔 buf 에 넣는다
void ui_time_text(char *buf, int size, int sec);

#endif
