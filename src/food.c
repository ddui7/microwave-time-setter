/*
 * food.c - 음식 데이터(임시)
 * 순서와 이름은 친구 모델의 클래스 목록(A_PART_SPEC.md 7.3)과 똑같아야 한다. 시작할 때 main.c 가 대조한다.
 * { 이름, 확률%, 온도, 개수, 가열시간(초) }
 * 확률은 모델이 채우고, 온도는 아두이노(역할2)가 채울 자리, 개수는 면적 측정 연결 전이라 0.
 * 가열시간은 "예시" 값이다. 진짜 계산식이 생기면 교체한다.
 */
#include "food.h"

const Food foods[FOOD_COUNT] = {
    { "삼각김밥", 0, 0, 0,  45 },
    { "도시락",   0, 0, 0, 150 },
    { "핫바",     0, 0, 0,  40 },
    { "치킨",     0, 0, 0, 120 },
    { "피자",     0, 0, 0,  90 },
    { "만두",     0, 0, 0, 100 },
    { "볶음밥",   0, 0, 0, 120 },
};

const char *const food_ids[FOOD_COUNT] = {
    "samgak_gimbap", "dosirak", "hotbar", "chicken", "pizza", "dumpling", "fried_rice",
};
