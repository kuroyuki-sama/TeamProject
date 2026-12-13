#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma comment(lib, "Comctl32.lib")

#define MAX_ITEMS 300
#define TITLE_LEN 180
#define ID_INPUT 1001
#define ID_LIST 1002
#define ID_ADD 1003
#define ID_DONE 1004
#define ID_DELETE 1005
#define ID_NAV_BASE 1100

typedef struct { char title[TITLE_LEN]; int done; } Task;
static Task tasks[6][MAX_ITEMS];
static int counts[6] = { 0 };
static int current = 0;
static HWND hwndMain, hwndInput, hwndList, hwndHeader, hwndSub, hwndCount;
static HFONT fontNormal, fontTitle;

// [경로 수정] 콘솔 프로젝트의 data 폴더를 바라보도록 설정 (경로를 적절히 조절하세요)
static const char* names[6] = { "기본 일정", "습관 형성", "우선순위", "공부 관리", "소비 관리", "감정 일기" };
static const char* files[6] = {
    "../SmartReminder/data/reminders.txt",
    "../SmartReminder/data/habit.txt",
    "../SmartReminder/data/priority.txt",
    "../SmartReminder/data/study.txt",
    "../SmartReminder/data/expenses.txt",
    "../SmartReminder/data/emotions.txt"
};
static COLORREF bg = RGB(245, 247, 251);

// 데이터 파일 읽기 (구분자 '|' 처리)
static void load_data(int c) {
    FILE* fp = fopen(files[c], "r");
    char line[512];
    counts[c] = 0;
    if (!fp) return;

    while (fgets(line, sizeof(line), fp) && counts[c] < MAX_ITEMS) {
        line[strcspn(line, "\r\n")] = 0;

        // 데이터 구조에 따른 파싱
        if (c == 1) { // 습관: id|name|streak|best|lastDone
            char id[10], name[100], s[10], b[10], l[10];
            sscanf(line, "%[^|]|%[^|]|%[^|]|%[^|]|%s", id, name, s, b, l);
            snprintf(tasks[c][counts[c]].title, TITLE_LEN, "%s (연속: %s일)", name, s);
            tasks[c][counts[c]].done = (atoi(l) > 0);
        }
        else if (c == 3) { // 공부: id|type|sub|title|date|done
            char id[10], type[10], sub[50], ttl[100], date[10], done[10];
            sscanf(line, "%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%s", id, type, sub, ttl, date, done);
            snprintf(tasks[c][counts[c]].title, TITLE_LEN, "[%s] %s", sub, ttl);
            tasks[c][counts[c]].done = atoi(done);
        }
        else { // 기본 방식 (reminders, expenses 등)
            char* p = strchr(line, '|');
            if (!p) continue;
            *p = 0;
            tasks[c][counts[c]].done = atoi(line);
            strncpy(tasks[c][counts[c]].title, p + 1, TITLE_LEN - 1);
        }
        counts[c]++;
    }
    fclose(fp);
}

static void refresh(void) {
    int i, done = 0; char line[256], countText[100];
    SendMessageA(hwndList, LB_RESETCONTENT, 0, 0);
    for (i = 0; i < counts[current]; i++) {
        snprintf(line, sizeof(line), "%s  %s", tasks[current][i].done ? "[완료]" : "[진행중]", tasks[current][i].title);
        SendMessageA(hwndList, LB_ADDSTRING, 0, (LPARAM)line);
        if (tasks[current][i].done) done++;
    }
    snprintf(countText, sizeof(countText), "전체 %d개  ·  완료 %d개", counts[current], done);
    SetWindowTextA(hwndCount, countText);
    SetWindowTextA(hwndHeader, names[current]);
}

static void switch_page(int c) { current = c; load_data(current); refresh(); }

static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    int i;
    switch (m) {
    case WM_CREATE:
        hwndMain = h;
        fontNormal = CreateFontA(18, 0, 0, 0, FW_NORMAL, 0, 0, 0, 0, 0, 0, 0, 0, "Malgun Gothic");
        fontTitle = CreateFontA(30, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, 0, 0, 0, 0, "Malgun Gothic");
        for (i = 0; i < 6; i++) {
            HWND b = CreateWindowExA(0, "BUTTON", names[i], WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 24, 88 + i * 54, 190, 42, h, (HMENU)(INT_PTR)(ID_NAV_BASE + i), 0, 0);
            SendMessageA(b, WM_SETFONT, (WPARAM)fontNormal, TRUE);
        }
        hwndHeader = CreateWindowExA(0, "STATIC", names[0], WS_CHILD | WS_VISIBLE, 255, 34, 650, 48, h, 0, 0, 0);
        SendMessageA(hwndHeader, WM_SETFONT, (WPARAM)fontTitle, TRUE);
        hwndCount = CreateWindowExA(0, "STATIC", "전체 0개", WS_CHILD | WS_VISIBLE, 258, 125, 600, 28, h, 0, 0, 0);
        hwndList = CreateWindowExA(0, "LISTBOX", "", WS_CHILD | WS_VISIBLE | LBS_NOTIFY | WS_VSCROLL | WS_BORDER, 258, 164, 650, 330, h, 0, 0, 0);
        for (i = 0; i < 6; i++) load_data(i);
        refresh(); return 0;
    case WM_COMMAND:
        if (LOWORD(w) >= ID_NAV_BASE && LOWORD(w) < ID_NAV_BASE + 6) switch_page(LOWORD(w) - ID_NAV_BASE);
        return 0;
    case WM_ERASEBKGND: { RECT r; GetClientRect(h, &r); FillRect((HDC)w, &r, CreateSolidBrush(bg)); return 1; }
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(h, m, w, l);
}

int WINAPI WinMain(HINSTANCE inst, HINSTANCE prev, LPSTR cmd, int show) {
    WNDCLASSA wc = { 0 }; MSG msg;
    wc.lpfnWndProc = WndProc; wc.hInstance = inst; wc.lpszClassName = "SmartReminderGUI"; wc.hCursor = LoadCursor(NULL, IDC_ARROW); wc.hbrBackground = CreateSolidBrush(bg);
    RegisterClassA(&wc);
    hwndMain = CreateWindowExA(0, wc.lpszClassName, "Smart Reminder | 데이터 뷰어", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 100, 100, 960, 720, NULL, NULL, inst, NULL);
    while (GetMessageA(&msg, NULL, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageA(&msg); }
    return (int)msg.wParam;
}