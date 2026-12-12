#include "mst.h"
#include <stdlib.h>
#include <time.h>

//├───────────────────────────────┤ DAHİLİ VERİ YAPISI (DSU) ├───────────────────────────────┤

// Kruskal döngü (cycle) kontrolü için kullanılan Ayrık Kümeler (Union-Find) yapısı.
typedef struct {
    int *parent;  // Her düğümün bağlı olduğu üst düğüm (ebeveyn) indeksi
    int *rank;    // Ağaç derinliği tahmini (Union by Rank optimizasyonu için)
} Djs;

//├───────────────────────────────┤ MST SONUÇ YÖNETİMİ ├───────────────────────────────┤

// MSTResult yapısını güvenli başlangıç değerleriyle sıfırlayan fonksiyon.
void mst_init_result(MSTResult *result) {
    if (result == NULL) return;

    result->edges = NULL;
    result->edge_count = 0;
    result->mst_cost = 0.0;
    result->original_cost = 0.0;
    result->savings_amount = 0.0;
    result->savings_percentage = 0.0;
    result->is_connected = false;
    result->component_count = 0;
    result->elapsed_time = 0.0;
}

// MSTResult içinde dinamik olarak ayrılan hat dizisini serbest bırakıp yapıyı sıfırlayan fonksiyon.
void mst_free_result(MSTResult *result) {
    if (result == NULL) return;

    free(result->edges);
    mst_init_result(result);
}

//├───────────────────────────────┤ DISJOINT SET UNION (UNION-FIND) ├───────────────────────────────┤

// n elemanlı ayrık küme yapısını oluşturan ve her düğümü kendi kümesinin kökü yapan fonksiyon.
static int dsu_init(Djs *dsu, const int n) {
    if (dsu == NULL || n <= 0) {
        return ERR_INVALID_ID;
    }

    dsu->parent = malloc(n * sizeof(int));
    if (dsu->parent == NULL) {
        dsu->rank = NULL;
        return ERR_MEM;
    }

    dsu->rank = malloc(n * sizeof(int));
    if (dsu->rank == NULL) {
        free(dsu->parent);
        dsu->parent = NULL;
        return ERR_MEM;
    }

    for (int i = 0; i != n; i++) {
        dsu->parent[i] = i;
        dsu->rank[i] = 0;
    }
    return SUC_FUNCTION;
}

// Verilen düğümün kökünü Path Compression (yol sıkıştırma) uygulayarak bulan fonksiyon.
static int dsu_find(Djs *dsu, int x) {
    if (dsu->parent[x] != x) dsu->parent[x] = dsu_find(dsu, dsu->parent[x]);

    return dsu->parent[x];
}

// İki düğümün kümelerini Union by Rank ile birleştiren fonksiyon (aynı kümedeyseler döngü oluşur, 0 döner).
static int dsu_union(Djs *dsu, int x, int y) {
    int root_x = dsu_find(dsu, x);
    int root_y = dsu_find(dsu, y);
    if (root_x == root_y) return 0;

    if (dsu->rank[root_x] < dsu->rank[root_y]) {
        dsu->parent[root_x] = root_y;
    } else if (dsu->rank[root_y] < dsu->rank[root_x]) {
        dsu->parent[root_y] = root_x;
    } else {
        dsu->parent[root_y] = root_x;
        dsu->rank[root_x]++;
    }
    return 1;
}

// Ayrık küme yapısı için ayrılan dinamik bellekleri serbest bırakan fonksiyon.
static void dsu_free(Djs *dsu) {
    if (dsu == NULL) return;

    free(dsu->parent);
    free(dsu->rank);
    dsu->parent = NULL;
    dsu->rank = NULL;
}

//├───────────────────────────────┤ ÖZEL MERGE SORT (KENAR SIRALAMA) ├───────────────────────────────┤

