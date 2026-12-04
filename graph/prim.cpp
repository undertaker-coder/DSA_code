//                       prim算法及其基本操作代码
//************************ Edited by 486desu *********************//
#include<iostream>
#define MAX 100
#define LONG 0x7fffffff
using namespace std;
typedef char VertexType;

typedef struct graph{
    VertexType vertex[MAX];
    int edge[MAX][MAX];
    int vertex_num;
    int edge_num;
}graph;

void createGraph(graph *G){
    G->vertex_num=9;
    G->edge_num=15;
    //初始化顶点
    for(int i=0;i<G->vertex_num;i++){
        G->vertex[i]='A'+i;
    }
    //初始化邻接矩阵
    for(int i=0;i<G->vertex_num;i++){
        for(int j=0;j<G->vertex_num;j++){
            if(i==j){
                G->edge[i][j]=0;
            }
            else{
                G->edge[i][j]=LONG;
            }
        }
    }
    //输入各个边的权值
    G->edge[0][1]=10;G->edge[0][5]=11;
    G->edge[1][2]=18;G->edge[1][6]=16;G->edge[1][8]=12;
    G->edge[2][3]=22;G->edge[2][8]=8;
    G->edge[3][4]=20;G->edge[3][6]=24;
    G->edge[3][7]=16;G->edge[3][8]=21;
    G->edge[4][5]=26;G->edge[4][7]=7;
    G->edge[5][6]=17;G->edge[6][7]=19;
    //对称赋值
    for(int i=0;i<G->vertex_num;i++){
        for(int j=i;j<G->vertex_num;j++){
            G->edge[j][i]=G->edge[i][j];
            //cout<<G->edge[i][j]<<" ";
        }
       // cout<<endl;
    }//
}

//prim算法
void prim(graph *G,int begin){
    int weight[G->vertex_num];//记录边
    int vex_index[G->vertex_num];//记录边的起始点和中止点（下标是终点，内容是起始点）
    //初始化（以begin开始）
    for(int i=0;i<G->vertex_num;i++){
        weight[i]=G->edge[begin][i];
        //cout<<G->edge[begin][i]<<endl;
    }
    for(int i=0;i<G->vertex_num;i++){
        vex_index[i]=begin;//全部初始化为从begin开始
    }
    weight[begin]=0;//begin已经放入最小生成树
    //prim算法核心步骤
    for(int k=1;k<G->vertex_num;k++){
        int k;//记录本轮选取的最小边对应的节点
        int min=LONG;//存放最小边的权值
        for(int j=0;j<G->vertex_num;j++){
            if(weight[j]!=0 && min>weight[j]){
                k=j;
                min = weight[j];
            }
        }
        cout<<G->vertex[vex_index[k]]<<"->"<<G->vertex[k]<<endl;//输出选择边
        weight[k]=0;//加入最小生成树
        //更新weight
        for(int i=0;i<G->vertex_num;i++){
            if(weight[i]!=0 && G->edge[k][i]<weight[i]){
                weight[i]=G->edge[k][i];
                vex_index[i]=k;
            }
        }
    }
    return;

}

int main(){
    graph G;
    createGraph(&G);
    prim(&G,0);
    return 0;
}










