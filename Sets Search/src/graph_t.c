#include <graph_t.h>

graph_t* init_graph(uint8_t N) {
    graph_t* graph = malloc(sizeof(graph_t));

    graph->N = N;

    graph->nodes = malloc(sizeof(graph_arr) * N);
    graph->available_conns = malloc(sizeof(uint8_t) * N);

    for (uint8_t i = 0; i < N; ++i) {
        graph->nodes[i] = malloc(sizeof(label_superset_t) * N);
        for (uint8_t j = 0; j < N; ++j) {
            graph->nodes[i][j] = malloc(sizeof(uint8_t) * (i+1) );

            for (uint8_t k = 0; k < (i+1); ++k)
                graph->nodes[i][j][k] = 0;
        }

        graph->available_conns[i] = N * (i + 1);
    }

    return graph;
}

void print_graph(graph_t* graph) {
    uint8_t N = graph->N;

    for (uint8_t node = 1; node <= N; ++node) {
        printf("%d -> {", node);

        for (uint8_t i = 0; i < N; ++i) {
            printf("{");
            for (uint8_t j = 0; j < node; ++j) {
                printf("%d", graph->nodes[node-1][i][j]);
                if (j != node-1)
                    printf(", ");
            }
            printf("}");
            if (i != N-1)
                printf(", ");
        }
        printf("}\n");
    }
}

void free_graph(graph_t* graph) {
    uint8_t N = graph->N;

    for (uint8_t i = 0; i < N; ++i) {
        for (uint8_t j = 0; j < N; ++j) {
            free(graph->nodes[i][j]);
            graph->nodes[i][j] = NULL;
        }
        free(graph->nodes[i]);
        graph->nodes[i] = 0;
    }

    free(graph->available_conns);

    free(graph->nodes);
    free(graph);
}