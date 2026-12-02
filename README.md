# 전자레인지 시간 세터 (역할3: UI + 음식 분류 연결)

- `src/` : 내 UI (main.c, ui.c/h, food.c/h)
- `foodcv/src/`, `include/foodcv.h` : 역할1 친구 코드(https://github.com/blackweej/microstoveA). 수정하지 말고 그대로 둔다
- 실행 폴더에 `model.fcv`(친구가 학습해서 주는 파일)를 둔다
- 빌드: `make` (gcc, make, raylib 필요)
- 사용: 실행한 뒤 음식 사진(가로·세로 96px 이상)을 창에 끌어다 놓는다

아직 연결 안 된 곳: 표면 온도·개수(아두이노/면적 측정), 가열 시간 계산식(지금은 food.c의 예시 값), 확인 버튼의 모터 동작.

## Visual Studio Community 에서 빌드할 때
1. "빈 프로젝트(C++)" 로 만들고, `src/*.c` 와 `foodcv/src/*.c` 를 모두 추가한다 (`foodcv/tests` 는 넣지 않는다). 파일이 .c 이므로 C 로 컴파일된다.
2. 속성 > C/C++ > 일반 > 추가 포함 디렉터리: `include;src`
3. 속성 > C/C++ > 언어 > C 표준: ISO C11 (/std:c11). 명령줄에 `/utf-8` 추가 (한글 깨짐 방지)
4. 전처리기 정의에 `_CRT_SECURE_NO_WARNINGS` 추가 (fopen 경고 방지)
5. 플랫폼은 x64. raylib 은 NuGet(raylib) 또는 vcpkg 로 설치. 링커 입력에 `winmm.lib gdi32.lib user32.lib shell32.lib opengl32.lib`
6. 디버그 > 작업 디렉터리를 `microwave` 폴더(model.fcv 가 있는 곳)로 지정
