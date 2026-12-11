//
// Created by a.alansari on 11/27/2026.
//


#include <iostream>
#include <fstream>
#include <vector>
#include "Page_Rank.h"
#include <iomanip>

std::vector<std::string> split_line(std::string line);

void full_test() {
    int file_choice = 1;
    while (file_choice < 7) {
        constexpr int runs = 5;
        for (int i = 0; i < runs; i++)
            page_rank_serial(file_choice);


        for (int i = 0; i < runs; i++)
            page_rank_static(file_choice,1);
        for (int i = 0; i < runs; i++)
            page_rank_static(file_choice,2);
        for (int i = 0; i < runs; i++)
            page_rank_static(file_choice,4);
        for (int i = 0; i < runs; i++)
            page_rank_static(file_choice,8);
        for (int i = 0; i < runs; i++)
            page_rank_static(file_choice,16);
        for (int i = 0; i < runs; i++)
            page_rank_static(file_choice,24);



        for (int i = 0; i < runs; i++)
            page_rank_dynamic(file_choice,1);
        for (int i = 0; i < runs; i++)
            page_rank_dynamic(file_choice,2);
        for (int i = 0; i < runs; i++)
            page_rank_dynamic(file_choice,4);
        for (int i = 0; i < runs; i++)
            page_rank_dynamic(file_choice,8);
        for (int i = 0; i < runs; i++)
            page_rank_dynamic(file_choice,16);
        for (int i = 0; i < runs; i++)
            page_rank_dynamic(file_choice,24);

        file_choice++;
    }

}

int main(int argc, char* argv[]) {
    int choice;
    int thread_count;
    START:
    std::cout << "What do you want to do?" << std::endl;
    std::cout << "[1] : Full test." << std::endl;
    std::cout << "[2] : Specific experiment." << std::endl;
    std::cout << "Choice : ";

    std::cin >> choice;
    if (choice < 1 || choice > 2) {
        std::cout << "Please enter a number between 1-2..." << std::endl;
        goto START;
    }

    if (choice == 1) {
        full_test();
        exit(0);
    }
    else {
        choice = 0;
        int thread_count;
        int type;
        int file;

        std::cout << "Static or Dynamic scheduling?" << std::endl;
        std::cout << "[1] : Static" << std::endl;
        std::cout << "[2] : Dynamic." << std::endl;
        std::cout << "Choice : ";
        std::cin >> type;
        if (type < 1 || type > 2) {
            std::cout << "Please enter a number between 1-2..." << std::endl;
            goto START;
        }
        std::cout << "How many threads?" << std::endl;
        std::cin >> thread_count;
        if (thread_count < 0) {
            std::cout << "Please enter a number above 0..." << std::endl;
            goto START;
        }
        std::cout << "Which data set?" << std::endl;
        std::cout << "[1] : Skewed - 10k nodes - 100k Edges." << std::endl;
        std::cout << "[2] : Skewed - 100k nodes - 1m Edges." << std::endl;
        std::cout << "[3] : Skewed - 500k nodes - 5m Edges." << std::endl;
        std::cout << "[4] : Uniform - 10k nodes - 100k Edges." << std::endl;
        std::cout << "[5] : Uniform - 100k nodes - 1m Edges." << std::endl;
        std::cout << "[6] : Uniform - 500k nodes - 5m Edges." << std::endl;
        std::cout << "[7] : Test set." << std::endl;
        std::cout << "Choice : ";
        std::cin >> file;
        if (file < 1 || file > 7) {
            std::cout << "Please enter a number between 1-7" << std::endl;
            goto START;
        }
        if (type == 1) {
            page_rank_static(file, thread_count);
        }else {
            page_rank_dynamic(file, thread_count);
        }
    }


}
