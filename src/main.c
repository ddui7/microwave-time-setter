/*
 * 파일 구성:
 *   main.c : 프로그램 시작점. 화면 2개(이미지 넣기 / 측정 결과), 버튼 클릭 처리
 *   ui.c/.h   : UI 도구(폰트, 글자, 박스, 버튼)
 *   food.c/.h : 음식 데이터(이름·임시 가열시간)
 *   ../foodcv/src, ../include/foodcv.h : 역할1 친구의 음식 분류 라이브러리(그대로 복사, 수정 안 함)
 *
 * 실행 흐름: 창 열기 -> ui_init() -> 모델 읽기 -> while 루프(상태에 맞는 화면을 1초에 60번 그림)
 *   이미지 파일을 창에 끌어다 놓으면 분류(classify)해서 결과 화면으로 넘어간다.
 */
#include "raylib.h"
#include "food.h"
#include "ui.h"
#include "foodcv.h"
#include <stdio.h>
#include <string.h>

#define MODEL_PATH "model.fcv"   //역할1 친구가 주는 학습된 모델 파일. 실행하는 폴더에 둔다

//분류에 쓸 정사각형 한 변. 모델 규칙: 96 의 배수여야 한다 (짧은 변 이하에서 가장 큰 96 의 배수). 96 보다 작은 사진이면 0
static int crop_side(int w, int h)
{
    int s = w < h ? w : h;
    return s / 96 * 96;
}

//이미지 한 장을 분류한다. 성공하면 0, 실패하면 1.  결과: *cls = 음식 번호, *prob = 확률(%), *rejected = 1 이면 "음식 아님/모름"
static int classify_image(const Image *img, int *cls, int *prob, int *rejected)
{
    int side = crop_side(img->width, img->height);   //가운데를 정사각형으로 자름
    if (side == 0) return 2;
    int roi[4] = { (img->width - side) / 2, (img->height - side) / 2, side, side };
    fcv_result r;
    if (fcv_classify((const uint8_t *)img->data, img->width, img->height, img->width * 3,
                     FCV_PIX_RGB24, roi, NULL, 0, &r) != FCV_OK)
        return 1;
    *cls = r.class_id;
    *prob = (int)(r.prob * 100.0f + 0.5f);
    *rejected = r.rejected;
    return 0;
}

