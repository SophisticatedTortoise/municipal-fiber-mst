![Language](https://img.shields.io/badge/Language-C-00599C?style=flat-square&logo=c&logoColor=white)
![Algorithm](https://img.shields.io/badge/Algorithm-Kruskal_MST%2FMSF-2EA44F?style=flat-square)
![Complexity](https://img.shields.io/badge/Time_Complexity-O(E_log_E)-blue?style=flat-square)
![Dependencies](https://img.shields.io/badge/Dependencies-Zero-lightgrey?style=flat-square)

# Belediye Fiber Optik Ağ Optimizasyonu (Kruskal MST)

- **Öğrenci:** Efe Bakırcı
- **Öğrenci Numarası:** 25070001028
- **Üniversite:** Yaşar Üniversitesi
- **Ders:** COMP 2233 – Data Structures and Algorithms (Veri Yapıları ve Algoritmalar)
  
[![github](https://cdn.jsdelivr.net/npm/@intergrav/devins-badges@3/assets/cozy/available/github_vector.svg)](https://github.com/SophisticatedTortoise/municipal-fiber-mst/)

---

## Proje Hakkında

Bu proje, bir belediyeye ait binalar arasındaki olası fiber optik hatların maliyetlerini analiz ederek tüm binaları en düşük toplam maliyetle birbirine bağlayan ağı (**Minimum Spanning Tree – MST**) hesaplayan C tabanlı bir konsol uygulamasıdır.

Proje kapsamında dış bir kütüphane kullanmadan dinamik boyutlu graf yapısı, **Merge Sort**, **Disjoint Set Union (DSU)** ve **Kruskal** algoritması sıfırdan uygulanmıştır. Ağdaki tüm binaların tek bir bağlı bileşende olmadığı (kopuk graf) durumlarda ise program hata vermek yerine bağlı kümeler için **Minimum Spanning Forest (MSF)** hesaplayarak kullanıcıyı bilgilendirir.

---

## Özellikler

- **Manuel Ağ Yönetimi:** İstendiği kadar bina ve fiber hat ekleme, silme ve ağı tek tuşla sıfırlama. Bina silindiğinde ilgili binaya bağlı tüm hatlar otomatik temizlenir ve kalan ID'ler tutarlı şekilde güncellenir.
- **Rastgele Ağ Üretici (İzmir Senaryosu):** Tek tek veri girmekle uğraşmadan hızlı test yapabilmek için İzmir ilçe ve kurum isimlerinden oluşan rastgele belediye ağları üretilebilir (bina sayısı, hat sayısı ve min/max maliyet aralığı kullanıcıdan alınır).
- **Kruskal MST / MSF Hesaplama:** Orijinal ağ maliyeti, optimize edilmiş maliyet, toplam tasarruf (TL ve `%`), seçilen hat sayısı ve algoritmanın çalışma süresi (`ms`) raporlanır.
- **Hata ve Sınır Kontrolleri:** Geçersiz menü/sayı girişleri, negatif veya tablo sınırını aşan maliyetler (`MAX_EDGE_COST = 999999.99`), kendinden kendine bağlantı (self-loop) ve mükerrer hat eklemeleri engellenir.
- **Terminal Arayüzü (90 Karakter Sabit Genişlik):** ANSI renk kodları, 2 sütunlu bina listesi, büyük ağlarda ekranın taşmaması için önizleme kırpması ve Türkçe karakterlerin (`ç, ğ, ı, İ, ö, ş, ü`) sütun hizasını bozmaması için UTF-8 uyumlu yazdırma fonksiyonları içerir.

---

## Proje Dosya Yapısı

- `main.c` – Ana program döngüsü, menü yönlendirmesi ve çıkışta bellek temizliği.
- `graph.h` / `graph.c` – Dinamik dizi tabanlı graf yapısı, bina/hat ekleme-silme, rastgele ağ üretimi ve bellek yönetimi (`graph_free`, `graph_reset`).
- `mst.h` / `mst.c` – Merge Sort ile kenar sıralama, döngü kontrolü için Disjoint Set Union (DSU) yapısı ve Kruskal MST/MSF hesaplama fonksiyonları.
- `ui.h` / `ui.c` – Dashboard, MST sonuç raporu, UTF-8 tablo hizalama ve güvenli kullanıcı girişi fonksiyonları.

---

## Zaman ve Alan Karmaşıklığı (Time & Space Complexity)

Aşağıdaki analizde **`V`** toplam bina (düğüm) sayısını, **`E`** toplam fiber hat (kenar) sayısını ifade etmektedir.

### 1. Kruskal MST / MSF Algoritması

Kruskal algoritması 3 ana adımdan oluşur:

1. **Kenarların Maliyete Göre Sıralanması (Merge Sort):**
   - Her durumda (en iyi, ortalama, en kötü) kararlı olarak `O(E log E)` zaman alır.
   - Birleştirme işlemi için yardımcı dizi kullanıldığından `O(E)` ek alan gerektirir.
2. **DSU (Union-Find) Başlatılması:**
   - Her bina başlangıçta kendi kümesinde yer alır: `O(V)` zaman ve `O(V)` alan.
3. **Kenarların Taranması ve Döngü Kontrolü:**
   - En fazla `E` adet kenar için `find` ve `union` işlemleri çağrılır. Path Compression ve dengeli birleştirme (Union by Rank/Size) ile her işlem amortize `O(α(V))` sürer (`α`, ters Ackermann fonksiyonudur ve pratikte sabit kabul edilir). Toplamda `O(E · α(V))` zaman alır.

- **Toplam MST Zaman Karmaşıklığı:** `O(E log E + V + E · α(V))` = **`O(E log E)`**
  *(Basit bir grafta `E <= V(V-1)/2` olduğundan `log E = O(log V)` yazılabilir; bu nedenle **`O(E log V)`** ile eşdeğerdir.)*
- **Toplam MST Alan Karmaşıklığı:** **`O(V + E)`** *(DSU dizileri `O(V)`, sıralama tamponu ve seçilen MST kenarları `O(E)`).*

### 2. İşlem Bazlı Özet Tablo

| İşlem | Zaman Karmaşıklığı | Alan Karmaşıklığı | Açıklama |
| :--- | :---: | :---: | :--- |
| Graf Saklama (Genel) | – | `O(V + E)` | Dinamik `buildings` ve `edges` dizileri |
| Bina Ekleme | `O(1)` *(amortize)* | `O(1)` | Kapasite dolduğunda yeniden tahsis `O(V)` |
| Fiber Hat Ekleme | `O(E)` | `O(1)` | Mükerrer hat kontrolü nedeniyle lineer tarama |
| Bina Silme | `O(V + E)` | `O(1)` | Bağlı hatların silinmesi ve ID kaydırılması |
| Fiber Hat Silme | `O(E)` | `O(1)` | İlgili hattın aranıp diziden çıkarılması |
| Ağı Sıfırlama (`graph_reset`) | `O(1)` | `O(1)` | Ayrılan bellek korunarak sayaçlar sıfırlanır |
| Rastgele Ağ Üretimi | `O(V + E²)` *(en kötü)* | `O(V + E)` | Her eklenen hatta mevcut hatlarda çakışma kontrolü |
| Kruskal MST / MSF | `O(E log E)` | `O(V + E)` | Merge Sort + DSU |

---

## Hocaya Not

Hocam merhaba,

Öncelikle projeyi incelerken IDE'nin gömülü konsolu yerine doğrudan **harici bir terminalden** (Windows Terminal, CMD vb.) açmanızı rica ediyorum. Uygulamada ekran temizleme, ANSI renk kodları ve 90 karakterlik sabit tablo düzeni kullandığım için gömülü konsollarda kaymalar olabiliyor; harici terminalde arayüz tam olması gerektiği gibi görünüyor.

Sadece temel algoritmayı yazıp bırakmak yerine kullanırken gözüme çarpan detayları da düzeltmeye çalıştım:

- Test ederken sürekli elle "Bina 1, Bina 2" diye veri girmek yerine İzmir ilçeleri ve belediye binalarından rastgele ağ üreten bir kısım ekledim; hem denerken daha gerçekçi oldu hem de 1000 bina ve 20.000 hat gibi büyük bir ağda algoritmanın ~2 ms gibi bir sürede çalıştığını canlı görmüş oldum.
- Az hat girildiğinde veya kopuk bir graf oluştuğunda programın patlamaması için bağlı küme sayısını hesaplayıp MSF (Minimum Spanning Forest) çıkaracak şekilde ayarladım.
- Açıkçası en çok uğraştıran yerlerden biri Türkçe karakterlerin `printf` hizalamasını bozması oldu; byte sayısından dolayı tablolar sürekli kayıyordu, onu düzeltmek için UTF-8 uzunluk ve kırpma fonksiyonları ekledim. Ayrıca büyük testlerde rastgele yuvarlanan maliyetlerin üst sınırı aşıp hat üretimini yarıda kesmesi gibi birkaç sinsi hatayı da deneye deneye yakalayıp kapattım.

Şeffaflık açısından şunu da özellikle belirtmek isterim: Proje sürecinde yapay zekâdan yalnızca terminal arayüzü tasarımı, tablo düzeni ve benzeri görsel konularda fikir almak için yararlandım; **kod yazımında yapay zekâ kullanılmamıştır.**

Vaktiniz ve değerlendirmeniz için teşekkür ederim.

**Efe Bakırcı – 25070001028**
