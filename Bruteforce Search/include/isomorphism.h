#ifndef ISOMORPHISM_H
#define ISOMORPHISM_H

#include <adjacency_matrix_search.h>

int_set_t compareSet(AdjSet_t* adj_set);
bool areEqualAdjm(adjm_t a1, adjm_t a2);
uint64_t hashCode(AdjSet_t* adj_set, int_set_t idx);
int_set_t compareEqualSet(AdjSet_t* adj_set);
void take_mat_at(uint8_t curr_etiqueta, AdjSet_t* adj_set, uint8_t matriz[N][N], adjm_t a1);
bool areEqualEdges(uint8_t m1[N][N], uint8_t m2[N][N]);
bool areEqualGraph(AdjSet_t* adj_set, int_set_t idx1, int_set_t idx2);

#endif // ISOMORPHISM_H