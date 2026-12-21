#ifndef ISOMORPHISM_H
#define ISOMORPHISM_H

#include <graph.h>

int_set_t compareSet(GraphSet* graph_set);
bool areEqualAdjm(adjm_t a1, adjm_t a2);
uint64_t hashCode(GraphSet* graph_set, int_set_t idx);
int_set_t compareEqualSet(GraphSet* graph_set);
void take_mat_at(uint8_t curr_etiqueta, GraphSet* graph_set, uint8_t matriz[N][N], adjm_t a1);
bool areEqualEdges(uint8_t m1[N][N], uint8_t m2[N][N]);
bool areEqualGraph(GraphSet* graph_set, int_set_t idx1, int_set_t idx2);

#endif // ISOMORPHISM_H