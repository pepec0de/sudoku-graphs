#ifndef GRAPH_T_H
#define GRAPH_T_H

#include <libs.h>

/*
    graph (N=3 case):
    1 -> { {x}, {x}, {x} -> edge } -> edge_set_t
    2 -> { {x,x}, {x,x}, {x,x} }
    3 -> { {x,x,x}, {x,x,x}, {x,x,x} }
    -> node_set_t
*/

typedef uint8_t* label_arr_t;
typedef label_arr_t* label_superset_t;
typedef label_superset_t* graph_arr;

typedef struct {
    graph_arr nodes;
    uint8_t N;
    uint8_t* available_conns;
} graph_t;

graph_t* init_graph(uint8_t N);
void print_graph(graph_t* graph);
void free_graph(graph_t* graph);

#endif