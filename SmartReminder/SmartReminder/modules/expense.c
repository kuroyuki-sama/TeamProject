#pragma warning(disable:4996)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "expense.h"

#define MAX 100
#define EXPENSE_FILE "data/expenses.txt"

typedef struct {
    char date[20];
    char category[30];
    char memo[50];
    int money;
} Expense;

typedef struct {
    char name[30];
    int day;
    int money;
} Regular;

static Expense expenses[MAX];
static Regular regulars[MAX];
static int count = 0;
static int rcount = 0;
static int budget = 0;

static void clearBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// -------------------------------------------------------------
// 파일 저장 및 불러오기
// -------------------------------------------------------------
static void saveData(void) {
    FILE* fp = fopen(EXPENSE_FILE, "w");
    if (fp == NULL) {
        printf("데이터 저장 실패! (data 폴더를 확인하세요)\n");
        return;
    }

    fprintf(fp, "BUDGET %d\n", budget);

    fprintf(fp, "REGULAR_COUNT %d\n", rcount);
    for (int i = 0; i < rcount; i++) {
        fprintf(fp, "%s|%d|%d\n", regulars[i].name, regulars[i].day, regulars[i].money);
    }

    fprintf(fp, "EXPENSE_COUNT %d\n", count);
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s|%s|%d|%s\n", expenses[i].date, expenses[i].category, expenses[i].money, expenses[i].memo);
    }

    fclose(fp);
}

static void loadData(void) {
    FILE* fp = fopen(EXPENSE_FILE, "r");
    if (fp == NULL) return;

    char tag[30];
    if (fscanf(fp, "%s %d", tag, &budget) != 2) budget = 0;

    if (fscanf(fp, "%s %d", tag, &rcount) == 2) {
        for (int i = 0; i < rcount; i++) {
            fscanf(fp, " %29[^|]|%d|%d", regulars[i].name, &regulars[i].day, &regulars[i].money);
        }
    }

    if (fscanf(fp, "%s %d", tag, &count) == 2) {
        for (int i = 0; i < count; i++) {
            fscanf(fp, " %19[^|]|%29[^|]|%d|%49[^\n]",
                expenses[i].date, expenses[i].category, &expenses[i].money, expenses[i].memo);
        }
    }

    fclose(fp);
}

// -------------------------------------------------------------
// 소비 관리 기능 함수들
// -------------------------------------------------------------

// 1. 월간 예산 설정
static void setBudget(void) {
    printf("월간 예산 입력: ");
    if (scanf("%d", &budget) != 1) {
        clearBuffer();
        printf("숫자로 입력해 주세요.\n");
        return;
    }
    clearBuffer();

    if (budget <= 0) {
        budget = 0;
        printf("잘못된 금액입니다.\n");
        return;
    }

    saveData();
    printf("예산 설정 완료!\n");
}

// 2. 정기 지출 등록
static void addRegular(void) {
    if (rcount >= MAX) {
        printf("더 이상 등록할 수 없습니다.\n");
        return;
    }

    printf("지출 항목: ");
    scanf("%29s", regulars[rcount].name);
    clearBuffer();

    printf("매월 지출일 (1~31): ");
    if (scanf("%d", &regulars[rcount].day) != 1) {
        clearBuffer();
        printf("잘못된 입력입니다.\n");
        return;
    }

    printf("지출 금액: ");
    if (scanf("%d", &regulars[rcount].money) != 1) {
        clearBuffer();
        printf("잘못된 입력입니다.\n");
        return;
    }
    clearBuffer();

    if (regulars[rcount].day < 1 || regulars[rcount].day > 31 || regulars[rcount].money <= 0) {
        printf("잘못된 입력입니다.\n");
        return;
    }

    rcount++;
    saveData();
    printf("정기 지출 등록 완료!\n");
}

// 3. 정기 지출 조회
static void showRegular(void) {
    if (rcount == 0) {
        printf("등록된 정기 지출이 없습니다.\n");
        return;
    }

    printf("\n--- 정기 지출 목록 ---\n");
    for (int i = 0; i < rcount; i++) {
        printf("%d. %s / 매월 %d일 / %d원\n",
            i + 1,
            regulars[i].name,
            regulars[i].day,
            regulars[i].money);
    }
}

