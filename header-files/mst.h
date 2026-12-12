#ifndef MST_H
#define MST_H

#include <stdbool.h>

#include "graph.h"

//├───────────────────────────────┤ MST VERİ YAPISI ├───────────────────────────────┤

// Kruskal algoritması sonucunda elde edilen MST verilerini ve istatistikleri tutan yapı.
typedef struct {
    Edge *edges;                // MST için seçilen fiber hatların dinamik dizisi
    int edge_count;             // Seçilen fiber hat sayısı
    double mst_cost;            // Optimize edilmiş ağın (MST/MSF) toplam maliyeti
    double original_cost;       // Orijinal ağın toplam maliyeti
    double savings_amount;      // Sağlanan toplam maliyet tasarrufu (TL)
    double savings_percentage;  // Maliyet tasarruf oranı (%)
    bool is_connected;           // 1: Tüm binalar bağlı, 0: Ağda kopuk kümeler var
    int component_count;        // Ağdaki bağımsız bileşen (küme) sayısı
    double elapsed_time;        // Algoritmanın çalışma süresi (ms)
} MSTResult;

//├───────────────────────────────┤ MST HATA KODLARI ├───────────────────────────────┤

#define ERR_MST_MIN_BUILDINGS (-20)  // Ağda 2'den az bina varsa (g->building_count < 2)
#define ERR_MST_NO_EDGES      (-21)  // Bina var ama hiç fiber hat yoksa (g->edge_count <= 0)

//├───────────────────────────────┤ MST FONKSİYONLARI ├───────────────────────────────┤

// MSTResult yapısını güvenli başlangıç değerleriyle (NULL ve 0) sıfırlayan fonksiyon.
void mst_init_result(MSTResult *result);

// Verilen graf üzerinde Kruskal algoritması ile minimum maliyetli ağacı hesaplayan fonksiyon.
int mst_compute_kruskal(const Graph *g, MSTResult *result);

// MSTResult içinde dinamik olarak ayrılan belleği serbest bırakan fonksiyon.
void mst_free_result(MSTResult *result);

#endif // MST_H