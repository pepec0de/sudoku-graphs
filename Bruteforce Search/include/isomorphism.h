#ifndef ISOMORPHISM_H
#define ISOMORPHISM_H

#include <adjacency_matrix_search.h>

typedef struct {
    AdjSet_t* adj_set;
    int_set_t* indices;
    int_set_t n_uniques;
    int_set_t size;
} IndexSet_t;

IndexSet_t* initIndexSet(int_set_t size);
void freeIndexSet(IndexSet_t* index_set);
uint64_t hashCode(AdjSet_t* adj_set, int_set_t idx);
uint64_t hashCodeAdjm(AdjSet_t* adj_set, adjm_t adjm);
int_set_t compareSet_by_adjacency_matrix(AdjSet_t* adj_set);
bool areEqualAdjm(adjm_t a1, adjm_t a2);
IndexSet_t* compareSet_by_graph(AdjSet_t* adj_set);
void take_mat_at(uint8_t curr_etiqueta, AdjSet_t* adj_set, uint8_t matriz[N][N], adjm_t a1);
bool areEqualEdges(uint8_t m1[N][N], uint8_t m2[N][N]);
bool areEqualGraph(AdjSet_t* adj_set, int_set_t idx1, int_set_t idx2);
bool _areEqualGraph(AdjSet_t* adj_set, adjm_t a1, adjm_t a2);


#endif // ISOMORPHISM_H