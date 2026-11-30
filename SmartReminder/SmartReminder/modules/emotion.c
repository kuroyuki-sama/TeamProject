#pragma warning(disable:4996)             // VS의 fopen, sscanf 경고 끄기
#include <stdio.h>
#include <stdlib.h>                       // atoi
#include <string.h>                       // strcspn
#include "emotion.h"

#define EMOTION_FILE "emotions.txt"       // 기록을 저장할 파일

// 감정 기록 하나
typedef struct {
    char date[20];                        // 날짜 (예: 2026-11-30)
    int type;                             // 감정 번호 (1 ~ 5)
    char memo[100];                       // 한 줄 메모
} Emotion;

// 좋은 감정(1) → 힘든 감정(5) 순서. 1번부터 쓰려고 0번은 비움
const char* EMOTION_NAMES[] = { "", "기쁨", "평온", "보통", "슬픔", "화남" };

// 한 줄 입력받고 끝의 줄 바꿈('\n') 제거
static void readLine(char* buf, int size) {
    if (fgets(buf, size, stdin) == NULL) buf[0] = '\0';
    buf[strcspn(buf, "\n")] = '\0';
}

// 1. 감정 기록하기: 입력받아 파일 끝에 한 줄 추가
static void addEmotion(void) {
    Emotion e;
    char buf[20];

    printf("날짜 (예: 2026-11-30): ");
    readLine(e.date, sizeof(e.date));

    printf("1.기쁨 2.평온 3.보통 4.슬픔 5.화남\n감정 번호: ");
    readLine(buf, sizeof(buf));
    e.type = atoi(buf);                   // 문자열 → 정수
    if (e.type < 1 || e.type > 5) {       // 잘못된 번호 거르기
        printf("1 ~ 5 중에서 골라 주세요.\n");
        return;
    }

    printf("한 줄 메모: ");
    readLine(e.memo, sizeof(e.memo));

    FILE* fp = fopen(EMOTION_FILE, "a");  // "a" = 기존 내용 뒤에 이어 쓰기
    if (fp == NULL) {
        printf("파일을 열 수 없습니다.\n");
        return;
    }
    fprintf(fp, "%s|%d|%s\n", e.date, e.type, e.memo);   // 날짜|감정번호|메모
    fclose(fp);
    printf("기록했어요.\n");
}

// 2. 기록 보기: 파일을 한 줄씩 읽어 출력
static void showEmotions(void) {
    Emotion e;
    char line[200];
    int count = 0;

    FILE* fp = fopen(EMOTION_FILE, "r");
    if (fp == NULL) {                     // 파일이 없으면 아직 기록이 없는 것
        printf("아직 기록이 없어요.\n");
        return;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        e.memo[0] = '\0';                 // 메모가 비어 있는 줄 대비
        if (sscanf(line, "%19[^|]|%d|%99[^\n]", e.date, &e.type, e.memo) >= 2
            && e.type >= 1 && e.type <= 5) {
            printf("+------------------------------------------\n");
            printf("| %d. [%s]   %s\n", ++count, EMOTION_NAMES[e.type], e.date);   // 감정 태그 + 날짜
            printf("| %s\n", e.memo[0] ? e.memo : "(메모 없음)");                // 메모
            printf("| 기분 ");
            for (int i = 1; i <= 5; i++) {                // 기분 점수: 기쁨 5개 ~ 화남 1개
                printf(i <= 6 - e.type ? "★" : "☆");
            }
            printf("\n");
        }
    }
    fclose(fp);
    if (count > 0) printf("+------------------------------------------\n");
    printf("총 %d개\n", count);
}

// F6 감정 기록 메뉴
void emotionMenu(void) {
    char buf[20];

    while (1) {
        printf("\n===== 감정 기록 =====\n");
        printf("1. 감정 기록하기\n2. 기록 보기\n0. 돌아가기\n선택: ");
        if (fgets(buf, sizeof(buf), stdin) == NULL) return;

        switch (atoi(buf)) {
        case 1: addEmotion(); break;
        case 2: showEmotions(); break;
        case 0: return;                   // 메인 메뉴로 돌아감
        default: printf("0 ~ 2 중에서 골라 주세요.\n");
        }
    }
}