#include <stdio.h>
#pragma warning(disable:4996)

#include "modules/habit.h"
#include "modules/study.h"
#include "modules/emotion.h" 
#include "modules/expense.h"
#include "modules/reminder.h"


int main(void)
{
    int choice;
    int ch;

    while (1)
    {
        printf("\n================================\n");
        printf("       SMART REMINDER\n");
        printf("================================\n");
        printf("1. 기본 일정 관리\n");
        printf("2. 습관 형성 관리\n");
        printf("3. 우선순위 관리\n");
        printf("4. 공부 관리\n");
        printf("5. 소비 관리\n");
        printf("6. 감정 일기\n");
        printf("0. 프로그램 종료\n");
        printf("================================\n");
        printf("메뉴 선택: ");

        // 숫자 입력 확인
        if (scanf("%d", &choice) != 1)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            printf("숫자로 입력하세요.\n");
            continue;
        }

        // 숫자 뒤에 남아 있는 입력 제거 (fgets 버퍼 씹힘 방지)
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        switch (choice)
        {
        case 1:
            reminder_menu();
            break;

        case 2:
            habit_menu();
            break;

        case 3:
            printf("우선순위 관리 기능은 준비 중입니다.\n");
            break;

        case 4:
            study_menu();
            break;

        case 5:
            expense_menu();
            break;

        case 6:
            emotion_menu();  // [수정] 안내 메시지 대신 감정 일기 진입 함수 호출
            break;

        case 0:
            printf("프로그램을 종료합니다.\n");
            return 0;

        default:
            printf("잘못된 메뉴입니다. 다시 선택하세요.\n");
        }
    }

    return 0;
}