//                       dijkstra算法及其基本操作代码
//************************ Edited by 486desu *********************//
#include<iostream>

#define MAXSIZE 100
#define MAXEDGE 200
#define MAX 0x10000 //用于表示“无穷大”的值
using namespace std;
typedef int VertexType;
typedef int EdgeType;

typedef struct graph{
    VertexType vertex[MAXSIZE];
    EdgeType edge[MAXSIZE][MAXSIZE];
    int vertex_num;
    int edge_num;
}graph;

void createGraph(graph *G){
    //初始化
    G->vertex_num =9;
    G->edge_num = 16;
    for(int i=0;i<G->vertex_num;i++){
        G->vertex[i]=i;
    }
    for(int i=0;i<G->vertex_num;i++){
        for(int j=0;j<G->vertex_num;j++){
            if(i==j){
                G->edge[i][j]=0;
            }
            else{
                G->edge[i][j]=MAX;
            }
        }
    }
    //填入边
    G->edge[0][1] = 1;
    G->edge[0][2] = 5;
    G->edge[1][2] = 3;
    G->edge[1][3] = 7;
    G->edge[1][4] = 5;
    G->edge[2][4] = 1;
    G->edge[2][5] = 7;
    G->edge[3][4] = 2;
    G->edge[3][6] = 3;
    G->edge[4][5] = 3;
    G->edge[4][6] = 6;
    G->edge[4][7] = 9;
    G->edge[5][7] = 5;
    G->edge[6][7] = 2;
    G->edge[6][8] = 7;
    G->edge[7][8] = 4;
    for(int i=0;i<G->vertex_num;i++){
        for(int j=i;j<G->vertex_num;j++){
            G->edge[j][i]=G->edge[i][j];
            //cout<<G->edge[i][j]<<" ";
        }
       // cout<<endl;
    }//
    return;

}
void dijkstra(graph *G,int *dist,int *path,int v0){
    int final[G->vertex_num];
    //初始化第一轮，以v0为起点
    for(int i=0;i<G->vertex_num;i++){
        dist[i]=G->edge[v0][i];
        if(dist[i]<MAX){
            path[i]=v0;
        }
        else{
            path[i]=-1;//目前无前驱
        }
        final[i]=0;
    }
    final[v0]=1;//v0已经知道，加入final
    path[v0]=v0;
    //迪杰斯特拉算法，执行vertex_num-1轮
    for(int k=0;k<G->vertex_num-1;k++){
        int min,idx;
        min=MAX;
        for(int i=0;i<G->vertex_num;i++){//查找现有最短
            if(final[i]!=1 && dist[i]<min){
                idx=i;
                min=dist[i];
            }
        }
        final[idx]=1;
        //更新dist和path
        for(int i=0;i<G->vertex_num;i++){
            if(final[i]!=1 && G->edge[idx][i]+dist[idx]<dist[i]){
                dist[i]=G->edge[idx][i]+dist[idx];
                path[i]=idx;
            }
        }
    }
    return;
}

void printGraph(graph *G,int *dist,int *path,int v0){
    cout<<"逆序打印 : "<<endl;
    for(int i=0;i<G->vertex_num;i++){
        int now=path[i];
        cout<<dist[i]<<" : ";
        cout<<"v"<<now<<" ";
        while(now!=v0){
            now=path[now];
            cout<<"v"<<now<<" ";
        }
        cout<<endl;
    }
    return;
}
int main(){
    graph G;
    int dist[MAXSIZE];
    int path[MAXSIZE];
    createGraph(&G);
    dijkstra(&G,dist,path,0);
    printGraph(&G,dist,path,0);
    return 0;
}