#include <isomorphism.h>

IndexSet_t* initIndexSet(int_set_t size) {
    IndexSet_t* index_set = malloc(sizeof(IndexSet_t));
    index_set->indices = malloc(size * sizeof(uint8_t));
    index_set->n_uniques = 0;
    index_set->size = size;
    return index_set;
}

void freeIndexSet(IndexSet_t* index_set) {
    if (index_set == NULL)
        return;

    if (index_set->indices != NULL)
        free(index_set->indices);

    free(index_set);
}

uint64_t hashCode(AdjSet_t* adj_set, int_set_t idx) {
    return hashCodeAdjm(adj_set, adj_set->solutions[idx]);
}

uint64_t hashCodeAdjm(AdjSet_t* adj_set, adjm_t adjm) {
    uint64_t code = 1;
    
    uint64_t edge_mult;
    // TODO: code hashCode func to check isomorphism between graphs
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        edge_mult = 1;
        for (uint8_t j = 0; j < GRAPH_ORDER; ++j) {
            if (adjm[i][j])
                edge_mult *= (adj_set->labels[j]); // or edge_mult = += (adj_set->labels[j])
        }
        // original idea: 
        //code += edge_mult; | edge_mult = 0; 
        //better:
        code += edge_mult;
    }
    
    return code;
}

int_set_t compareSet_by_adjacency_matrix(AdjSet_t* adj_set) {
    int_set_t n_uniques = 0;
    bool is_unique;

    for (int_set_t i = 0; i < adj_set->n_solutions; ++i) {
        is_unique = true;

        for (int_set_t j = 0; j < i; ++j) {
            if (areEqualAdjm(adj_set->solutions[i], adj_set->solutions[j])) {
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

// Check isomorphism between graphs
IndexSet_t* compareSet_by_graph(AdjSet_t* adj_set) {
    IndexSet_t* index_set = initIndexSet(adj_set->n_solutions);
    bool is_unique;

    for (int_set_t i = 0; i < adj_set->n_solutions; ++i) {
        is_unique = true;

        for (int_set_t j = 0; j < i; ++j) {
            if (areEqualGraph(adj_set, i, j)) {
                is_unique = false;
                break;
            }
        }
        if (is_unique)
            index_set->indices[index_set->n_uniques++] = i;
    }

    return index_set;
}

void take_mat_at(uint8_t curr_etiqueta, AdjSet_t* adj_set, uint8_t matriz[N][N], adjm_t a1) {
    // Initialize matriz with -1
    for (uint8_t i = 0; i < N; ++i)
            for (uint8_t j = 0; j < N; ++j)
                matriz[i][j] = -1;

    /*
        Input example: (N=3) take_mat_at(2, adj_set, mat, adj_matrix)

        Output example: mat =
        {
            1st 2 -> {3, 3, -1},
            2nd 2 -> {3, 3, -1},
            3rd 2 -> {3, 3, -1}
        }
    */
    uint8_t c1 = 0;
    for (uint8_t i = 0; i < GRAPH_ORDER; ++i) {
        if (adj_set->labels[i] == curr_etiqueta) {
            // Store the nodes connected to cell(i) in matriz[c1]
            uint8_t c2 = 0;
            for (uint8_t j = 0; j < GRAPH_ORDER; ++j) {
                if (a1[i][j]) {
                    matriz[c1][c2++] = adj_set->labels[j];
                    //printf("c2 = %d, matriz[c1][c2++] = adj_set->labels[j] = %d\n", c2-1, adj_set->labels[j]);
                }
                if (c2 == curr_etiqueta)
                    break;
            }
            bubble_sort(matriz[c1], N, NULL);
            ++c1;
        }
    }
}

// Auxiliary function of areEqualGraph to check if two edges are equal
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

bool areEqualGraph(AdjSet_t* adj_set, int_set_t idx1, int_set_t idx2) {

    uint8_t matriz1[N][N], matriz2[N][N];

    bool equal;

    for (uint8_t curr_etiqueta = 1; curr_etiqueta <= N; ++curr_etiqueta) {

        take_mat_at(curr_etiqueta, adj_set, matriz1, adj_set->solutions[idx1]);
        take_mat_at(curr_etiqueta, adj_set, matriz2, adj_set->solutions[idx2]);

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

bool _areEqualGraph(AdjSet_t* adj_set, adjm_t a1, adjm_t a2) {
    bool equal;

    uint8_t matriz1[N][N], matriz2[N][N];

    for (uint8_t curr_etiqueta = 1; curr_etiqueta <= N; ++curr_etiqueta) {

        take_mat_at(curr_etiqueta, adj_set, matriz1, a1);
        take_mat_at(curr_etiqueta, adj_set, matriz2, a2);

        equal = areEqualEdges(matriz1, matriz2);

        if (!equal)
            return false;
    }

    return true;
}
