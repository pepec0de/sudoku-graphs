#include <graph_t.h>

void generar_combinaciones(int n, int k, int start, int index, int combo[]) {
    if (index == k) {
        for (int i = 0; i < k; i++) {
            printf("%d ", combo[i]);
        }
        printf("\n");
        return;
    }

    for (int i = start; i <= n - (k - index) + 1; i++) {
        combo[index] = i;
        generar_combinaciones(n, k, i + 1, index + 1, combo);
    }
}

void combinatorics(int n, int k) {
    if (k > n || k <= 0 || n <= 0) {
        printf("Parámetros inválidos.\n");
        return;
    }

    int combo[k];
    generar_combinaciones(n, k, 1, 0, combo);
}

int main() {
    int n = 5, k = 3;
    combinatorics(n, k);

    graph_t* graph = init_graph(i);
    print_graph(graph);
    free_graph(graph);

    return 0;
}