int main(void)
{
    InitWindow(960, 610, "전자레인지 시간 세터");   //가로 960 x 세로 610
    SetTargetFPS(60);
    ui_init();                                      //폰트는 창을 연 뒤에 만듦

    //모델 읽기. 실패해도 창은 열고, 화면에 이유를 보여 준다
    const char *err = NULL;
    if (fcv_init(MODEL_PATH) != FCV_OK) {
        err = "모델 파일(model.fcv)을 읽을 수 없어요";
    } else if (fcv_num_classes() != FOOD_COUNT) {
        err = "모델과 음식 목록의 개수가 달라요";
    } else {
        for (int i = 0; i < FOOD_COUNT; i++) {   //이름이 하나라도 다르면 엉뚱한 음식으로 보이므로 막는다
            const char *n = fcv_class_name(i);
            if (!n || strcmp(n, food_ids[i]) != 0) { err = "모델과 음식 이름이 달라요"; break; }
        }
    }

    //상태 변수: 화면이 바뀌는 모든 일은 이 값들에 의해 결정
    int screen = 0;      //0 = 이미지 넣기, 1 = 측정 결과
    int sel = 0;         //분류된 음식 번호 (foods 표의 몇 번째)
    int conf = 0;        //인식 확률(%)
    int unknown = 0;     //1 이면 모델이 "모르겠다"고 한 경우
    int sec = 0;         //결과 화면에서 +/- 로 조정 중인 가열 시간(초)
    const char *msg = NULL;   //대기 화면에 띄울 안내(실패 이유)
    Texture2D tex = { 0 };    //화면에 보여 줄 음식 사진
    int has_tex = 0;

    while (!WindowShouldClose()) {
        if (IsFileDropped() && !err) {   //이미지를 창에 놓았을 때
            FilePathList files = LoadDroppedFiles();
            Image img = LoadImage(files.paths[0]);
            if (img.data == NULL) {
                msg = "이미지를 읽을 수 없어요";
            } else {
                ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8);   //모델이 받는 RGB 3바이트 형식
                int cls, prob, rej;
                if (classify_image(&img, &cls, &prob, &rej) != 0) {
                    msg = "분류하지 못했어요. 가로·세로 96픽셀 이상인 사진을 넣어 주세요";
                } else {
                    if (has_tex) UnloadTexture(tex);
                    tex = LoadTextureFromImage(img);
                    SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
                    has_tex = 1;
                    sel = cls; conf = prob; unknown = rej;
                    sec = foods[cls].sec;
                    msg = NULL;
                    screen = 1;
                }
                UnloadImage(img);
            }
            UnloadDroppedFiles(files);
        } else if (IsFileDropped()) {
            UnloadDroppedFiles(LoadDroppedFiles());   //모델이 없으면 놓은 파일은 버림
        }

        BeginDrawing();
        ClearBackground(C_BG);

        Rectangle card = { 32, 24, 896, 533 };
        ui_box(card, 22, C_LINE);
        ui_box((Rectangle){ card.x + 2, card.y + 2, card.width - 4, card.height - 4 }, 20, C_CARD);
        ui_box((Rectangle){ card.x, card.y, card.width, 60 }, 22, C_HEADER);   //헤더
        DrawRectangle(32, 54, 896, 30, C_HEADER);   //헤더 아래 모서리를 직사각형으로 덮어 평평하게 함
        ui_text(fBtn, screen == 0 ? "① 대기" : "② 측정 결과", 57, 40, 24, WHITE);

        Rectangle photo = { 64, 116, 272, 272 };    //음식 사진 자리
        ui_box(photo, 14, C_PANEL);
        if (has_tex) {   //사진을 가운데 정사각형만 잘라서 보여 줌 (분류에 쓴 영역과 같다)
            int side = crop_side(tex.width, tex.height);
            Rectangle src = { (tex.width - side) / 2.0f, (tex.height - side) / 2.0f, (float)side, (float)side };
            DrawTexturePro(tex, src, photo, (Vector2){ 0, 0 }, 0, WHITE);
        } else {
            ui_text_center(fSmall, "음식 사진", photo, 20, C_GRAY);
        }

        float rx = 368;   //오른쪽 열 시작 x
        float by = 466;   //버튼 줄 y

        if (screen == 0) {   //화면 0: 이미지 넣기
            ui_text(fMid, "이미지를 창에 끌어다 놓으세요", rx, 130, 34, C_TEXT);
            if (err)      ui_text(fSmall, err, rx, 190, 20, C_GRAY);
            else if (msg) ui_text(fSmall, msg, rx, 190, 20, C_GRAY);
        } else {   //화면 1: 측정 결과
            char buf[64];
            const Food *f = &foods[sel];

            ui_text(fSmall, "인식 결과", rx, 116, 20, C_GRAY);
            if (unknown) snprintf(buf, sizeof buf, "알 수 없는 음식");
            else         snprintf(buf, sizeof buf, "%s · 확률 %d%%", f->name, conf);
            ui_text(fMid, buf, rx, 140, 34, C_TEXT);
            if (unknown) ui_text(fSmall, "음식이 아닐 수 있어요", rx, 182, 20, C_GRAY);

            ui_text(fSmall, "표면 온도", rx, 202, 20, C_GRAY);
            ui_text(fSmall, "개수", rx + 137, 202, 20, C_GRAY);
            ui_text(fMid, "측정 전", rx, 226, 34, C_GRAY);       //아두이노 연결 후 실제 온도로 교체
            ui_text(fMid, "측정 전", rx + 137, 226, 34, C_GRAY); //면적 측정 연결 후 실제 개수로 교체

            ui_box((Rectangle){ rx, 290, 526, 136 }, 18, C_PANEL);
            ui_text(fSmall, "가열 시간", rx + 20, 306, 20, C_GRAY);
            ui_time_text(buf, sizeof buf, sec);
            ui_text(fBig, buf, rx + 20, 330, 68, C_PURPLE);

            if (ui_button((Rectangle){  62, by, 135, 58 }, "- 10초", 0) && sec > 10)  sec -= 10;
            if (ui_button((Rectangle){ 211, by, 135, 58 }, "+ 10초", 0) && sec < 900) sec += 10;
            if (ui_button((Rectangle){ 360, by, 106, 58 }, "취소", 0)) screen = 0;
            if (ui_button((Rectangle){ 481, by, 122, 58 }, "확인", 1)) screen = 0;   //여기에 모터 동작 연결(아두이노 코드 호출)
        }

        EndDrawing();
    }

    if (has_tex) UnloadTexture(tex);
    fcv_free();
    ui_shutdown();
    CloseWindow();
    return 0;
}
