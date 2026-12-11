//
// Created by a.alansari on 11/28/2026.
//

#include "Page_Rank.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <omp.h>
#include <string>
#include <vector>

std::vector<std::string> split_line(std::string line);

Graph_Info load_graph(int file_choice) {
    std::string file_name;
    Graph_Info graph_info;
    switch (file_choice) {
        case 1:{
            file_name = "pr_s10k_100k.txt";
            break;
        }
        case 2:{
            file_name = "pr_s100k_1m.txt";
            break;
        }
        case 3:{
            file_name = "pr_s500k_5m.txt";
            break;
        }
        case 4:{
            file_name = "pr_u10k_100k.txt";
            break;
        }
        case 5:{
            file_name = "pr_u100k_1m.txt";
            break;
        }
        case 6:{
            file_name = "pr_u500k_5m.txt";
            break;
        }
        case 7:{
            file_name = "test_graph_no_dangling.txt";
            break;
        }
        default:{
            std::cout << "Please enter a number between 1-7" << std::endl;
            exit(-2);
        }
    }

    std::cout << "Parsing the following file name [" << file_name << "]..." << std::endl;
    std::ifstream file("data_sets/" + file_name);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open " << file_name << "\n";
        exit (-1);
    }

    std::string line;
    while (std::getline(file, line)) { // we read until we find the frst line without '#'
        if(line[0] == '#')
            continue; // skip the instructions lines
        else{
            break; // we found the first line containing the number of nodes and edges!
        }
    }

    std::vector<std::string> data = split_line(line);
    graph_info.N = stoi(data[0]);
    graph_info.edges_count = stoi(data[1]);

    //now that we know the size of the data set, we resize to avoid re-allocating arrays later
    graph_info.out_degree.resize(graph_info.N);
    graph_info.in_degree.resize(graph_info.N);
    graph_info.in_edges.resize(graph_info.N);

    std::cout << "Nodes count: " << graph_info.N << "\nEdges Count: " << graph_info.edges_count << std::endl;

    //going through the whole list to compute in and out degrees (how many nodes points to this node, and out of this node
    while (std::getline(file, line)) { //this will continue reading from where we last stopped
        data = split_line(line);
        int out = stoi(data[0]);
        int in = stoi(data[1]);
        graph_info.out_degree[out]++; // if the node ID is on the left side, this edge is outgoing, so we increase its out degree
        graph_info.in_degree[in]++; // same as above but for right side which is incoming
        graph_info.in_edges[in].push_back(out); // add the info of e.g. 7700 => 6
    }

    for (int node = 0; node < graph_info.N; node++) {
        if (graph_info.out_degree[node] == 0) {
            graph_info.dangling_nodes.push_back(node);
        }
    }

    return graph_info;
}

void page_rank_serial(int file_choice){
    std::cout << "Starting page rank on a single thread" << std::endl;

    Graph_Info graph_info = load_graph(file_choice);
    std::vector<double> rank(graph_info.N, 1.0 / graph_info.N); //prt (starts with 0)
    std::vector<double> new_rank(graph_info.N, 0.0); //prt+1
    double final_max_change = 0;
    int iterations_done = 0;

    double start_time = omp_get_wtime();
    // we start timing before entering the first iteration
    for(int i = 0;i < iterations; i++){

        double dangling_sum = 0.0;
        for (int k = 0; k < graph_info.dangling_nodes.size(); k++) {
            dangling_sum += rank[graph_info.dangling_nodes[k]];
        }
        double base_rank = ((1.0 - damping_factor) + (damping_factor * dangling_sum)) / graph_info.N;

        double max_diff = 0;
        for(int node = 0; node < graph_info.N; node++){
            double rank_sum = 0;
            for(int j : graph_info.in_edges[node]) {
                rank_sum += (rank[j] / graph_info.out_degree[j]);
            }
            new_rank[node] = base_rank + (damping_factor * rank_sum);
            //new_rank[node] =  ((1 - damping_factor) / graph_info.N) + (damping_factor * rank_sum); << this if no dangling

            // Track the MAXIMUM single-node rank change
            max_diff = std::max(max_diff, std::abs(new_rank[node] - rank[node]));

        }
        std::swap(rank, new_rank); // update after each iteration
        final_max_change = max_diff;
        iterations_done = i + 1;
        if(max_diff < tolerance){
            break; // we stop iterating when the graph rank starts to converge
        }
    }
    // we are done timing as soon as are out
    double end_time = omp_get_wtime();
    double elapsed = end_time - start_time;

    std::cout << "Loop stopping at iteration number: " << iterations_done << std::endl;
    std::cout << "Final maximum change: " << final_max_change << std::endl;

    int highest_rank_node_id = 0;
    double total_sum_of_ranks = rank[0];
    for(int i = 1; i < rank.size();i++){
        total_sum_of_ranks+=rank[i];
        if (rank[i] > rank[highest_rank_node_id]) {
            highest_rank_node_id = i;
        }
    }
    std::cout << "Highest Rank is node ID: " << highest_rank_node_id << " with rank: " << rank[highest_rank_node_id] << "!" << std::endl;
    std::cout << "Total sum of all ranks: " << total_sum_of_ranks << std::endl;

    // std::cout << std::fixed << std::setprecision(8);
    std::cout << "Execution Time: " << elapsed << " seconds (" << elapsed * 1000.0 << " ms)\n";


    //writing output to files so I can plot them later on excell or something
    std::string output_file_name = "output/";
    switch (file_choice) {
        case 1:{
            output_file_name += "pr_s10k_100k";
            break;
        }
        case 2:{
            output_file_name += "pr_s100k_1m";
            break;
        }
        case 3:{
            output_file_name += "pr_s500k_5m";
            break;
        }
        case 4:{
            output_file_name += "pr_u10k_100k";
            break;
        }
        case 5:{
            output_file_name += "pr_u100k_1m";
            break;
        }
        case 6:{
            output_file_name += "pr_u500k_5m";
            break;
        }
        case 7:{
            output_file_name += "testing_set";
            break;
        }
        default:{
            output_file_name += "default";
        }
    }
    output_file_name += "_single_thread.txt";

    std::ofstream file(output_file_name, std::ios::app);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open results file!\n";
    }

    // file << std::fixed << std::setprecision(8);
    file << elapsed << std::endl;
    //file << ", " << total_sum_of_ranks;
    //file << ", " << final_max_change;
    //file << ", " << iterations_done << std::endl;


    file.close();
    std::cout << "==================" << std::endl;
}

