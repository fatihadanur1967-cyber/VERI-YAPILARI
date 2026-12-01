#include <stdio.h>
#define MAX 6

int adj[MAX][MAX] = {0};


void kenarEkle(int u, int v) {
    if (u < 0 || u >= MAX || v < 0 || v >= MAX) {
        printf("Gecersiz dugum: (%d, %d)\n", u, v);
        return;
    }
    adj[u][v] = 1;
    adj[v][u] = 1;
}


void BFS(int baslangic) {
    int ziyaretEdildi[MAX] = {0};
    int queue[MAX], front = 0, rear = 0;
    int u, v;

    if (baslangic < 0 || baslangic >= MAX) {
        printf("Gecersiz baslangic dugumu!");
        return;
    }

    ziyaretEdildi[baslangic] = 1;
    queue[rear++] = baslangic;            

    while (front < rear) {                
        u = queue[front++];               
        printf("%d ", u);

        for (v = 0; v < MAX; v++) {
            if (adj[u][v] == 1 && !ziyaretEdildi[v]) {
                ziyaretEdildi[v] = 1;
                queue[rear++] = v;      
            }
        }
    }
}

/* Ozyinelemeli (recursive) DFS */
void DFS(int dugum, int ziyaretEdildi[]) {
    int v;

    ziyaretEdildi[dugum] = 1;
    printf("%d ", dugum);

    for (v = 0; v < MAX; v++) {
        if (adj[dugum][v] == 1 && !ziyaretEdildi[v]) {
            DFS(v, ziyaretEdildi);
        }
    }
}

int main(void) {
    int ziyaret[MAX] = {0};

    kenarEkle(0, 1); kenarEkle(0, 2); kenarEkle(0, 4);
    kenarEkle(1, 4); kenarEkle(2, 3); kenarEkle(2, 4);
    kenarEkle(2, 5); kenarEkle(3, 4); kenarEkle(3, 5);
    kenarEkle(4, 5);

    printf("BFS Ciktisi (Baslangic 0): ");
    BFS(0);

    printf("\nDFS Ciktisi (Baslangic 0): ");
    DFS(0, ziyaret);

    printf("\n");
    return 0;
}