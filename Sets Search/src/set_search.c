#include <set_search.h>

bool set_search(graph_t* graph) {
    uint8_t N = graph->N;
    uint8_t* n_supersets = malloc(sizeof(uint8_t));
    for (uint8_t curr_node = 1; curr_node <= N; ++curr_node) {

        uint8_t** edge_supersets = compute_edge_supersets(graph, curr_node, n_supersets);
    }
    return 1;
}

/*
    Funcion que calcula el conjunto de supersets para un nodo 'curr_node' en el grafo 'graph'.

    Ejemplo:
    graph -> vacio { {0}, ... {0,0,...0} }

    available_conns = {3 (1), 6 (2), 9 (3)}

    -> compute_edge_supersets(graph, 1, n)
    Resultado:
    {{2},{2},{2}}
    {{2},{2},{3}}
    {{2},{3},{3}}
    {{3},{3},{3}}

    {2,2,2}
    {2,2,3}
    {2,3,3}
    {3,3,3}
*/
uint8_t** compute_edge_supersets(graph_t* graph, uint8_t curr_node, uint8_t* n_supersets) {
    return 0;
}

bool add_edge_set_to_node(graph_t* graph, uint8_t node, uint8_t* edge_set) {
    return 1;
}