#include <iostream>
#include <vector>

// Remember: `(*p).data = p->data`

struct MGraph{
    std::vector<std::vector<int>> Nmatrix;
    int vertexNum;
};

int printKVertices(const MGraph &G){
    int num = 0;
    for (int i = 0; i < G.vertexNum; i++){
        int outdeg = 0;
        int indeg = 0;
        for (int j = 0; j < G.vertexNum; j++){
            outdeg += G.Nmatrix[i][j];
            indeg += G.Nmatrix[j][i];
        }
        if (outdeg > indeg){
            num ++;
        }
    }
    return num;
}

int main(){
    std::vector<std::vector<int>> a = {{0,1,1},{1,0,0},{1,0,0}};
    MGraph G = MGraph{a,2};
    int res = printKVertices(G);
    std::cout << a[1][0] << '\n';
    std::cout << res << '\n';
}