// [신규 추가] 4. 정기 지출 삭제
static void deleteRegular(void) {
    if (rcount == 0) {
        printf("삭제할 정기 지출이 없습니다.\n");
        return;
    }

    showRegular(); // 목록 먼저 보여주기

    int index;
    printf("삭제할 번호 입력 (1 ~ %d, 취소: 0): ", rcount);
    if (scanf("%d", &index) != 1) {
        clearBuffer();
        printf("숫자로 입력해 주세요.\n");
        return;
    }
    clearBuffer();

    if (index == 0) return; // 취소
    if (index < 1 || index > rcount) {
        printf("잘못된 번호입니다.\n");
        return;
    }

    // 뒤의 항목들을 한 칸씩 앞으로 당기기
    for (int i = index - 1; i < rcount - 1; i++) {
        regulars[i] = regulars[i + 1];
    }

    rcount--;
    saveData(); // 변경 사항 저장
    printf("정기 지출이 삭제되었습니다.\n");
}

// 5. 소비 내역 입력
static void addExpense(void) {
    if (count >= MAX) {
        printf("더 이상 입력할 수 없습니다.\n");
        return;
    }

    printf("날짜 (예: 2026-11-30): ");
    scanf("%19s", expenses[count].date);
    clearBuffer();

    printf("소비 항목 (예: 식비): ");
    scanf("%29s", expenses[count].category);
    clearBuffer();

    printf("소비 금액: ");
    if (scanf("%d", &expenses[count].money) != 1) {
        clearBuffer();
        printf("잘못된 금액입니다.\n");
        return;
    }
    clearBuffer();

    if (expenses[count].money <= 0) {
        printf("잘못된 금액입니다.\n");
        return;
    }

    printf("소비 내용: ");
    scanf("%49[^\n]", expenses[count].memo);
    clearBuffer();

    count++;
    saveData();
    printf("소비 내역 저장 완료!\n");
}

// 6. 소비 내역 조회 및 예산 확인
static void showExpense(void) {
    if (count == 0) {
        printf("기록된 소비 내역이 없습니다.\n");
        printf("월간 예산: %d원\n", budget);
        return;
    }

    int total = 0;
    printf("\n--- 소비 내역 목록 ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s / %s / %d원 / %s\n",
            i + 1,
            expenses[i].date,
            expenses[i].category,
            expenses[i].money,
            expenses[i].memo);

        total += expenses[i].money;
    }

    printf("\n========================\n");
    printf("총 소비 금액: %d원\n", total);
    printf("월간 예산:    %d원\n", budget);
    printf("남은 예산:    %d원\n", budget - total);
    printf("========================\n");
}

// [신규 추가] 7. 소비 내역 삭제
static void deleteExpense(void) {
    if (count == 0) {
        printf("삭제할 소비 내역이 없습니다.\n");
        return;
    }

    showExpense(); // 목록 먼저 보여주기

    int index;
    printf("삭제할 번호 입력 (1 ~ %d, 취소: 0): ", count);
    if (scanf("%d", &index) != 1) {
        clearBuffer();
        printf("숫자로 입력해 주세요.\n");
        return;
    }
    clearBuffer();

    if (index == 0) return; // 취소
    if (index < 1 || index > count) {
        printf("잘못된 번호입니다.\n");
        return;
    }

    // 뒤의 항목들을 한 칸씩 앞으로 당기기
    for (int i = index - 1; i < count - 1; i++) {
        expenses[i] = expenses[i + 1];
    }

    count--;
    saveData(); // 변경 사항 저장
    printf("소비 내역이 삭제되었습니다.\n");
}

// 메뉴 진입 함수
void expense_menu(void) {
    int menu;

    loadData();

    while (1) {
        printf("\n===== 소비 관리 =====\n");
        printf("1. 월간 예산 설정\n");
        printf("2. 정기 지출 등록\n");
        printf("3. 정기 지출 조회\n");
        printf("4. 정기 지출 삭제\n"); // 추가됨
        printf("5. 소비 내역 입력\n");
        printf("6. 소비 내역 조회\n");
        printf("7. 소비 내역 삭제\n"); // 추가됨
        printf("0. 돌아가기\n");
        printf("선택: ");

        if (scanf("%d", &menu) != 1) {
            clearBuffer();
            printf("숫자로 입력해 주세요.\n");
            continue;
        }
        clearBuffer();

        switch (menu) {
        case 1: setBudget(); break;
        case 2: addRegular(); break;
        case 3: showRegular(); break;
        case 4: deleteRegular(); break; // 추가됨
        case 5: addExpense(); break;
        case 6: showExpense(); break;
        case 7: deleteExpense(); break; // 추가됨
        case 0: return;
        default: printf("잘못된 선택입니다.\n");
        }
    }
}