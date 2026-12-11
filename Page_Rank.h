//
// Created by a.alansari on 11/28/2026.
//

#ifndef COE_OPENMP_PROJECT_PAGE_RANK_H
#define COE_OPENMP_PROJECT_PAGE_RANK_H
#include <vector>


inline int iterations = 200;
inline double damping_factor = 0.85;
inline double tolerance = 1e-6;

struct Graph_Info {
    int N;
    int edges_count;
    std::vector<int> in_degree; // we probably don't need this
    std::vector<std::vector<int>> in_edges; // we probably don't need this
    std::vector<int> out_degree;

    //those sets we have doesn't require this, but for the sake of completion, I did implement this.
    std::vector<int> dangling_nodes;
};

void page_rank_serial(int file_choice);
void page_rank_dynamic(int file_choice, int threads_count);
void page_rank_static(int file_choice, int threads_count);


#endif //COE_OPENMP_PROJECT_PAGE_RANK_H
