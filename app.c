#include <stdio.h>

#define MAX 100
#define SATIR_BLOK_LIMITI 6

/* --- GLOBAL DEGISKENLER (Yalnizca ortak simulasyon durumu icin) --- */
int sim_saati = 0;       /* CPU'nun o anki zamani */
int baglam_degisimi = 0; /* Farkli surece gecis sayisi */
int son_surec = -1;      /* En son calisan surecin indeksi (-1: henuz yok) */


/* Yazan: Melik KAYIM
   Gorev: Kullanicidan gecerli surec sayisini, zaman dilimini ve her surecin
          gelis ile CPU surelerini alir. */
void veri_oku(int gelis[], int cpu[], int *n, int *quantum) {
    int i;

    do {
        printf("Surec sayisini giriniz (1-%d): ", MAX);
        scanf("%d", n);
        if (*n < 1 || *n > MAX) {
            printf("Hata: Surec sayisi 1 ile %d arasinda olmalidir.\n", MAX);
        }
    } while (*n < 1 || *n > MAX);

    do {
        printf("Round Robin zaman dilimini (quantum >= 1) giriniz: ");
        scanf("%d", quantum);
        if (*quantum < 1) {
            printf("Hata: Zaman dilimi en az 1 olmalidir.\n");
        }
    } while (*quantum < 1);

    for (i = 0; i < *n; i++) {
        do {
            printf("P%d Gelis zamani (>= 0): ", i + 1);
            scanf("%d", &gelis[i]);
            if (gelis[i] < 0) {
                printf("Hata: Gelis zamani negatif olamaz.\n");
            }
        } while (gelis[i] < 0);

        do {
            printf("P%d CPU suresi (>= 1): ", i + 1);
            scanf("%d", &cpu[i]);
            if (cpu[i] < 1) {
                printf("Hata: CPU suresi en az 1 olmalidir.\n");
            }
        } while (cpu[i] < 1);
    }
}

/* Yazan: Melik KAYIM
   Gorev: Gantt semasina blok yazar, satir basina en fazla 6 blok koyar
          ve baglam degisimini sayar.
          surec_no >= 0 : normal surec
          surec_no == -1: CPU bosta
          surec_no == -2: satiri kapat ve static sayaci sifirla */
void gantt_blok_ekle(int surec_no, int bas, int bit) {
    static int satir_blok_sayaci = 0; /* Kapsami bu fonksiyon, omru program boyu */

    if (surec_no == -2) {
        if (satir_blok_sayaci > 0) {
            printf("\n");
        }
        satir_blok_sayaci = 0;
        return;
    }

    if (surec_no == -1) {
        /* Bosta blogu baglam degisimini ve son_surec'i etkilemez */
        printf("[BOS %d-%d] ", bas, bit);
    } else {
        /* Ilk surec degilse ve onceki surecten farkliysa baglam degisimi artar */
        if (son_surec != -1 && son_surec != surec_no) {
            baglam_degisimi++;
        }
        son_surec = surec_no;
        printf("[P%d %d-%d] ", surec_no + 1, bas, bit);
    }

    satir_blok_sayaci++;
    if (satir_blok_sayaci == SATIR_BLOK_LIMITI) {
        printf("\n");
        satir_blok_sayaci = 0;
    }
}

/* Yazan: Melik KAYIM
   Gorev: Yeni bir algoritmaya gecmeden once global degiskenleri,
          Gantt sayacini ve sonuc dizilerini sifirlar. */
void sifirla(int bitis[], int donus[], int bekleme[], int n) {
    int i;

    sim_saati = 0;
    baglam_degisimi = 0;
    son_surec = -1;
    gantt_blok_ekle(-2, 0, 0);

    for (i = 0; i < n; i++) {
        bitis[i] = 0;
        donus[i] = 0;
        bekleme[i] = 0;
    }
}

/* Yazan: Melik KAYIM
   Gorev: Henuz bitmemis surecler icindeki en erken gelis zamanini bulur.
          CPU bosta kaldiginda saati ileri almak icin kullanilir. */
int en_erken_gelis_bul(int gelis[], int bitti[], int n) {
    int i;
    int en_erken = -1;

    for (i = 0; i < n; i++) {
        if (bitti[i] == 0) {
            if (en_erken == -1 || gelis[i] < en_erken) {
                en_erken = gelis[i];
            }
        }
    }
    return en_erken;
}

/* Yazan: Melik KAYIM
   Gorev: Her surecin donus ve bekleme surelerini hesaplayip dizilere yazar. */
void sonuclari_hesapla(int gelis[], int cpu[], int bitis[], int donus[], int bekleme[], int n) {
    int i;

    for (i = 0; i < n; i++) {
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
    }
}

