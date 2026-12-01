#include <stdio.h>
#include <limits.h>
#define V 6


int enKucukMesafe(int mesafe[], int kesinlesen[]) {
    int min = INT_MAX, min_indis = -1;
    int v;

    for (v = 0; v < V; v++) {
        if (!kesinlesen[v] && mesafe[v] < min) {
            min = mesafe[v];
            min_indis = v;
        }
    }
    return min_indis;
}

void dijkstra(int graf[V][V], int baslangic) {
    int mesafe[V];
    int kesinlesen[V];
    char isimler[V] = {'A', 'B', 'C', 'D', 'E', 'Z'};
    int i, adim, u, v;

    if (baslangic < 0 || baslangic >= V) {
        printf("Gecersiz baslangic dugumu!\n");
        return;
    }

    
    for (i = 0; i < V; i++) {
        mesafe[i] = INT_MAX;
        kesinlesen[i] = 0;
    }
    mesafe[baslangic] = 0;

    
    for (adim = 0; adim < V; adim++) {
        u = enKucukMesafe(mesafe, kesinlesen);
        if (u == -1) {
            break;   
        }
        kesinlesen[u] = 1;

        
        for (v = 0; v < V; v++) {
            if (!kesinlesen[v] && graf[u][v] != 0 &&
                mesafe[u] != INT_MAX &&
                mesafe[u] + graf[u][v] < mesafe[v]) {
                mesafe[v] = mesafe[u] + graf[u][v];
            }
        }
    }

    printf("Dugum \t En Kisa Maliyet (A'dan)\n");
    for (i = 0; i < V; i++) {
        if (mesafe[i] == INT_MAX) {
            printf("%c \t Ulasilamaz\n", isimler[i]);
        } else {
            printf("%c \t %d\n", isimler[i], mesafe[i]);
        }
    }
}

int main(void) {
    
    int graf[V][V] = {
        {0, 4, 2, 0, 0, 0},   
        {4, 0, 1, 5, 0, 0},   
        {2, 1, 0, 8, 10, 0},  
        {0, 5, 8, 0, 2, 6},   
        {0, 0, 10, 2, 0, 3},  
        {0, 0, 0, 6, 3, 0}    
    };

    dijkstra(graf, 0);
    return 0;
}