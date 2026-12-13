#pragma warning(disable:4996)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "reminder.h"

#define MAX_REMINDERS 100
#define REMINDER_FILE "data/reminders.txt"

// 일정 구조체
typedef struct {
    int id;               // 고유 번호
    char title[50];       // 일정 제목
    int year;             // 마감 연도 (예: 2026)
    int month;            // 마감 월 (예: 12)
    int day;              // 마감 일 (예: 25)
    int stars;            // 중요도 (1~5 별점)
    int is_completed;     // 완료 여부 (0: 미완료, 1: 완료)

    // 연산용 필드
    int days_left;        // 남은 D-Day
    int total_score;      // 계산된 최종 우선순위 점수
} Reminder;

static Reminder list[MAX_REMINDERS];
static int count = 0;

static void clearBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// -------------------------------------------------------------
// D-Day 및 우선순위 점수 계산 함수 (핵심 로직)
// -------------------------------------------------------------
static void calculatePriority(Reminder* r) {
    // 1. 현재 날짜 가져오기 (C standard time.h 사용)
    time_t timer = time(NULL);
    struct tm* t = localtime(&timer);

    struct tm target = { 0 };
    target.tm_year = r->year - 1900;
    target.tm_mon = r->month - 1;
    target.tm_mday = r->day;

    // 오늘 날짜 0시 0분 0초 설정
    struct tm today = *t;
    today.tm_hour = 0;
    today.tm_min = 0;
    today.tm_sec = 0;

    time_t target_sec = mktime(&target);
    time_t today_sec = mktime(&today);

    // 두 날짜 차이를 초(sec)로 구한 뒤 일(day) 단위로 변환
    double diff = difftime(target_sec, today_sec);
    r->days_left = (int)(diff / (24 * 3600));

    // 2. 중요도 점수 (별 1개당 20점, 최대 100점)
    int star_score = r->stars * 20;

    // 3. 긴급도 점수 (D-0은 100점, 하루 늘어날 때마다 10점 감점)
    int urgency_score = 0;
    if (r->days_left <= 0) {
        urgency_score = 100; // 오늘 마감이거나 지난 일정
    }
    else {
        urgency_score = 100 - (r->days_left * 10);
        if (urgency_score < 0) urgency_score = 0;
    }

    // 4. 최종 점수 합산
    r->total_score = star_score + urgency_score;
}

// -------------------------------------------------------------
// 파일 저장 및 불러오기
// -------------------------------------------------------------
static void saveData(void) {
    FILE* fp = fopen(REMINDER_FILE, "w");
    if (fp == NULL) {
        printf("데이터 저장 실패! (data 폴더 확인 필요)\n");
        return;
    }

    fprintf(fp, "%d\n", count);
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%d|%d|%d|%d|%d\n",
            list[i].id,
            list[i].title,
            list[i].year,
            list[i].month,
            list[i].day,
            list[i].stars,
            list[i].is_completed);
    }
    fclose(fp);
}

static void loadData(void) {
    FILE* fp = fopen(REMINDER_FILE, "r");
    if (fp == NULL) return;

    if (fscanf(fp, "%d", &count) != 1) {
        count = 0;
        fclose(fp);
        return;
    }

    for (int i = 0; i < count; i++) {
        fscanf(fp, " %d|%49[^|]|%d|%d|%d|%d|%d",
            &list[i].id,
            list[i].title,
            &list[i].year,
            &list[i].month,
            &list[i].day,
            &list[i].stars,
            &list[i].is_completed);

        // 불러올 때 D-Day와 점수 재계산
        calculatePriority(&list[i]);
    }
    fclose(fp);
}

// -------------------------------------------------------------
// 일정 정렬 (우선순위 점수 기준 내림차순 정렬)
// -------------------------------------------------------------
static void sortByPriority(void) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            // 미완료 항목을 상단으로, 점수가 높은 순으로 정렬
            if (list[j].total_score < list[j + 1].total_score) {
                Reminder temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
}

// -------------------------------------------------------------
// 일정 관리 주요 기능
// -------------------------------------------------------------

