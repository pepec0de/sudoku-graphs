#ifndef ADJACENCY_MATRIX_SEARCH_H
#define ADJACENCY_MATRIX_SEARCH_H

#include <commons.h>
#include <binaryseq.h>

typedef uint32_t int_set_t;
typedef struct {
    sudoku_t sudoku;
    adjm_t* solutions;
    int_set_t n_solutions;
    int_set_t solutions_size;
    uint8_t labels[GRAPH_ORDER];
    uint8_t k_bits_vct[GRAPH_ORDER-1];
    // Se omite el ultimo nodo -> no tiene nada a su izquierda
} AdjSet_t;

AdjSet_t* init_adjacency_set(sudoku_t sudoku);
void freeAdjSet(AdjSet_t* adj_set);
void searchGraphs(adjm_t graph, AdjSet_t* adj_set, uint8_t start, bool verbose);
void search_ordered_fill(AdjSet_t* adj_set, bool verbose);
void __search_ordered_fill(adjm_t graph, AdjSet_t* adj_set, uint8_t* sorted_idxs, uint8_t idx, bool verbose);
void apply_binary_seq(adjm_t graph, AdjSet_t* adj_set, bool* bin_seq, uint8_t idx);
void set(adjm_t graph, uint8_t i, uint8_t j, bool x);
void printAdjm(adjm_t graph, AdjSet_t* graph_data);
void cleanAdjm(adjm_t a1);
void printJson(AdjSet_t* adj_set);
void printGraphJson(adjm_t graph, AdjSet_t* adj_set, int_set_t idx);
bool isComplete(adjm_t graph, AdjSet_t* adj_set);

#endif