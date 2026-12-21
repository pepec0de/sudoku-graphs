#ifndef GRAPH_T_H
#define GRAPH_T_H

#include <commons.h>

typedef struct graph_node {
    uint8_t label;
    struct graph_node** adjacent_list;
} graph_node_t;

typedef struct {
    graph_node_t** nodes;
    graph_node_t** root_nodes;
    uint8_t n_roots;
} graph_t;

void freeGraph(graph_t* graph);

uint8_t nodeIndex(const graph_t* graph, const graph_node_t* node);
void printNode(const graph_t* graph, uint8_t idx);
void printGraphTest(const graph_t* graph);

graph_t* buildGraph(adjm_t adjacency_matrix, uint8_t labels[GRAPH_ORDER]);
void visitNode(graph_node_t* current_node,
    uint8_t pos,
    graph_node_t** nodes,
    bool* visited,
    uint8_t* adjacent_list_lengths,
    adjm_t adjacency_matrix,
    uint8_t labels[GRAPH_ORDER]);
uint8_t* getLabelNodePositions(uint8_t label, uint8_t labels[GRAPH_ORDER]);
uint8_t* getAdjacentNodes(graph_node_t* current_node,
    uint8_t pos,
    adjm_t adjacency_matrix,
    uint8_t* adjacent_positions,
    uint8_t labels[GRAPH_ORDER]);

#endif // GRAPH_T_H