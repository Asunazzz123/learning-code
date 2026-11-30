#include <iostream>
#include <vector>

struct MGraph{
    std::vector<std::vector<int>> Nmatrix;
    int vertexNum;
};



bool hasUniqueTopologicalOrder(const MGraph &G){
    std::vector<int> indeg(G.vertexNum);
    for (int i = 0; i < G.vertexNum; i++){
        for (int j = 0; j < G.vertexNum; j++){
            indeg[i] += G.Nmatrix[j][i];
        }
    }
    for (int processed = 0; processed < G.vertexNum; processed++){
        int index = -1;
        for (int i = 0; i < G.vertexNum; i++){
            if (indeg[i] == 0){
                if (index != -1){
                    return false;
                }
                index = i;
            }
        }
        if (index == -1){
            return false;
        }
        indeg[index] = -1;
        for (int j = 0; j < G.vertexNum; j++){
            indeg[j] -= G.Nmatrix[index][j];
        }
    }
    return true;
}
