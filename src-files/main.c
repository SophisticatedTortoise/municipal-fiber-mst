#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// Windows konsolunda UTF-8 (Türkçe karakter) desteği ve Sleep() fonksiyonu için gerekli kütüphane.
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

#include "graph.h"
#include "ui.h"
#include "mst.h"

//├───────────────────────────────┤ PROGRAM SABİTLERİ ├───────────────────────────────┤

#define QUIT_SECONDS 5  // Program kapanışındaki geri sayım süresi (saniye)

//├───────────────────────────────┤ ANA PROGRAM AKIŞI ├───────────────────────────────┤

int main(void) {
    srand((unsigned int)time(NULL));
    // Windows terminalinde Türkçe karakterlerin düzgün okunup yazdırılması için UTF-8 kodlamasını etkinleştir.
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    // Graf yapısını oluştur ve bellek tahsisini kontrol et.
    Graph g;
    int init_result = graph_init(&g);
    if (init_result != SUC_FUNCTION) {
        ui_print_status(init_result);
        return 1;
    }
    int status_code = UI_STATUS_NONE;
    int choice = -1;
    // Kullanıcı çıkış (0) seçeneğini girene kadar ana menü döngüsünü çalıştır.
    while (choice != 0) {
        ui_clear_screen();
        ui_draw_dashboard(&g);
        ui_print_status(status_code);
        status_code = UI_STATUS_NONE;
        ui_print_main_menu();
        choice = ui_read_int("Seçiminiz: ");
        switch (choice) {
            case 1:
                // Bina ve fiber hat ekleme alt menüsüne geç.
                ui_handle_add_menu(&g);
                break;
            case 2:
                // Bina ve fiber hat silme alt menüsüne geç.
                ui_handle_remove_menu(&g);
                break;
            case 3: {
                status_code = ui_handle_random_generate(&g);
                break;
            }
            case 4: {
                // Kruskal algoritması ile MST hesapla ve sonuç raporunu göster.
                MSTResult result;
                int mst_status = mst_compute_kruskal(&g, &result);
                if (mst_status != SUC_FUNCTION) {
                    status_code = mst_status;
                } else {
                    ui_draw_mst_report(&g, &result);
                    mst_free_result(&result);
                }
                break;
            }
            case 5: {
                // Ağ zaten boşsa onay istemeden bilgi mesajı göster.
                if (g.building_count == 0) {
                    status_code = UI_INFO_GRAPH_EMPTY;
                    break;
                }
                // Ağı sıfırlamadan önce kullanıcıdan açık onay (E/H) al.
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
                // Programdan çıkmadan önce geri sayım ile kullanıcıyı bilgilendir.
                for (int i = QUIT_SECONDS; i > 0; i--) {
                    ui_clear_screen();
                    ui_draw_dashboard(&g);
                    printf(COLOR_CYAN "[BİLGİ] Programdan %d saniye içinde çıkılıyor. İyi günler!" COLOR_RESET "\n", i);
                    ui_print_main_menu();
#ifdef _WIN32
                    Sleep(1000);  // Windows'ta süre milisaniye cinsinden verilir.
#else
                    sleep(1);     // POSIX sistemlerde süre saniye cinsinden verilir.
#endif
                }
                break;
            default:
                status_code = UI_ERR_INVALID_CHOICE;
                break;
        }
    }
    // Çıkışta tüm dinamik bellekleri serbest bırak.
    graph_free(&g);
    return 0;
}