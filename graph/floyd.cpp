//                       floyd算法及其基本操作代码
//************************ Edited by 486desu *********************//
#include<iostream>
#define MAX 0x10000
#define MAXSIZE 100
using namespace std;
typedef int VertexType;

typedef struct graph{
    VertexType vertex[MAXSIZE];
    int edge[MAXSIZE][MAXSIZE];
    int vertex_num;
    int edge_num;
}graph;

void createGraph(graph *G){
    G->vertex_num = 9;
    G->edge_num =16;
    for(int i=0;i<G->vertex_num;i++){
        G->vertex[i]=i;
    }

    for(int i=0;i<G->vertex_num;i++){
        for(int j=0;j< G->vertex_num;j++){
            if(i==j){
                G->edge[i][j]=0;
            }
            else{
                G->edge[i][j]=MAX;
            }
        }
    }
    //创建边
    G->edge[0][1] = 1; G->edge[0][2] = 5;
    G->edge[1][2] = 3; G->edge[1][3] = 7; G->edge[1][4] = 5;
    G->edge[2][4] = 1; G->edge[2][5] = 7;
    G->edge[3][4] = 2; G->edge[3][6] = 3;
    G->edge[4][5] = 3; G->edge[4][6] = 6; G->edge[4][7] = 9;
    G->edge[5][7] = 5;
    G->edge[6][7] = 2; G->edge[6][8] = 7;
    G->edge[7][8] = 4;
    for(int i=0;i<G->vertex_num;i++){
       for(int j=i;j<G->vertex_num;j++){
           G->edge[j][i]=G->edge[i][j];
           //cout<<G->edge[i][j]<<" ";
       }
      // cout<<endl;
    }//
}

void floyd(graph *G){
    int path[G->vertex_num][G->vertex_num];//存放i到j的下一个节点
    int distance[G->vertex_num][G->vertex_num];//存放i到j的最短距离
    //初始化
    for(int i=0;i<G->vertex_num;i++){
        for(int j=0;j<G->vertex_num;j++){
            path[i][j]=j;//直达
            distance[i][j]=G->edge[i][j];
        }
    }

    //三层循环，floyd算法
    for(int i=0;i<G->vertex_num;i++){
        for(int j=0;j<G->vertex_num;j++){
            for(int k=0;k<G->vertex_num;k++){
                //如果i作为中转点能够使两点之间距离更短，则更新
                if(distance[j][k]>distance[j][i]+distance[i][k]){
                    distance[j][k]=distance[j][i]+distance[i][k];
                    path[j][k]=path[j][i];
                }
            }
        }
    }
    //打印结果
    for(int i=0;i<G->vertex_num;i++){
        for(int j=0;j<G->vertex_num;j++){
            cout<<"v"<<i<<"->"<<"v"<<j<<" : "<<distance[i][j];
            cout<<endl;
            int k=path[i][j];
            cout<<i;
            while(k!=j){
                cout<<"->"<<k<<" ";
                k=path[k][j];
            }
            cout<<" ->"<<j;
            cout<<endl;
        }
        cout<<endl;
    }

}
int main(){
    graph G;
    createGraph(&G);
    floyd(&G);
    return 0;
}