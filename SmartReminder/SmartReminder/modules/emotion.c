#pragma warning(disable:4996)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "emotion.h"

// [수정 1] data/ 폴더 경로 지정
#define EMOTION_FILE "data/emotions.txt"

typedef struct {
    char date[20];
    int type;
    char memo[100];
} Emotion;

const char* EMOTION_NAMES[] = { "", "기쁨", "평온", "보통", "슬픔", "화남" };

static void readLine(char* buf, int size) {
    if (fgets(buf, size, stdin) == NULL) buf[0] = '\0';
    buf[strcspn(buf, "\n")] = '\0';
}

static void addEmotion(void) {
    Emotion e;
    char buf[20];

    printf("날짜 (예: 2026-11-30): ");
    readLine(e.date, sizeof(e.date));

    printf("1.기쁨 2.평온 3.보통 4.슬픔 5.화남\n감정 번호: ");
    readLine(buf, sizeof(buf));
    e.type = atoi(buf);
    if (e.type < 1 || e.type > 5) {
        printf("1 ~ 5 중에서 골라 주세요.\n");
        return;
    }

    printf("한 줄 메모: ");
    readLine(e.memo, sizeof(e.memo));

    FILE* fp = fopen(EMOTION_FILE, "a");
    if (fp == NULL) {
        printf("파일을 열 수 없습니다. (data 폴더가 존재하는지 확인하세요)\n");
        return;
    }
    fprintf(fp, "%s|%d|%s\n", e.date, e.type, e.memo);
    fclose(fp);
    printf("기록했어요.\n");
}

static void showEmotions(void) {
    Emotion e;
    char line[200];
    int count = 0;

    FILE* fp = fopen(EMOTION_FILE, "r");
    if (fp == NULL) {
        printf("아직 기록이 없어요.\n");
        return;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        e.memo[0] = '\0';
        if (sscanf(line, "%19[^|]|%d|%99[^\n]", e.date, &e.type, e.memo) >= 2
            && e.type >= 1 && e.type <= 5) {
            printf("+------------------------------------------\n");
            printf("| %d. [%s]   %s\n", ++count, EMOTION_NAMES[e.type], e.date);
            printf("| %s\n", e.memo[0] ? e.memo : "(메모 없음)");
            printf("| 기분 ");
            for (int i = 1; i <= 5; i++) {
                printf(i <= 6 - e.type ? "★" : "☆");
            }
            printf("\n");
        }
    }
    fclose(fp);
    if (count > 0) printf("+------------------------------------------\n");
    printf("총 %d개\n", count);
}

// [수정 2] 함수명을 emotion_menu 로 변경
void emotion_menu(void) {
    char buf[20];

    while (1) {
        printf("\n===== 감정 기록 =====\n");
        printf("1. 감정 기록하기\n2. 기록 보기\n0. 돌아가기\n선택: ");
        if (fgets(buf, sizeof(buf), stdin) == NULL) return;

        switch (atoi(buf)) {
        case 1: addEmotion(); break;
        case 2: showEmotions(); break;
        case 0: return;
        default: printf("0 ~ 2 중에서 골라 주세요.\n");
        }
    }
}