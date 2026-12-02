# 전자레인지 시간 세터 (UI + 음식 분류 연결)
# 필요: gcc, make, raylib (Windows 는 w64devkit 의 raylib 설치본 기준)
CC      ?= gcc
CFLAGS   = -std=c11 -O2 -Wall -Iinclude -Isrc
FCV_SRC  = $(wildcard foodcv/src/*.c)
APP_SRC  = $(wildcard src/*.c)

ifeq ($(OS),Windows_NT)
  LIBS = -lraylib -lopengl32 -lgdi32 -lwinmm -lm
  EXE  = microwave.exe
else
  LIBS = -lraylib -lm -lpthread -ldl -lGL
  EXE  = microwave
endif

$(EXE): $(APP_SRC) $(FCV_SRC)
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)
