#include <stdio.h>
#include <string.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/ctrl.h>
#include <vita2d.h>

#define SCREEN_W 960
#define SCREEN_H 544
#define NUM_ITEMS 5

typedef struct {
    const char *title;
    const char *genre;
    const char *path; // 추후 ux0:video/ 파일 경로로 연결 가능
    unsigned int poster_color;
} MediaItem;

int main() {
    vita2d_init();
    vita2d_set_clear_color(RGBA8(20, 20, 20, 255)); // 넷플릭스 다크 배경

    vita2d_pgf *pgf = vita2d_load_default_pgf();

    MediaItem items[NUM_ITEMS] = {
        {"Spider-Man: Noir",   "Action / Sci-Fi", "ux0:video/spiderman.mp4", RGBA8(45, 55, 80, 255)},
        {"Cyberpunk City",     "Animation",       "ux0:video/cyberpunk.mp4", RGBA8(90, 35, 65, 255)},
        {"Vita Documentary",   "Tech / History",  "ux0:video/vitadoc.mp4",   RGBA8(30, 75, 70, 255)},
        {"Midnight Drift",     "Thriller",        "ux0:video/drift.mp4",     RGBA8(85, 55, 30, 255)},
        {"Retro Arcade",       "Classic",         "ux0:video/arcade.mp4",    RGBA8(55, 45, 95, 255)}
    };

    SceCtrlData pad, old_pad;
    memset(&old_pad, 0, sizeof(old_pad));

    int selected = 0;
    int play_notice_timer = 0;

    while (1) {
        sceCtrlPeekBufferPositive(0, &pad, 1);
        unsigned int pressed = pad.buttons & ~old_pad.buttons;
        old_pad = pad;

        // 좌/우 방향키로 카드 이동
        if (pressed & SCE_CTRL_RIGHT) {
            selected = (selected + 1) % NUM_ITEMS;
        }
        if (pressed & SCE_CTRL_LEFT) {
            selected = (selected - 1 + NUM_ITEMS) % NUM_ITEMS;
        }
        // X 버튼으로 선택(재생 시뮬레이션)
        if (pressed & SCE_CTRL_CROSS) {
            play_notice_timer = 120; // 약 2초간 알림 표시
        }
        // START 버튼으로 종료
        if (pressed & SCE_CTRL_START) {
            break;
        }

        vita2d_start_drawing();
        vita2d_clear_screen();

        // 상단 헤더 바
        vita2d_draw_rectangle(0, 0, SCREEN_W, 64, RGBA8(10, 10, 10, 255));
        vita2d_pgf_draw_text(pgf, 36, 42, RGBA8(229, 9, 20, 255), 1.6f, "NETFLIX");

        vita2d_end_drawing();
        vita2d_swap_buffers();
    }

    vita2d_free_pgf(pgf);
    vita2d_fini();
    sceKernelExitProcess(0);
    return 0;
}
