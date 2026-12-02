/*
 * ui.c - 화면을 그리는 도구들의 실제 코드 (선언은 ui.h)
 * 폰트 준비, 글자·박스·버튼 그리기, 시간 글자 만들기
 */
#include "ui.h"
#include <stdio.h>    //snprintf를 사용하기 위해 작성. snprintf: 변수(buf) 안에 글자를 담음

/*
 * ALL_TEXT: 화면에 쓰는 한글 글자를 모아 둔 목록.
 * raylib 은 폰트를 쓰기 전에 "쓸 글자의 모양을 미리 만들어 두는" 방식
 * 한글 전체(11,172자)를 만들면 느리고 무거워서, 실제로 쓰는 글자만 골라 만듦
 * (영어·숫자 같은 ASCII 는 ui_init 에서 자동 포함)
 */
static const char *ALL_TEXT =
    "①②대기측정결과음식을골라주세요삼각김밥피자치킨"
    "인식확률표면온도개수가열시간사진취소확인분초개·°"
    "도시락핫바만두볶음이미지를창에끌어다놓으세요모델파일없음읽을수없어요알수없는측정전분류중음식아닐수있어요불러오기겠글넣님달들레록르른름리목못쓸양예의터테하했가로세로픽셀이상인사진을넣어주세요";

//폰트 파일 경로 (Windows 는 맑은 고딕, 그 외 OS 는 나눔고딕). REG=보통, BOLD=굵게
#ifdef _WIN32
  #define FONT_REG  "C:/Windows/Fonts/malgun.ttf"
  #define FONT_BOLD "C:/Windows/Fonts/malgunbd.ttf"
#else
  #define FONT_REG  "/usr/share/fonts/truetype/nanum/NanumGothic.ttf"
  #define FONT_BOLD "/usr/share/fonts/truetype/nanum/NanumGothicBold.ttf"
#endif

//색 (R, G, B, 투명도).  이름에 C_ 를 붙인 이유: raylib 의 GRAY, PURPLE 과 이름이 겹치지 않게 하기 위해
const Color C_BG     = { 247, 247, 251, 255 };   //창 배경
const Color C_CARD   = { 253, 253, 254, 255 };   //카드(흰 판) 안쪽
const Color C_LINE   = { 200, 202, 232, 255 };   //카드·버튼 테두리
const Color C_HEADER = { 136, 144, 208, 255 };   //헤더, 확인 버튼
const Color C_PANEL  = { 230, 232, 246, 255 };   //사진 자리, 가열 시간 박스
const Color C_PURPLE = { 106, 112, 200, 255 };   //가열 시간 숫자
const Color C_TEXT   = {  26,  26,  34, 255 };   //기본 글자
const Color C_GRAY   = {  88,  88, 104, 255 };   //작은 설명 글자

//폰트 4개 (크기별로 따로 만들어야 글자가 흐려지지 않음)
Font fSmall, fBtn, fMid, fBig;

//폰트 파일 하나를 특정 크기로 만듦. cps = 만들 글자 번호 목록, n = 그 개수
static Font load_font(const char *path, int size, int *cps, int n)
{
    Font f = LoadFontEx(path, size, cps, n);
    SetTextureFilter(f.texture, TEXTURE_FILTER_BILINEAR);   //글자 가장자리를 부드럽게
    return f;
}

void ui_init(void)
{
    //cps: 만들 글자 목록(ASCII + ALL_TEXT).  n = 지금까지 담은 수, m = ALL_TEXT 의 글자 수
    int cps[1024], n = 0, m = 0;
    for (int c = 32; c < 127; c++) cps[n++] = c;
    int *kr = LoadCodepoints(ALL_TEXT, &m);
    for (int i = 0; i < m && n < 1024; i++) cps[n++] = kr[i];
    UnloadCodepoints(kr);

    fSmall = load_font(FONT_REG,  20, cps, n);
    fBtn   = load_font(FONT_BOLD, 24, cps, n);
    fMid   = load_font(FONT_BOLD, 34, cps, n);
    fBig   = load_font(FONT_BOLD, 68, cps, n);
}
//폰트 4개를 메모리에서 반납한다 (프로그램 끝날 때, ui_init 과 짝)
void ui_shutdown(void) 
{
    UnloadFont(fSmall); UnloadFont(fBtn); UnloadFont(fMid); UnloadFont(fBig);
}
//글자 한 줄을 (x, y) 위치에 그린다
void ui_text(Font f, const char *s, float x, float y, float size, Color c)
{
    DrawTextEx(f, s, (Vector2){ x, y }, size, 0, c);
}
//글자를 사각형 r 의 정가운데에 그린다
void ui_text_center(Font f, const char *s, Rectangle r, float size, Color c)
{
    Vector2 t = MeasureTextEx(f, s, size, 0);   //t.x, t.y = 글자가 차지하는 가로, 세로
    ui_text(f, s, r.x + (r.width - t.x) / 2, r.y + (r.height - t.y) / 2, size, c);
}

/*
 * 주의할 점이 DrawRectangleRounded는 반지름이 아니라 비율(0~1)을 받음
 * 비율 = 반지름 * 2 / 짧은 변 길이로 바꿔서 넘기면 반지름 몇 픽셀로 쓸 수 있음
 */
void ui_box(Rectangle r, float radius, Color c)
{
    float shortest = r.width < r.height ? r.width : r.height;
    DrawRectangleRounded(r, radius * 2 / shortest, 24, c);
}

/*
 * 버튼을 '그리면서 동시에 클릭 검사'함. raylib 은 매 프레임 화면을 새로 그리는 방식이라
 * 버튼 객체 없이 이렇게 하는 게 가장 간단함.  사용: if (ui_button(...)) { 클릭됐을 때 할 일 }
 * IsMouseButtonReleased(마우스를 뗀 순간)를 쓰는 이유: 누르고 있는 동안 계속 1 이 나오면 한 번 클릭에 여러 번 실행되기 때문
 */
int ui_button(Rectangle r, const char *label, int primary)
{
    int hover = CheckCollisionPointRec(GetMousePosition(), r);   //마우스가 버튼 위에 있나 확인

    if (primary) {
        ui_box(r, r.height / 2, hover ? (Color){ 120, 128, 198, 255 } : C_HEADER);
        ui_text_center(fBtn, label, r, 24, WHITE);
    } 
    else {
        //테두리색 박스를 먼저 그리고 2픽셀 작은 박스를 덮어서 "테두리"처럼 보이게 함
        ui_box(r, r.height / 2, C_LINE);
        Rectangle in = { r.x + 2, r.y + 2, r.width - 4, r.height - 4 };
        ui_box(in, in.height / 2, hover ? C_PANEL : C_CARD);
        ui_text_center(fBtn, label, r, 24, C_TEXT);
    }

    return hover && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}

void ui_time_text(char *buf, int size, int sec)
{
    if (sec / 60 && sec % 60) snprintf(buf, size, "%d분 %d초", sec / 60, sec % 60);
    else if (sec / 60)        snprintf(buf, size, "%d분", sec / 60);
    else                      snprintf(buf, size, "%d초", sec);
}
