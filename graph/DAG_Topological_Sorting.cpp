#include<iostream>
#define MAX 100
using namespace std;
typedef int VertexType;
typedef int EdgeType;
//邻接矩阵
typedef struct{
    VertexType vertex[MAX];
    EdgeType edge[MAX][MAX];
    int edge_num;
    int vertex_num;
}graph;

//邻接表
//边节点
typedef struct edgenode{
    EdgeType data;
    struct edgenode *next;
}edgenode;
//头节点
typedef struct{
    int in;
    VertexType name;
    edgenode *next;
}headnode;

//创建邻接表结构体
typedef struct{
    int vertex_num;
    int edge_num;
    headnode *list[MAX];
}adj_list;

//栈
int top=-1;
int stack[MAX];

bool isEmpty(){
    if(top==-1){
        return true;
    }
    else return false;
}
//出栈
int pop(){
    if(!isEmpty()){
        int elm=stack[top];
        top--;
        return elm;
    }
    else{
        cout<<"空栈"<<endl;
        return -1;
    }
}
//压栈
void push(int elm){
    if(top>=MAX-1){
        cout<<"满了"<<endl;
        return;
    }
    else{
        top++;
        stack[top]=elm;
        return;
    }
}


//初始化邻接矩阵
void createGraph(graph *G){
    G->vertex_num=14;
    G->edge_num=20;
    //初始化顶点数组
    for(int i=0;i<G->vertex_num;i++){
        G->vertex[i]=i;
    }
    //初始化边
    for(int i=0;i<G->vertex_num;i++){
        for(int j=0;j<G->vertex_num;j++){
            G->edge[i][j]=0;//初始化为无边（有向图）
        }
    }
    //手动创建有向边
    // 手动输入所有有向边
    G->edge[0][4] = 1; G->edge[0][5] = 1; G->edge[0][11] = 1;
    G->edge[1][2] = 1; G->edge[1][4] = 1; G->edge[1][8] = 1;
    G->edge[2][5] = 1; G->edge[2][6] = 1; G->edge[2][9] = 1;
    G->edge[3][2] = 1; G->edge[3][13] = 1;
    G->edge[4][7] = 1;
    G->edge[5][8] = 1; G->edge[5][12] = 1;
    G->edge[6][5] = 1;
    G->edge[8][7] = 1;
    G->edge[9][10] = 1; G->edge[9][11] = 1;
    G->edge[10][13] = 1;
    G->edge[12][9] = 1;
}

//由邻接矩阵转化为邻接表
void changeAdj_list(graph *G,adj_list *L){
    L->vertex_num=G->vertex_num;
    L->edge_num=G->edge_num;
    //初始化头节点
    for(int i=0;i<L->vertex_num;i++){
        headnode *elm=new headnode;
        elm->in=0;
        elm->name=G->vertex[i];
        elm->next=NULL;
        L->list[i]=elm;
    }
    //连接边（头插法）
    for(int i=0;i<L->vertex_num;i++){
        for(int j=0;j<L->vertex_num;j++){
            if(G->edge[i][j]!=0){
                edgenode *e=new edgenode;
                e->data=j;
                e->next=L->list[i]->next;
                L->list[i]->next=e;//头插法
                L->list[j]->in++;//入度自增加
            }
        }
    }
}

//拓扑排序
void topological_sort(adj_list *L){
   
    VertexType finish[MAX];//记录已经扫描的节点
    for(int i=0;i<L->vertex_num;i++){
        finish[i]=0;
    }
    //先把入度为0的点压栈
    for(int i=0;i<L->vertex_num;i++){
        if(L->list[i]->in == 0){
            push(i);
            finish[i]=1;//标记扫描的点
        }
    }
    //循环拓扑，每次出栈一个点，然后更新邻接表，查看是否
    int count=0;//记录已输出顶点数，用于环检测
    while(!isEmpty()){
        int elm=pop();

        cout<<elm<<" ";
        count++;
        edgenode *e;
        e=L->list[elm]->next;
        
        while(e!=NULL){//清空该节点关联
            L->list[e->data]->in--;
            e=e->next;
        }
        //重新检查是否存在入度为0的点,并将其入栈
        for(int i=0;i<L->vertex_num;i++){
            if(finish[i]==0 && L->list[i]->in==0){
                push(i);
                finish[i]=1;//标记已经扫描的顶点
            }
        }

    }
    if(count<L->vertex_num){
        cout<<endl<<"图中有环，拓扑排序失败!"<<endl;
    }
}

int main(){
    graph G;
    createGraph(&G);
    adj_list L;
    changeAdj_list(&G,&L);
    topological_sort(&L);
    return 0;
}