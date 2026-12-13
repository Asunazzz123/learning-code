#include <iostream>
#include <vector>



struct MGraph
{
    int numVertices;
    int numEdges;
    std::vector<std::vector<int>> Edge;
};

int uniquely(const MGraph &G){
    std::vector<int> indeg(G.numVertices,0);

    for (int i = 0; i < G.numVertices; i++){
        for (int j = 0; j < G.numVertices; j++){
            indeg[j] += G.Edge[i][j];
        }
    }

    for (int i = 0; i < G.numVertices; i++){
        int index = -1;
        for (int j = 0; j < G.numVertices; j++){
            if (indeg[j] == 0){
                if (index != -1){
                    return false;
                }
                index = i;
            }
            if(index == -1){
                return false;
            }
            indeg[index] = -1;


            for (int j = 0; j < G.numVertices; j++){
                indeg[j] -= G.Edge[index][j];
            }
        }
    }

    return 1;
}






