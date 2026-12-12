#ifndef GRAPH_H
#define GRAPH_H

//├───────────────────────────────┤ SABİTLER VE DÖNÜŞ KODLARI ├───────────────────────────────┤

#define MAX_BUILDING_NAME 64

// Fonksiyonların doğrudan ekrana hata basıp arayüzü bozmaması ve tüm mesajların
// ui_print_status üzerinden tek merkezden yönetilmesi için kullanılan dönüş kodları.
#define SUC_FUNCTION         1  // İşlem başarılı
#define ERR_NULL           (-1) // Geçersiz veya NULL pointer hatası
#define ERR_MEM            (-2) // Bellek tahsis hatası
#define ERR_INVALID_ID     (-3) // Geçersiz bina ID'si
#define ERR_SELF_LOOP      (-4) // Bir binanın kendisine bağlanması (u == v)
#define ERR_INVALID_COST   (-5) // Geçersiz maliyet değeri (<= 0)
#define ERR_EDGE_EXISTS    (-6) // İki bina arasında zaten hat bulunması
#define ERR_NOT_FOUND      (-7) // Aranan bina veya hat bulunamadı

//├───────────────────────────────┤ GRAF VERİ YAPILARI ├───────────────────────────────┤

// Ağdaki tek bir belediye binasını temsil eden yapı.
typedef struct {
    char name[MAX_BUILDING_NAME];  // Bina adı
} Building;

// İki bina arasındaki yönsüz ve ağırlıklı fiber optik hattı temsil eden yapı.
typedef struct {
    int u;        // Başlangıç bina ID'si (0 ... building_count - 1)
    int v;        // Bitiş bina ID'si (0 ... building_count - 1)
    double cost;  // Hat kurulum maliyeti (TL)
} Edge;

// Binaları ve fiber hatları dinamik dizilerde tutan ana graf yapısı.
typedef struct {
    Building *buildings;    // Binaların dinamik dizisi
    int building_count;     // Mevcut bina sayısı
    int building_capacity;  // Ayrılmış bina kapasitesi

    Edge *edges;            // Fiber hatların dinamik dizisi
    int edge_count;         // Mevcut hat sayısı
    int edge_capacity;      // Ayrılmış hat kapasitesi
} Graph;

//├───────────────────────────────┤ GRAF TEMEL FONKSİYONLARI ├───────────────────────────────┤

// Graf yapısını boş ve güvenli başlangıç değerleriyle hazırlayan fonksiyon.
int graph_init(Graph *g);

// Graf için ayrılan tüm dinamik bellekleri serbest bırakan fonksiyon.
int graph_free(Graph *g);

// Graftaki tüm bina ve hatları temizleyip yapıyı sıfırlayan fonksiyon.
int graph_reset(Graph *g);

//├───────────────────────────────┤ BİNA İŞLEMLERİ ├───────────────────────────────┤

// Grafa yeni bir bina ekleyen ve atanan bina ID'sini döndüren fonksiyon.
int graph_add_building(Graph *g, const char *name);

// Belirtilen binayı, ona bağlı hatları silen ve sonraki bina ID'lerini kaydıran fonksiyon.
int graph_remove_building(Graph *g, int building_id);

//├───────────────────────────────┤ FİBER HAT İŞLEMLERİ ├───────────────────────────────┤

// İki bina arasına verilen maliyetle yeni bir fiber hat ekleyen fonksiyon.
int graph_add_edge(Graph *g, int u, int v, double cost);

// Verilen iki bina arasındaki fiber hattı silen fonksiyon.
int graph_remove_edge(Graph *g, int u, int v);

// İki bina arasında mevcut bir hat olup olmadığını kontrol eden fonksiyon.
int graph_edge_exists(const Graph *g, int u, int v);

//├───────────────────────────────┤ MALİYET HESAPLAMA ├───────────────────────────────┤

// Graftaki tüm fiber hatların toplam kurulum maliyetini hesaplayan fonksiyon.
double graph_total_cost(const Graph *g);

#endif // GRAPH_H