/* Yazan: Melik KAYIM
   Gorev: Ortalama bekleme ve ortalama donus surelerini hesaplar,
          iki sonucu pointer parametrelerle cagirana dondurur. */
void ortalamalar(int bekleme[], int donus[], int n, double *ort_bekleme, double *ort_donus) {
    int i;
    int toplam_bekleme = 0;
    int toplam_donus = 0;

    for (i = 0; i < n; i++) {
        toplam_bekleme = toplam_bekleme + bekleme[i];
        toplam_donus = toplam_donus + donus[i];
    }

    *ort_bekleme = (double)toplam_bekleme / n;
    *ort_donus = (double)toplam_donus / n;
}

/* Yazan: Melik KAYIM
   Gorev: Surec sonuclarini P1..Pn sirasiyla tablo halinde ve ozetle yazdirir. */
void sonuc_yazdir(int gelis[], int cpu[], int bitis[], int donus[], int bekleme[],
                  int n, double ort_bekleme, double ort_donus) {
    int i;

    printf("\nSurec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    printf("-----------------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }

    printf("\nOrtalama Bekleme Suresi : %.2f\n", ort_bekleme);
    printf("Ortalama Donus Suresi   : %.2f\n", ort_donus);
    printf("Baglam Degisimi Sayisi  : %d\n", baglam_degisimi);
}

/* Yazan: Melik KAYIM
   Gorev: FCFS (First Come First Served) algoritmasini calistirir.
          Orijinal dizileri bozmamak icin indeksleri sira[] dizisinde siralar. */
void fcfs_calistir(int gelis[], int cpu[], int bitis[], int n) {
    int sira[MAX];
    int i, j, gecici;
    int p, bas;

    /* 0, 1, 2, ... indekslerini olustur */
    for (i = 0; i < n; i++) {
        sira[i] = i;
    }

    /* Gelis zamanina gore kucukten buyuge sirala (esitse kucuk numara once) */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            int a = sira[j];
            int b = sira[j + 1];

            if (gelis[a] > gelis[b] || (gelis[a] == gelis[b] && a > b)) {
                gecici = sira[j];
                sira[j] = sira[j + 1];
                sira[j + 1] = gecici;
            }
        }
    }

    printf("\n================ FCFS ================\n");
    printf("Gantt Semasi:\n");

    for (i = 0; i < n; i++) {
        p = sira[i];

        /* Surec henuz gelmediyse CPU bosta bekler */
        if (sim_saati < gelis[p]) {
            gantt_blok_ekle(-1, sim_saati, gelis[p]);
            sim_saati = gelis[p];
        }

        bas = sim_saati;
        sim_saati = sim_saati + cpu[p];
        bitis[p] = sim_saati;
        gantt_blok_ekle(p, bas, sim_saati);
    }

    gantt_blok_ekle(-2, 0, 0);
}

/* Yazan: Melik KAYIM
   Gorev: Kesintisiz SJF (Shortest Job First) algoritmasini calistirir. */
void sjf_calistir(int gelis[], int cpu[], int bitis[], int n) {
    int bitti[MAX];
    int i, tamamlanan = 0;
    int secilen, bas, en_erken;

    for (i = 0; i < n; i++) {
        bitti[i] = 0;
    }

    printf("\n================ SJF =================\n");
    printf("Gantt Semasi:\n");

    while (tamamlanan < n) {
        secilen = -1;

        /* Gelmis ve bitmemis sureclerden en kisa CPU sureli olani bul */
        for (i = 0; i < n; i++) {
            if (bitti[i] == 0 && gelis[i] <= sim_saati) {
                if (secilen == -1) {
                    secilen = i;
                } else if (cpu[i] < cpu[secilen]) {
                    secilen = i;
                } else if (cpu[i] == cpu[secilen] && gelis[i] < gelis[secilen]) {
                    secilen = i;
                }
                /* Ikisi de esitse dongu kucukten buyuge gittigi icin
                   kucuk numarali surec zaten secilen olarak kalir */
            }
        }

        if (secilen == -1) {
            /* Hic surec gelmemisse en erken gelise atla */
            en_erken = en_erken_gelis_bul(gelis, bitti, n);
            gantt_blok_ekle(-1, sim_saati, en_erken);
            sim_saati = en_erken;
        } else {
            bas = sim_saati;
            sim_saati = sim_saati + cpu[secilen];
            bitis[secilen] = sim_saati;
            bitti[secilen] = 1;
            tamamlanan++;
            gantt_blok_ekle(secilen, bas, sim_saati);
        }
    }

    gantt_blok_ekle(-2, 0, 0);
}

/* Yazan: Melik KAYIM
   Gorev: Tur tabanli Round Robin algoritmasini calistirir. */