// İki sıralı alt diziyi maliyete göre artan sırada tek tampon bellek (temp) üzerinden birleştiren fonksiyon.
static void merge_edges(Edge *arr, Edge *temp, const int left, const int mid, const int right) {
    int i = left, j = mid + 1, k = left;

    while (i <= mid && j <= right) {
        if (arr[i].cost <= arr[j].cost) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= right) {
        temp[k++] = arr[j++];
    }

    // Birleştirilen sıralı aralığı asıl diziye geri aktar.
    for (int m = left; m <= right; m++) {
        arr[m] = temp[m];
    }
}

// Fiber hatları kurulum maliyetine göre O(E log E) sürede sıralayan böl-yönet fonksiyonu.
static void merge_sort_edges(Edge *arr, Edge *temp, const int left, const int right) {
    if (left >= right) return;

    const int mid = (left + right) / 2;
    merge_sort_edges(arr, temp, left, mid);
    merge_sort_edges(arr, temp, mid + 1, right);
    merge_edges(arr, temp, left, mid, right);
}

//├───────────────────────────────┤ KRUSKAL MST ALGORİTMASI ├───────────────────────────────┤

// Verilen graf üzerinde Kruskal algoritması ile minimum maliyetli ağacı (veya ormanı) hesaplayan fonksiyon.
int mst_compute_kruskal(const Graph *g, MSTResult *result) {
    if (result == NULL || g == NULL) return ERR_NULL;
    mst_init_result(result);
    if (g->building_count < 2) return ERR_MST_MIN_BUILDINGS;
    if (g->edge_count <= 0) return ERR_MST_NO_EDGES;

    // Sıralama ve DSU için geçici çalışma belleklerini ayır (orijinal graf bozulmaz).
    Edge *edges_copy = malloc(g->edge_count * sizeof(Edge));
    if (edges_copy == NULL) return ERR_MEM;

    Edge *temp = malloc(g->edge_count * sizeof(Edge));
    if (temp == NULL) {
        free(edges_copy);
        return ERR_MEM;
    }

    Djs dsu;
    int init_result = dsu_init(&dsu, g->building_count);
    if (init_result != SUC_FUNCTION) {
        free(edges_copy);
        free(temp);
        return init_result;
    }

    // Bir MST en fazla (bina sayısı - 1) adet fiber hat içerebilir.
    result->edges = malloc((g->building_count - 1) * sizeof(Edge));
    if (result->edges == NULL) {
        free(edges_copy);
        free(temp);
        dsu_free(&dsu);
        return ERR_MEM;
    }

    // Orijinal hat listesini geçici kopyaya aktar.
    for (int i = 0; i != g->edge_count; i++) {
        edges_copy[i] = g->edges[i];
    }

    // Algoritma çalışma süresini başlat, hatları sırala ve Kruskal döngüsünü çalıştır.
    clock_t start = clock();
    merge_sort_edges(edges_copy, temp, 0, g->edge_count - 1);

    for (int i = 0; i != g->edge_count; i++) {
        if (dsu_union(&dsu, edges_copy[i].u, edges_copy[i].v) == 1) {
            result->edges[result->edge_count] = edges_copy[i];
            result->edge_count++;
            result->mst_cost += edges_copy[i].cost;

            // Tüm binalar tek ağaçta birleştiyse kalan hatları incelemeye gerek yok.
            if (result->edge_count == g->building_count - 1) break;
        }
    }
    clock_t end = clock();

    // Süre, maliyet tasarrufu ve bağlantı durumu istatistiklerini hesapla.
    result->elapsed_time = (double) (end - start) / CLOCKS_PER_SEC * 1000.0;
    result->original_cost = graph_total_cost(g);
    result->savings_amount = result->original_cost - result->mst_cost;
    if (result->original_cost > 0.0) {
        result->savings_percentage = (result->savings_amount / result->original_cost) * 100.0;
    } else {
        result->savings_percentage = 0.0;
    }
    result->is_connected = (result->edge_count == g->building_count - 1);
    result->component_count = g->building_count - result->edge_count;

    // Geçici bellekleri temizle (result->edges çağıran fonksiyona teslim edilir).
    free(edges_copy);
    free(temp);
    dsu_free(&dsu);
    return SUC_FUNCTION;
}