// 1. 일정 등록
static void addReminder(void) {
    if (count >= MAX_REMINDERS) {
        printf("더 이상 일정을 등록할 수 없습니다.\n");
        return;
    }

    Reminder r;
    r.id = (count == 0) ? 1 : list[count - 1].id + 1;
    r.is_completed = 0;

    printf("일정 제목: ");
    scanf("%49[^\n]", r.title);
    clearBuffer();

    printf("마감 날짜 입력 (예: 2026 12 25): ");
    if (scanf("%d %d %d", &r.year, &r.month, &r.day) != 3) {
        clearBuffer();
        printf("날짜 형식이 올바르지 않습니다.\n");
        return;
    }
    clearBuffer();

    printf("중요도 별점 입력 (1~5): ");
    if (scanf("%d", &r.stars) != 1 || r.stars < 1 || r.stars > 5) {
        clearBuffer();
        printf("별점은 1 ~ 5 사이로 입력해 주세요.\n");
        return;
    }
    clearBuffer();

    calculatePriority(&r);
    list[count++] = r;

    saveData();
    printf("일정이 등록되었습니다! (최종 우선순위 점수: %d점)\n", r.total_score);
}

// 2. 일정 목록 조회 (우선순위 정렬되어 표시)
static void showReminders(void) {
    if (count == 0) {
        printf("등록된 일정이 없습니다.\n");
        return;
    }

    // 최신 D-Day 및 점수 계산 후 정렬
    for (int i = 0; i < count; i++) {
        calculatePriority(&list[i]);
    }
    sortByPriority();

    printf("\n=========================================================================\n");
    printf(" NO | 상태 |   우선순위 점수   |   중요도   |   마감일 (D-Day)   | 제목\n");
    printf("=========================================================================\n");

    for (int i = 0; i < count; i++) {
        // D-Day 표기 문자열 구성
        char dday_str[20];
        if (list[i].days_left < 0) sprintf(dday_str, "D+%d (지남)", -list[i].days_left);
        else if (list[i].days_left == 0) sprintf(dday_str, "D-DAY (오늘)");
        else sprintf(dday_str, "D-%d", list[i].days_left);

        // 별점 표기 (예: ★★★☆☆)
        char star_str[20] = "";
        for (int s = 1; s <= 5; s++) {
            strcat(star_str, (s <= list[i].stars) ? "★" : "☆");
        }

        printf(" %2d | %s |  %3d점 (긴급+중요) | %s | %04d-%02d-%02d (%-9s) | %s\n",
            i + 1,
            list[i].is_completed ? "[완료]" : "[진행]",
            list[i].total_score,
            star_str,
            list[i].year, list[i].month, list[i].day, dday_str,
            list[i].title);
    }
    printf("=========================================================================\n");
}

// 3. 일정 완료 처리
static void completeReminder(void) {
    if (count == 0) {
        printf("등록된 일정이 없습니다.\n");
        return;
    }

    showReminders();
    int index;
    printf("완료 처리할 번호 입력 (1~%d, 취소: 0): ", count);
    if (scanf("%d", &index) != 1 || index < 0 || index > count) {
        clearBuffer();
        printf("잘못된 번호입니다.\n");
        return;
    }
    clearBuffer();

    if (index == 0) return;

    list[index - 1].is_completed = 1;
    saveData();
    printf("일정이 완료 처리되었습니다!\n");
}

// 4. 일정 삭제
static void deleteReminder(void) {
    if (count == 0) {
        printf("삭제할 일정이 없습니다.\n");
        return;
    }

    showReminders();
    int index;
    printf("삭제할 번호 입력 (1~%d, 취소: 0): ", count);
    if (scanf("%d", &index) != 1 || index < 0 || index > count) {
        clearBuffer();
        printf("잘못된 번호입니다.\n");
        return;
    }
    clearBuffer();

    if (index == 0) return;

    for (int i = index - 1; i < count - 1; i++) {
        list[i] = list[i + 1];
    }
    count--;

    saveData();
    printf("일정이 삭제되었습니다.\n");
}

// -------------------------------------------------------------
// 진입 메뉴 함수
// -------------------------------------------------------------
void reminder_menu(void) {
    int menu;
    loadData();

    while (1) {
        printf("\n===== 기본 일정 & 우선순위 관리 =====\n");
        printf("1. 일정 등록 (중요도 별점 설정)\n");
        printf("2. 우선순위 순 일정 조회\n");
        printf("3. 일정 완료 처리\n");
        printf("4. 일정 삭제\n");
        printf("0. 돌아가기\n");
        printf("선택: ");

        if (scanf("%d", &menu) != 1) {
            clearBuffer();
            printf("숫자로 입력해 주세요.\n");
            continue;
        }
        clearBuffer();

        switch (menu) {
        case 1: addReminder(); break;
        case 2: showReminders(); break;
        case 3: completeReminder(); break;
        case 4: deleteReminder(); break;
        case 0: return;
        default: printf("잘못된 선택입니다.\n");
        }
    }
}