void rr_calistir(int gelis[], int cpu[], int bitis[], int n, int quantum) {
    int kalan[MAX];
    int bitti[MAX];
    int i, tamamlanan = 0;
    int turda_calisti, calisma, bas, en_erken;

    for (i = 0; i < n; i++) {
        kalan[i] = cpu[i];
        bitti[i] = 0;
    }

    printf("\n============= ROUND ROBIN ============\n");
    printf("Gantt Semasi:\n");

    while (tamamlanan < n) {
        turda_calisti = 0;

        /* P1'den Pn'ye bir tur don */
        for (i = 0; i < n; i++) {
            if (bitti[i] == 0 && gelis[i] <= sim_saati) {
                if (kalan[i] < quantum) {
                    calisma = kalan[i];
                } else {
                    calisma = quantum;
                }

                bas = sim_saati;
                sim_saati = sim_saati + calisma;
                kalan[i] = kalan[i] - calisma;
                gantt_blok_ekle(i, bas, sim_saati);
                turda_calisti = 1;

                if (kalan[i] == 0) {
                    bitis[i] = sim_saati;
                    bitti[i] = 1;
                    tamamlanan++;
                }
            }
        }

        /* Bir turda hic surec calismadiysa bosta kuralini uygula */
        if (turda_calisti == 0) {
            en_erken = en_erken_gelis_bul(gelis, bitti, n);
            gantt_blok_ekle(-1, sim_saati, en_erken);
            sim_saati = en_erken;
        }
    }

    gantt_blok_ekle(-2, 0, 0);
}

/* Yazan: Melik KAYIM
   Gorev: Uc algoritmanin ortalama bekleme surelerini yan yana yazar
          ve en dusugunu secer (esitlikte FCFS > SJF > Round Robin). */
void karsilastir(double ort_fcfs, double ort_sjf, double ort_rr) {
    printf("\n============ KARSILASTIRMA ===========\n");
    printf("FCFS: %.2f  |  SJF: %.2f  |  Round Robin: %.2f\n",
           ort_fcfs, ort_sjf, ort_rr);

    if (ort_fcfs <= ort_sjf && ort_fcfs <= ort_rr) {
        printf("En dusuk ortalama bekleme suresi: FCFS\n");
    } else if (ort_sjf <= ort_fcfs && ort_sjf <= ort_rr) {
        printf("En dusuk ortalama bekleme suresi: SJF\n");
    } else {
        printf("En dusuk ortalama bekleme suresi: Round Robin\n");
    }
}

/* Yazan: Melik KAYIM
   Gorev: Veriyi bir kez okur, uc algoritmayi sirayla calistirir ve karsilastirir. */
int main() {
    int gelis[MAX], cpu[MAX];
    int bitis[MAX], donus[MAX], bekleme[MAX];
    int n, quantum;

    double ort_bek_fcfs, ort_don_fcfs;
    double ort_bek_sjf, ort_don_sjf;
    double ort_bek_rr, ort_don_rr;

    /* 1. Veriyi tek seferde oku */
    veri_oku(gelis, cpu, &n, &quantum);

    /* 2. FCFS */
    sifirla(bitis, donus, bekleme, n);
    fcfs_calistir(gelis, cpu, bitis, n);
    sonuclari_hesapla(gelis, cpu, bitis, donus, bekleme, n);
    ortalamalar(bekleme, donus, n, &ort_bek_fcfs, &ort_don_fcfs);
    sonuc_yazdir(gelis, cpu, bitis, donus, bekleme, n, ort_bek_fcfs, ort_don_fcfs);

    /* 3. SJF */
    sifirla(bitis, donus, bekleme, n);
    sjf_calistir(gelis, cpu, bitis, n);
    sonuclari_hesapla(gelis, cpu, bitis, donus, bekleme, n);
    ortalamalar(bekleme, donus, n, &ort_bek_sjf, &ort_don_sjf);
    sonuc_yazdir(gelis, cpu, bitis, donus, bekleme, n, ort_bek_sjf, ort_don_sjf);

    /* 4. Round Robin */
    sifirla(bitis, donus, bekleme, n);
    rr_calistir(gelis, cpu, bitis, n, quantum);
    sonuclari_hesapla(gelis, cpu, bitis, donus, bekleme, n);
    ortalamalar(bekleme, donus, n, &ort_bek_rr, &ort_don_rr);
    sonuc_yazdir(gelis, cpu, bitis, donus, bekleme, n, ort_bek_rr, ort_don_rr);

    /* 5. Karsilastirma */
    karsilastir(ort_bek_fcfs, ort_bek_sjf, ort_bek_rr);

    return 0;
}