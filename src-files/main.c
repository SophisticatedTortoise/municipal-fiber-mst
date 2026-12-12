#include <stdio.h>
//alttaki türkçe harfleri okumak için gerekli include sadece windows bilgisayarlarda çalışsın diye ifdef kullandım.
#ifdef _WIN32
#include <windows.h>
#endif

#include "graph.h"
#include "ui.h"

#define QUIT_SECONDS 5

int main(void) {
    //Türkçe harflerin okunmasını düzeltmek için ekledim.
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    //main.c v1 - temel menü döngüsünü çalıştırma.
    Graph g;
    int init_result = graph_init(&g);
    if (init_result != SUC_FUNCTION) {
        ui_print_status(init_result);
        return 1;
    }
    int status_code = UI_STATUS_NONE;
    int choice = -1;
    while (choice != 0) {
        ui_clear_screen();
        ui_draw_dashboard(&g);
        ui_print_status(status_code);
        status_code = UI_STATUS_NONE;
        ui_print_main_menu();
        choice = ui_read_int("Seçiminiz: ");
        switch (choice) {
            case 1:
                ui_handle_add_menu(&g);
                break;
            case 2:
                ui_handle_remove_menu(&g);
                break;
            case 3: {
                if (g.building_count == 0) {
                    status_code = UI_INFO_GRAPH_EMPTY;
                    break;
                }
                char answer[8];
                int confirmed = -1;
                while (confirmed == -1) {
                    ui_read_line(COLOR_CYAN "[BİLGİ]" COLOR_RESET " Tüm ağ silinecek! Onaylıyor musunuz? (E: Evet, H: Hayır): ", answer, 8);
                    if ((answer[0] == 'E' || answer[0] == 'e') && answer[1] == '\0') confirmed = 1;
                    else if ((answer[0] == 'H' || answer[0] == 'h') && answer[1] == '\0') confirmed = 0;
                    else printf(COLOR_CYAN "[BİLGİ]" COLOR_RESET " Lütfen sadece 'E' veya 'H' girin.\n");
                }
                if (confirmed == 1) {
                    int reset_result = graph_reset(&g);
                    if (reset_result == SUC_FUNCTION) {
                        status_code = UI_SUC_GRAPH_RESET;
                    } else {
                        status_code = reset_result;
                    }
                }
                break;
            }
            case 0:
                for (int i = QUIT_SECONDS; i > 0; i--) {
                    ui_clear_screen();
                    ui_draw_dashboard(&g);
                    printf(COLOR_CYAN "[BİLGİ] Programdan %d saniye içinde çıkılıyor. İyi günler!" COLOR_RESET "\n", i);
                    ui_print_main_menu();
#ifdef _WIN32
                    Sleep(1000); //Windowsta sleep değeri milisaniyeden hesaplanır ondan yine sadece Windowsa göre baktık.
#else
                    sleep(1);
#endif
                }
                break;
            default:
                status_code = UI_ERR_INVALID_CHOICE;
                break;
        }
    }
    graph_free(&g);
    return 0;
}