void page_rank_static(int file_choice, int threads_count) {
    std::cout << "Starting page rank [static] with threads count of: " << threads_count << std::endl;

    Graph_Info graph_info = load_graph(file_choice);
    std::vector<double> rank(graph_info.N, 1.0 / graph_info.N); //prt (starts with 0)
    std::vector<double> new_rank(graph_info.N, 0.0); //prt+1
    double final_max_change = 0;
    int iterations_done = 0;

    double start_time = omp_get_wtime();
    // we start timing before entering the first iteration
    for(int i = 0;i < iterations; i++){
        double dangling_sum = 0.0;
        for (int k = 0; k < graph_info.dangling_nodes.size(); k++) {
            dangling_sum += rank[graph_info.dangling_nodes[k]];
        }
        double base_rank = ((1.0 - damping_factor) + (damping_factor * dangling_sum)) / graph_info.N;


        double max_diff = 0;
        #pragma omp parallel for reduction(max:max_diff) schedule(static) num_threads(threads_count)
        for(int node = 0; node < graph_info.N; node++){
            double rank_sum = 0;

            for(int j : graph_info.in_edges[node]) {
                rank_sum += (rank[j] / graph_info.out_degree[j]);
            }
            new_rank[node] = base_rank + (damping_factor * rank_sum);
            //new_rank[node] =  ((1 - damping_factor) / graph_info.N) + (damping_factor * rank_sum); << this if no dangling

            // Track the MAXIMUM single-node rank change
            max_diff = std::max(max_diff, std::abs(new_rank[node] - rank[node]));

        }
        std::swap(rank, new_rank); // update after each iteration
        final_max_change = max_diff;
        iterations_done = i + 1;
        if(max_diff < tolerance){
            break; // we stop iterating when the graph rank starts to converge
        }
    }
    // we are done timing as soon as are out
    double end_time = omp_get_wtime();
    double elapsed = end_time - start_time;

    std::cout << "Loop stopping at iteration number: " << iterations_done << std::endl;
    std::cout << "Final maximum change: " << final_max_change << std::endl;

    int highest_rank_node_id = 0;
    double total_sum_of_ranks = rank[0];
    for(int i = 1; i < rank.size();i++){
        total_sum_of_ranks+=rank[i];
        if (rank[i] > rank[highest_rank_node_id]) {
            highest_rank_node_id = i;
        }
    }
    std::cout << "Highest Rank is node ID: " << highest_rank_node_id << " with rank: " << rank[highest_rank_node_id] << "!" << std::endl;
    std::cout << "Total sum of all ranks: " << total_sum_of_ranks << std::endl;

    // std::cout << std::fixed << std::setprecision(8);
    std::cout << "Execution Time: " << elapsed << " seconds (" << elapsed * 1000.0 << " ms)\n";


    //writing output to files so I can plot them later on excell or something
    std::string output_file_name = "output/";
    switch (file_choice) {
        case 1:{
            output_file_name += "pr_s10k_100k";
            break;
        }
        case 2:{
            output_file_name += "pr_s100k_1m";
            break;
        }
        case 3:{
            output_file_name += "pr_s500k_5m";
            break;
        }
        case 4:{
            output_file_name += "pr_u10k_100k";
            break;
        }
        case 5:{
            output_file_name += "pr_u100k_1m";
            break;
        }
        case 6:{
            output_file_name += "pr_u500k_5m";
            break;
        }
        case 7:{
            output_file_name += "testing_set";
            break;
        }
        default:{
            output_file_name += "default";
        }
    }
    output_file_name += "_static_"+std::to_string(threads_count)+"_threads.txt";

    std::ofstream file(output_file_name, std::ios::app);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open results file!\n";
    }

    // file << std::fixed << std::setprecision(8);
    file << elapsed << std::endl;
    //file << ", " << total_sum_of_ranks;
    //file << ", " << final_max_change;
    //file << ", " << iterations_done << std::endl;

    file.close();
    std::cout << "==================" << std::endl;
}

