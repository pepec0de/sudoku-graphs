#include <isomorphism.h>
#include <graph.h>

int_set_t compareSet(GraphSet* graph_set) {
    int_set_t n_uniques = 0;
    bool is_unique;

    for (int_set_t i = 0; i < graph_set->n_solutions; ++i) {
        is_unique = true;

        for (int_set_t j = 0; j < i; ++j) {
            if (areEqualAdjm(graph_set->solutions[i], graph_set->solutions[j])) {
                is_unique = false;
                break;
            }
        }

        if (is_unique)
            ++n_uniques;
    }

    return n_uniques;
}

bool areEqualAdjm(adjm_t a1, adjm_t a2) {
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i)
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j)
            if (a1[i][j] != a2[i][j])
                return false;

    return true;
}

uint64_t hashCode(GraphSet* graph_set, int_set_t idx) {
    uint64_t code = 1;
    adjm_t graph;
    memcpy(graph, graph_set->solutions[idx], sizeof(adjm_t));
    uint64_t edge_mult;
    // TODO: code hashCode func to check isomorphism between graphs
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        edge_mult = 1;
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j) {
            if (graph[i][j])
                edge_mult *= (graph_set->labels[j]); // or edge_mult = += (graph_set->labels[j])
        }
        // original idea: 
        //code += edge_mult; | edge_mult = 0; 
        //better:
        code += edge_mult;
    }
    
    return code;
}

// Check isomorphism between graphs
int_set_t compareEqualSet(GraphSet* graph_set) {
    int_set_t n_uniques = 0;//, hash_i, hash_j;
    bool is_unique;

    for (int_set_t i = 0; i < graph_set->n_solutions; ++i) {
        is_unique = true;

        for (int_set_t j = 0; j < i; ++j) {
            
            if (areEqualGraph(graph_set, i, j)) {
                printf("NOT UNIQUES (areEqualGraph) %d == %d, hashCodes: %ld == %ld\n", i, j, hashCode(graph_set, i), hashCode(graph_set, j));
            //hash_i = hashCode(graph_set, i);
            //hash_j = hashCode(graph_set, j); 
            //if (hash_i == hash_j) {
                is_unique = false;
                //printf("NOT UNIQUES (hashCodes) %d == %d\n", hash_i, hash_j);
                break;
            }
        }
        if (is_unique) {
            ++n_uniques;
            printf("Unique %d (graph_set position %d), hashCode = %ld\n", n_uniques, i, hashCode(graph_set, i));
            printGraph(graph_set->solutions[i], graph_set);
        }
    }

    return n_uniques;
}

void take_mat_at(uint8_t curr_etiqueta, GraphSet* graph_set, uint8_t matriz[N][N], adjm_t a1) {
    for (uint8_t i = 0; i < N; ++i)
            for (uint8_t j = 0; j < N; ++j)
                matriz[i][j] = -1;

    uint8_t c1 = 0;
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        if (graph_set->labels[i] == curr_etiqueta) {
            // Store the nodes connected to cell(i) in matriz[c1]
            uint8_t c2 = 0;
            for (uint8_t j = 0; j < GRAPH_ORDER; ++j) {
                if (a1[i][j]) {
                    matriz[c1][c2++] = graph_set->labels[j];
                    //printf("c2 = %d, matriz[c1][c2++] = graph_set->labels[j] = %d\n", c2-1, graph_set->labels[j]);
                }
                if (c2 == curr_etiqueta)
                    break;
            }
            bubble_sort(matriz[c1], N, NULL);
            ++c1;
        }
    }
}

bool areEqualEdges(uint8_t m1[N][N], uint8_t m2[N][N]) {
    
    bool found;
    for (uint8_t i = 0; i < N; ++i) {
        found = false;
        for (uint8_t j = 0; j < N; ++j) {
            bool equal = true;
            for (uint8_t k = 0; k < N; ++k) {
                if (m1[i][k] != m2[j][k]) {
                    equal = false;
                    break;
                }

                if (m2[i][k] != m1[j][k]) {
                    equal = false;
                    break;
                }
            }

            if (equal) {
                found = true;
                break;
            }
        }

        if (!found)
            return false;
    }

    return true;
}

bool areEqualGraph(GraphSet* graph_set, int_set_t idx1, int_set_t idx2) {

    uint8_t matriz1[N][N], matriz2[N][N];

    bool equal;

    for (uint8_t curr_etiqueta = 1; curr_etiqueta <= N; ++curr_etiqueta) {

        take_mat_at(curr_etiqueta, graph_set, matriz1, graph_set->solutions[idx1]);
        take_mat_at(curr_etiqueta, graph_set, matriz2, graph_set->solutions[idx2]);

        equal = areEqualEdges(matriz1, matriz2);
        
        /*
        if (equal)
        printf("Equal mats:\n");
        else 
        printf("NOT Equal mats:\n");
        printf("Matriz1 = \n");
        for (uint8_t i = 0; i < N; ++i) {
            for (uint8_t j = 0; j < N; ++j)
                printf("%d, ", matriz1[i][j]);
            printf("\n");
        }
        printf("Matriz2 = \n");
        for (uint8_t i = 0; i < N; ++i) {
            for (uint8_t j = 0; j < N; ++j)
                printf("%d, ", matriz2[i][j]);
            printf("\n");
        }
        */

        if (!equal)
            return false;
    }

    return true;
}
