/*
 * food.h - 음식 데이터의 목록(선언). 실제 값은 food.c 에 있음
 * 이 파일을 #include 하면 Food 구조체와 foods 표를 쓸 수 있음
 */
#ifndef FOOD_H      //같은 헤더가 두 번 읽혀서 오류 나는 것을 막는 관례 (#endif 까지)
#define FOOD_H

//음식 하나의 정보를 한 덩어리로 묶은 구조체
typedef struct {
    const char *name;   //음식 이름 
    int conf;           //인식 확률 (%)
    int temp;           //표면 온도 (섭씨 °C)
    int count;          //음식 개수
    int sec;            //가열 시간 (초)
} Food;

#define FOOD_COUNT 7                  //음식 종류 수. 친구 모델(foodcv)의 클래스 순서·이름과 똑같아야 함

//extern: foods 는 다른 파일(food.c)에 있다는 뜻. 여기서는 존재만 알려 줌
extern const Food foods[FOOD_COUNT];
//모델 안에 적힌 영문 이름. foods 와 같은 순서. 시작할 때 모델의 이름과 대조하는 데 쓴다
extern const char *const food_ids[FOOD_COUNT];

#endif