void page_rank_dynamic(int file_choice, int threads_count) {
    std::cout << "Starting page rank [dynamic] with threads count of: " << threads_count << std::endl;

    Graph_Info graph_info = load_graph(file_choice);
    std::vector<double> rank(graph_info.N, 1.0 / graph_info.N); //prt (starts with 0)
    std::vector<double> new_rank(graph_info.N, 0.0); //prt+1
    double final_max_change = 0;
    int iterations_done = 0;

    double start_time = omp_get_wtime();
    // we start timing before entering the first iteration
    for(int i = 0;i < iterations; i++){
        double dangling_sum = 0.0;
        for (int k = 0; k < graph_info.dangling_nodes.size(); k++) {
            dangling_sum += rank[graph_info.dangling_nodes[k]];
        }
        double base_rank = ((1.0 - damping_factor) + (damping_factor * dangling_sum)) / graph_info.N;

        double max_diff = 0;
        #pragma omp parallel for reduction(max:max_diff) schedule(dynamic, 64) num_threads(threads_count)
        for(int node = 0; node < graph_info.N; node++){
            double rank_sum = 0;
            for(int j : graph_info.in_edges[node]) {
                rank_sum += (rank[j] / graph_info.out_degree[j]);
            }
            new_rank[node] = base_rank + (damping_factor * rank_sum);
            //new_rank[node] =  ((1 - damping_factor) / graph_info.N) + (damping_factor * rank_sum); << this if no dangling

            // Track the MAXIMUM single-node rank change
            max_diff = std::max(max_diff, std::abs(new_rank[node] - rank[node]));

        }
        std::swap(rank, new_rank); // update after each iteration
        final_max_change = max_diff;
        iterations_done = i + 1;
        if(max_diff < tolerance){
            break; // we stop iterating when the graph rank starts to converge
        }
    }
    // we are done timing as soon as are out
    double end_time = omp_get_wtime();
    double elapsed = end_time - start_time;

    std::cout << "Loop stopping at iteration number: " << iterations_done << std::endl;
    std::cout << "Final maximum change: " << final_max_change << std::endl;

    int highest_rank_node_id = 0;
    double total_sum_of_ranks = rank[0];
    for(int i = 1; i < rank.size();i++){
        total_sum_of_ranks+=rank[i];
        if (rank[i] > rank[highest_rank_node_id]) {
            highest_rank_node_id = i;
        }
    }
    std::cout << "Highest Rank is node ID: " << highest_rank_node_id << " with rank: " << rank[highest_rank_node_id] << "!" << std::endl;
    std::cout << "Total sum of all ranks: " << total_sum_of_ranks << std::endl;

    // std::cout << std::fixed << std::setprecision(8);
    std::cout << "Execution Time: " << elapsed << " seconds (" << elapsed * 1000.0 << " ms)\n";


    //writing output to files so I can plot them later on excell or something
    std::string output_file_name = "output/";
    switch (file_choice) {
        case 1:{
            output_file_name += "pr_s10k_100k";
            break;
        }
        case 2:{
            output_file_name += "pr_s100k_1m";
            break;
        }
        case 3:{
            output_file_name += "pr_s500k_5m";
            break;
        }
        case 4:{
            output_file_name += "pr_u10k_100k";
            break;
        }
        case 5:{
            output_file_name += "pr_u100k_1m";
            break;
        }
        case 6:{
            output_file_name += "pr_u500k_5m";
            break;
        }
        case 7:{
            output_file_name += "testing_set";
            break;
        }
        default:{
            output_file_name += "default";
        }
    }
    output_file_name += "_dynamic_"+std::to_string(threads_count)+"_threads.txt";

    std::ofstream file(output_file_name, std::ios::app);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open results file!\n";
    }

    // file << std::fixed << std::setprecision(8);
    file << elapsed << std::endl;
    //file << ", " << total_sum_of_ranks;
    //file << ", " << final_max_change;
    //file << ", " << iterations_done << std::endl;

    file.close();
    std::cout << "==================" << std::endl;
}



std::vector<std::string> split_line(std::string line){
    std::string delimiter = " ";
    size_t pos = 0;
    std::string token;
    std::vector<std::string> data;
    while ((pos = line.find(delimiter)) != std::string::npos) {
        token = line.substr(0, pos);
        line.erase(0, pos + delimiter.length());
        data.push_back(token);
    }
    token = line.substr(0, pos);
    data.push_back(token);

    return data;
}