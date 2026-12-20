/*
 * FCFS (First Come First Served) CPU Çizelgeleme Simülasyonu
 * UYB207 İşletim Sistemleri - Final Projesi
 *
 * İlk gelen süreç (process) CPU'yu ilk alır ve bitene kadar bırakmaz.
 * Program her süreç için bekleme süresini (WT) ve dönüş süresini (TAT)
 * hesaplar, ortalamalarını bulur ve basit bir Gantt şeması çizer.
 *
 * Derleme:    gcc fcfs.c -o fcfs
 * Çalıştırma: ./fcfs
 */

#include <stdio.h>

int main() {
    int n, i, j, gecici;
    int pid[10];   // Süreç numarası
    int at[10];    // Varış zamanı (Arrival Time)
    int bt[10];    // Çalışma süresi (Burst Time)
    int bas[10];   // CPU'yu aldığı an (başlangıç)
    int ct[10];    // Bitiş zamanı (Completion Time)
    int wt[10];    // Bekleme süresi (Waiting Time)
    int tat[10];   // Dönüş süresi (Turnaround Time)
    int zaman = 0;
    int toplam_wt = 0, toplam_tat = 0;

    printf("=== FCFS CPU CIZELGELEME SIMULASYONU ===\n\n");

    // 1) Kullanıcıdan süreç bilgilerini al
    printf("Surec sayisini girin (1-10): ");
    scanf("%d", &n);
    if (n < 1 || n > 10) {
        printf("Hatali sayi!\n");
        return 0;
    }

    for (i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("P%d varis zamani: ", pid[i]);
        scanf("%d", &at[i]);
        printf("P%d calisma suresi: ", pid[i]);
        scanf("%d", &bt[i]);
    }

    // 2) Süreçleri varış zamanına göre sırala (bubble sort)
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (at[j] > at[j + 1]) {
                gecici = at[j];  at[j] = at[j + 1];  at[j + 1] = gecici;
                gecici = bt[j];  bt[j] = bt[j + 1];  bt[j + 1] = gecici;
                gecici = pid[j]; pid[j] = pid[j + 1]; pid[j + 1] = gecici;
            }
        }
    }

    // 3) FCFS: sırayla her süreci çalıştır
    for (i = 0; i < n; i++) {
        if (zaman < at[i])        // Süreç henüz gelmediyse CPU boş bekler
            zaman = at[i];

        bas[i] = zaman;           // Süreç CPU'yu şimdi aldı
        wt[i] = zaman - at[i];    // Bekleme = başlangıç - varış
        zaman = zaman + bt[i];    // Süreç bitene kadar çalışır
        ct[i] = zaman;            // Bitiş zamanı
        tat[i] = ct[i] - at[i];   // Dönüş = bitiş - varış

        toplam_wt = toplam_wt + wt[i];
        toplam_tat = toplam_tat + tat[i];
    }

    // 4) Sonuç tablosu
    printf("\nSurec  AT   BT   CT   WT   TAT\n");
    printf("------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("P%-5d %-4d %-4d %-4d %-4d %-4d\n",
               pid[i], at[i], bt[i], ct[i], wt[i], tat[i]);
    }
    printf("------------------------------\n");
    printf("Ortalama bekleme suresi (WT) : %.2f\n", (float)toplam_wt / n);
    printf("Ortalama donus suresi (TAT)  : %.2f\n", (float)toplam_tat / n);

    // 5) Gantt şeması
    //    Üst satır: hangi süreç çalıştı. Alt satır: zamanlar.
    //    CPU boş kaldıysa "BOS" yazılır.
    printf("\nGantt Semasi:\n");
    for (i = 0; i < n; i++) {
        if (i == 0 && bas[i] > 0)
            printf("| BOS  ");
        if (i > 0 && bas[i] > ct[i - 1])
            printf("| BOS  ");
        printf("|  P%d  ", pid[i]);
    }
    printf("|\n");

    printf("%-7d", 0);
    for (i = 0; i < n; i++) {
        if (i == 0 && bas[i] > 0)
            printf("%-7d", bas[i]);
        if (i > 0 && bas[i] > ct[i - 1])
            printf("%-7d", bas[i]);
        printf("%-7d", ct[i]);
    }
    printf("\n");

    return 0;
}
