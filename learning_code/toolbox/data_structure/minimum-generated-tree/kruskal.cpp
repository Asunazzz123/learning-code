#include<iostream>
#include<vector>
#include<optional>
#include<utility>
#include<cstddef>


// 小根堆
class Edge {
private:
    std::vector<int> edge_len;

    void adjust_up(std::size_t i){
        while(i > 0){
            std::size_t parent = (i - 1)/2;
            if (edge_len[parent] <= edge_len[i]){
                break;
            }
            std::swap(edge_len[parent], edge_len[i]);
            i = parent;
        }
    }

    void adjust_down(std::size_t i){
        const std::size_t n = edge_len.size();
        while(i < n/2){
            std::size_t child = 2*i+1;
            std::size_t right = child+1;

            if (right < n && edge_len[right] < edge_len[child]){
                child = right;
            }

            if (edge_len[i] <= edge_len[child]){
                break;
            }
            std::swap(edge_len[i],edge_len[child]);
            i = child;
        }
    }


public:
    void push(int elem){
        edge_len.push_back(elem);
        adjust_up(edge_len.size() - 1);
    }
    std::optional<int> pop(){
        if (edge_len.empty()){
            return std::nullopt;
        }
        int minimum = edge_len.front();
        edge_len.front() = edge_len.back();
        adjust_down(0);
        return minimum;
    }
};



class Vertex{
private:

    void merge(){

    }

public:

};