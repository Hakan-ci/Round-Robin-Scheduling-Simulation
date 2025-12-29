#include <stdio.h>
#include <stdbool.h>

// İşlem (Process) yapısı
typedef struct {
    int id;             // İşlem ID'si (Örn: 1, 2, 3)
    int burst_time;     // Toplam çalışma süresi (Gereken süre)
    int remaining_time; // Kalan süre (Çalıştıkça azalacak)
    int turn_around_time; // Tamamlanma süresi
    int waiting_time;     // Bekleme süresi
} Process;

void roundRobin(Process proc[], int n, int quantum) {
    int time = 0;           // Simülasyon saati (Global zaman)
    int completed = 0;      // Biten işlem sayısı

    printf("\n--- SIMULASYON BASLIYOR (Quantum: %d ms) ---\n", quantum);

    // Tüm işlemler bitene kadar döngü devam eder
    while (completed < n) {
        bool idle = true; // CPU boşta mı kontrolü

        // Kuyruğu (diziyi) baştan sona tara
        for (int i = 0; i < n; i++) {

            // Eğer işlemin hala çalışmaya ihtiyacı varsa
            if (proc[i].remaining_time > 0) {
                idle = false; // CPU çalışıyor

                printf("[Zaman: %d] P%d islemciye girdi. (Kalan: %d) -> "
                    , time, proc[i].id, proc[i].remaining_time);

                // SENARYO 1: İşlem, Quantum süresinden UZUN sürecekse
                if (proc[i].remaining_time > quantum) {
                    time += quantum;                // Saati quantum kadar ilerlet
                    proc[i].remaining_time -= quantum; // Kalan süreyi azalt
                    printf("Suresi doldu, kuyrugun sonuna atildi. (Yeni Kalan: %d)\n"
                        , proc[i].remaining_time);
                }

                // SENARYO 2: İşlem, Quantum süresinden KISA veya EŞİT sürecekse (Bitiyor)
                else {
                    time += proc[i].remaining_time; // İşlem bitene kadar saati ilerlet

                    // İstatistikleri hesapla
                    proc[i].waiting_time = time - proc[i].burst_time;
                    proc[i].turn_around_time = time; // Bitiş zamanı

                    printf("ISLEM TAMAMLANDI! (Bitis Zamani: %d)\n", time);

                    proc[i].remaining_time = 0;     // İşlemi bitir
                    completed++;                    // Biten sayacı artır
                }
            }
        }

        // Eğer tüm işlemler bitti veya henüz gelmediyse (Basitlik için burada t=0 varsaydık)
        if (idle && completed < n) {
             // Gerçek bir OS'de burada CPU "idle" moduna geçer.
             break;
        }
    }
}

int main() {
    // Örnek İşlemler (ID, Burst Time)
    // t=0 anında kuyruğa girmiş 3 işlem
    Process processes[] = {
        {1, 10, 10, 0, 0}, // P1: 10ms istiyor
        {2, 4, 4, 0, 0},   // P2: 4ms istiyor
        {3, 6, 6, 0, 0}    // P3: 6ms istiyor
    };

    int n = sizeof(processes) / sizeof(processes[0]);
    int time_quantum = 4; // Her işleme 4ms hak ver

    roundRobin(processes, n, time_quantum);

    // Sonuç Tablosu
    printf("\n--- SONUC TABLOSU ---\n");
    printf("Islem\tBurst\tWaiting\tTurnaround\n");
    float avg_wait = 0, avg_turn = 0;

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d ms\t%d ms\t%d ms\n",
               processes[i].id,
               processes[i].burst_time,
               processes[i].waiting_time,
               processes[i].turn_around_time);

        avg_wait += processes[i].waiting_time;
        avg_turn += processes[i].turn_around_time;
    }

    printf("\nOrtalama Bekleme Suresi: %.2f ms\n", avg_wait / n);
    printf("Ortalama Tamamlanma Suresi: %.2f ms\n", avg_turn / n);

    return 0;
}

