#include<iostream>

#include <vector>
#include <string>
#include <bitset>
#include <algorithm>
#include <random>
#include <queue>
using namespace std;
#define MaxSize 20
typedef struct node
{
    int data;
    struct node* link;
}NODE;

struct LinkNode
{
    int data;
    LinkNode* link;

    LinkNode(int val = 0, LinkNode* next = nullptr) : data(val), link(next) {}
};

#pragma region 图的遍历算法

//邻接矩阵
struct GraphMatrix
{
    int n, e;
    int adjMatrix[MaxSize][MaxSize];
};
// ==================== 2. 邻接表实现（静态数组模拟链表） ====================
// 2. 邻接表 (Adjacency List)
typedef struct ArcNode {   // 边节点
    int adjvex;            // 该弧所指向的顶点的位置
    struct ArcNode* next;  // 指向下一条弧的指针
    int weight;            // 网的边权值
} ArcNode;

typedef struct {           // 顶点表节点
    int data;              // 顶点信息
    ArcNode* firstarc;     // 指向第一条依附该顶点的弧的指针
} VNode; //邻接表的的顶点 即VNode数组

typedef struct {
    VNode vertices[MaxSize];      // 邻接表
    int n, e;              // 顶点数 n, 边数 e
} ALGraph;               //提供邻接表的边 顶点信息

#pragma region 邻接多重表 十字链表

//十字链表


//边结点
struct ArcBox
{
    int tail, head;
    ArcBox* tlink, * hlink;  // tlink为指向同一起点的边（出度链表） hlink（入度链表）
    int weight;
};

//顶点
struct VerNode
{
    char data;
    ArcBox* firstin, * firstout;// in：入边链表（计算入度）， out：出边（出度）
};
//十字链表
struct OLGraph
{
    VerNode verList[MaxSize];
    int n, e;
};

///邻接多重表 无向图！

//边结点
struct EBox
{
    bool visited;  //是否被访问过
    int iver, jver;
    EBox* ilink, * jlink;  // 从i下标访问过来，ilink对应i的下条边，jlink同理
    int weight;
};

//顶点结点
struct VerBox
{
    char data;
    EBox* first;
};

//邻接多重表
struct AMLGraph
{
    VerBox verList[MaxSize];
    int n, e;
};
//遍历

void AMLG(AMLGraph G)
{
    for (int i = 0; i < G.n; ++i)
    {
        EBox* e = G.verList[i].first;
        cout << G.verList[i].data << "  邻接多重表:  ";
        while (e)
        {
            int other, w = e->weight;
            if (i == e->iver)            // 我是 iver，另一端是 jver
            {
                other = e->jver;
                e = e->ilink;            // 沿 ilink 继续走
            }
            else                         // 我是 jver，另一端是 iver
            {
                other = e->iver;
                e = e->jlink;            // 沿 jlink 继续走
            }
            cout << G.verList[other].data << "(" << w << ") ";
        }
        cout << endl;
    }
}

void AMLGOver(AMLGraph G)
{
    for (int i = 0; i < G.n; ++i)
    {
        EBox* e = G.verList[i].first;
        cout << G.verList[i].data << "  邻接多重表:  ";
        while (e)
        {
            if (!e->visited)
            {
                cout << G.verList[i].data << "(" << e->weight << ") ";
                e->visited = true;
            }
            if (i == e->iver) e = e->ilink;
            else e = e->jlink;
            
        }
        cout << endl;
    }
}


void CountOLGin(OLGraph G, int in = 1)
{
    for (int i = 0; i < G.n; ++i)
    {
        ArcBox* a = (in == 1) ? G.verList[i].firstin : G.verList[i].firstout;
        int ind = 0;
        while (a)
        {
            ind++;
            a = (in == 1) ? a->hlink : a->tlink;
        }
        if (in)cout << G.verList[i].data << " 的 入度为 ：" << ind;
        else cout << G.verList[i].data << " 的 出度为 ：" << ind;
        cout << endl;
    }
}
//======================= 创建函数 =======================//
// edges 中每个元素格式：{u, v} 或 {u, v, w}
void CreateOLGraph(OLGraph& G, const vector<char>& vdata,
    const vector<vector<int>>& edges)
{
    G.n = (int)vdata.size();
    G.e = (int)edges.size();
    for (int i = 0; i < G.n; ++i)
    {
        G.verList[i].data = vdata[i];
        G.verList[i].firstin = nullptr;
        G.verList[i].firstout = nullptr;
    }
    for (auto& ed : edges)
    {
        int u = ed[0], v = ed[1];
        int w = (ed.size() > 2) ? ed[2] : 1;

        ArcBox* a = new ArcBox;
        a->tail = u;  a->head = v;  a->weight = w;

        // 头插到 u 的出度链表
        a->tlink = G.verList[u].firstout;
        G.verList[u].firstout = a;

        // 头插到 v 的入度链表
        a->hlink = G.verList[v].firstin;
        G.verList[v].firstin = a;
    }
}

void CreateAMLGraph(AMLGraph& G, const vector<char>& vdata,
    const vector<vector<int>>& edges)
{
    G.n = (int)vdata.size();
    G.e = (int)edges.size();
    for (int i = 0; i < G.n; ++i)
    {
        G.verList[i].data = vdata[i];
        G.verList[i].first = nullptr;
    }
    for (auto& ed : edges)
    {
        int i = ed[0], j = ed[1];
        int w = (ed.size() > 2) ? ed[2] : 1;

        EBox* b = new EBox;
        b->visited = false;
        b->iver = i;  b->jver = j;  b->weight = w;

        // 头插到 i 的边链表
        b->ilink = G.verList[i].first;
        G.verList[i].first = b;

        // 头插到 j 的边链表
        b->jlink = G.verList[j].first;
        G.verList[j].first = b;
    }
}


#pragma endregion



// 【修改】邻接矩阵 DFS 判环
bool DFS_M_Cycle(GraphMatrix G, int cur, int parent) {
    visited[cur] = true;

    for (int i = 0; i < G.n; ++i) {
        if (G.adjMatrix[cur][i] == 1) { // 存在边
            if (!visited[i]) {
                // 如果没访问过，递归去访问，当前的 cur 变成了下一层的 parent
                if (DFS_M_Cycle(G, i, cur)) return true;
            }
            else if (i != parent) {
                // 【关键】如果访问过，且不是父节点，说明找到了环！
                return true;
            }
        }
    }
    return false;
}
// 邻接表同理，遍历链表时判断
bool DFS_AdjT_Cycle(ALGraph adj, int cur, int parent) {
    visited[cur] = true;
    ArcNode* node = adj.vertices[cur].firstarc;
    while (node) {
        int v = node->adjvex;
        if (!visited[v]) {
            if (DFS_AdjT_Cycle(adj, v, cur)) return true;
        }
        else if (v != parent) {
            return true; // 找到环
        }
        node = node->next;
    }
    return false;
}
// 全局访问标记数组
bool visited[MaxSize]{ false };


// 邻接矩阵的 DFS
void DFS_M(GraphMatrix G, int cur) {
    cout << "DFS访问 : " << cur << " " << endl;             // 访问初始顶点 (伪代码，比如 printf)
    visited[cur] = true;     // 标记为已访问

    // 扫描邻接矩阵的第 v 行 , 先搜 该起始节点 v --> 出度 相连的节点 

    for (int i = 0; i < G.n; ++i)
    {
        if (G.adjMatrix[cur][i] == 1 && !visited[i]) DFS_M(G, i);
    }
    //cout << "退栈前，逆拓扑序列：DFS访问 : " << cur << " " << endl;
}

// 邻接表 DFS 核心
void DFS_AdjT(ALGraph adj, int cur)
{
    cout << "AdjList DFS邻接表访问 : " << cur << " " << endl;             // 访问初始顶点 (伪代码，比如 printf)
    visited[cur] = true;     // 标记为已访问

    // 扫描邻接矩阵的第 v 行 , 先搜 该起始节点 v --> 出度 相连的节点 
    ArcNode* node = adj.vertices[cur].firstarc;
    // 【修复】必须遍历整个链表，在内部判断
    while(node)
    {
        if (!visited[node->adjvex])
            DFS_AdjT(adj, node->adjvex);
        node = node->next;
    }
    //cout << "退栈前，逆拓扑序列：DFS访问 : " << cur << " " << endl;
}

// 邻接矩阵 DFS 包装 (处理非连通)
void DFS(GraphMatrix G, int cur = 0)
{
    for (int i = 0; i < G.n; ++i) visited[i] = false;

    DFS_M(G, cur);
    for (int i = 0; i < G.n; ++i)
    {
        if (!visited[i])
        {
            cout << " 调用 Call DFS " << endl;
            if (!visited[i]) DFS_M(G, i);
        }

        // 【重要考点】这里调用 DFS/BFS 的次数，等于该无向图的连通分量个数！
    }
    cout << endl;
}

// 邻接表 DFS 包装 (处理非连通)
void DFS_ALG(ALGraph G, int start = 0) {
    DFS_AdjT(G, start);
    int n = 1;
    for (int i = 0; i < G.n; ++i) {

        if (!visited[i])
        {
            n++;
            cout << " 调用 Call DFS " << endl;
            DFS_AdjT(G, i);
        }

    }
    cout << endl;
    cout << "共 " << n << " 个连通分量" << endl;
}
typedef unsigned int uint32;
// 邻接矩阵 BFS 核心
void BFS_M(GraphMatrix G, int cur = 0)
{
    int* queue = new int[G.n];
    int front = 0, rear = 0;

    cout << "邻接矩阵BFS访问 : " << cur << " " << endl;
    //入队前必须 ！！！标记已经访问！！！
    visited[cur] = true;
    queue[rear++] = cur;
    while (rear != front)
    {
        //队头元素
        int top = queue[front++];//front++出队

        for (int i = 0; i < G.n; ++i)
        {
            if (G.adjMatrix[top][i] == 1 && !visited[i])
            {
                cout << "邻接矩阵BFS访问 : " << i << " " << endl;
                //入队前必须 ！！！标记已经访问！！！
                visited[i] = true;
                queue[rear++] = i;
            }
        }
    }
    delete[] queue;
}

void BFS_AdjT(ALGraph adj, int cur = 0)
{
    int* queue = new int[adj.n];
    int front = 0, rear = 0;
    cout << "BFS AdjList 邻接表访问 : " << cur << " " << endl;             // 访问初始顶点 (伪代码，比如 printf)
    visited[cur] = true;     // 标记为已访问
    queue[rear++] = cur;

    while (rear != front)
    {
        //队头元素
        int top = queue[front++];//front++出队

        // 扫描邻接矩阵的第 v 行 , 先搜 该起始节点 v --> 出度 相连的节点 
        ArcNode* node = adj.vertices[top].firstarc;
        for (; node; node = node->next)
        {
            if (!visited[node->adjvex])
            {
                visited[node->adjvex] = true;
                cout << "BFS AdjList 邻接表访问 : " << node->adjvex << " " << endl;
                queue[rear++] = node->adjvex;
            }


        }
    }
    //释放开辟的堆空间
    delete[] queue;
    //cout << "退栈前，逆拓扑序列：BFS访问 : " << cur << " " << endl;
}

void BFS(GraphMatrix G, int cur = 0)
{
    for (int i = 0; i < G.n; ++i)visited[i] = false;
    cout << "BFS_M 遍历序列: ";
    for (int i = 0; i < G.n; ++i)
    {
        if (!visited[i])
        {
            cout << " 调用 Call BFS " << endl;
            BFS_M(G, i);
        }
    }
    cout << endl;
}
void BFS_ALG(ALGraph G, int start = 0) {
    for (int i = 0; i < G.n; ++i) visited[i] = false;
    cout << "BFS_AL 遍历序列: ";
    BFS_AdjT(G, start);
    for (int i = 0; i < G.n; ++i)
    {
        if (!visited[i])
        {
            cout << " 调用 Call BFS " << endl;
            BFS_AdjT(G, i);
        }
    }
    cout << endl;
}

// ==================== 构建测试图 ====================

// 辅助函数：为无向图邻接矩阵添加边
void addEdgeM(GraphMatrix& G, int u, int v) {
    G.adjMatrix[u][v] = 1;
    G.adjMatrix[v][u] = 1;
}

// 辅助函数：为无向图邻接表添加边 (头插法)
void addEdgeAL(ALGraph& G, int u, int v) {
    ArcNode* node1 = new ArcNode{ v, G.vertices[u].firstarc };
    G.vertices[u].firstarc = node1;

    ArcNode* node2 = new ArcNode{ u, G.vertices[v].firstarc };
    G.vertices[v].firstarc = node2;
}

// 辅助函数：初始化图
void initGraphs(GraphMatrix& GM, ALGraph& ALG, int n) {
    GM.n = ALG.n = n;
    GM.e = ALG.e = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            GM.adjMatrix[i][j] = 0;
        }
        ALG.vertices[i].data = i;
        ALG.vertices[i].firstarc = NULL;
    }
}

#pragma endregion
struct TreeNode {
    int data;
    TreeNode* left, * right;
    TreeNode(int d) : data(d), left(nullptr), right(nullptr) {}
};
#pragma region 二叉搜索树
/// <summary>
/// 线索二叉树,线索化及其遍历
/// </summary>
struct ThreadNode
{
    int ltag, rtag;
    ThreadNode* left, * right, * parent;
    int data;
};

namespace InThread
{
    /// <summary>
    /// 中序线索化
    /// </summary>
    /// <param name="root"></param>
    /// <param name="pre"></param>
    void InThread(ThreadNode* root, ThreadNode* pre)
    {
        if (!root)return;
        //先线索化左子树
        InThread(root->left, pre);
        //左子树为空, 将左指针线索化,指向前驱节点pre
        if (!root->left)
        {
            root->left = pre;
            root->ltag = 1;
        }
        //右子树为空,pre节点的后继为,  根节点   LNR 
        if (pre != nullptr && pre->right == nullptr)
        {
            pre->right = root;
            pre->rtag = 1;
        }
        pre = root;
        InThread(root->right, pre);
    }
    ThreadNode* LastNode(ThreadNode* root)
    {
        while (root->right)root = root->right;
        return root;
    }
    ThreadNode* FirstNode(ThreadNode* root)
    {
        while (root->left)root = root->left;
        return root;
    }
    ///中序前驱
    ThreadNode* PreNode(ThreadNode* root)
    {
        //左子树最右下节点
        if (root->ltag == 0) return LastNode(root->left);
        //直接返回线索节点
        else return root->left;
    }
    ///中序后继
    ThreadNode* NextNode(ThreadNode* root)
    {
        //右子树最左下节点
        if (root->rtag == 0) return FirstNode(root->right);
        //直接返回线索节点
        else return root->right;
    }
    void CreateInThread(ThreadNode* root)
    {
        ThreadNode* pre = nullptr;
        InThread(root, pre);
        if (pre && pre->right == nullptr)
        {
            pre->rtag = 1;
        }
    }
}

/// <summary>
/// 先序线索二叉树
/// </summary>
/// <param name="root"></param>
/// <param name="pre"></param>
void PreThread(ThreadNode* root, ThreadNode* pre)
{
    if (!root)return;
    if (!root->left)
    {
        root->left = pre;
        root->ltag = 1;
    }

    if (pre != nullptr && pre->right == nullptr)
    {
        pre->right = root;
        pre->rtag = 1;
    }
    pre = root;
    // 2. 只有在 left 是真实孩子时才递归左子树 (防止环形引用)
    if (root->ltag == 0) {
        PreThread(root->left, pre);
    }
    // 3. 只有在 right 是真实孩子时才递归右子树
    if (root->rtag == 0) {
        PreThread(root->right, pre);
    }
}

//先序后继
ThreadNode* NextNode(ThreadNode* root)
{
    if (root->ltag == 0) return root->left;
    else return root->right;
}
#pragma endregion
#pragma region 线性表

#pragma endregion

#pragma region Stack

#pragma region 共享栈
#define MaxSize 10
struct SharedStack
{
    int data[MaxSize]; // 静态数组存放数据
    int top;
    int bom;
};
void InitStack(SharedStack& s)
{
    s.top = MaxSize;
    s.bom = -1;
}
bool Full(const SharedStack& s)
{
    if (s.top - 1 == s.bom) return true;
    else return false;
}
// 修复点 3：拆分判空逻辑，根据 flag 判断指定的栈是否为空
bool Empty(const SharedStack& s, int flag) {
    if (flag == 1) return s.top == MaxSize; // 右栈空
    if (flag == 0) return s.bom == -1;      // 左栈空
    return false; // 非法栈号
}
bool Push(SharedStack& s, int flag, int num)
{
    if (!Full(s))
    {
        if (flag == 1)
        {
            //s.top--;
            s.data[--s.top] = num;
        }
        else if (flag == 0)
        {
            s.data[++s.bom] = num;
        }
        else
        {
            return false;
        }
        return true;
    }
    else return false;
}

bool Pop(SharedStack& s, int flag, int& e) {
    // 1. 边界防护：判空（防止下溢出 Underflow）
    if (Empty(s, flag)) {
        return false; // 栈空，出栈失败
    }

    // 2. 执行出栈逻辑
    if (flag == 1) {
        // 右栈：先提取当前栈顶元素，随后指针向右退回（自增）
        e = s.data[s.top++];
    }
    else {
        // 左栈：先提取当前栈顶元素，随后指针向左退回（自减）
        e = s.data[s.bom--];
    }

    return true; // 出栈成功
}

#pragma endregion



/// <summary>
/// 顺序存储数组栈
/// </summary>
typedef struct
{
    int data[MaxSize];
    int top;
}SqStack;
void InitStack(SqStack& s)
{
    s.top = -1;
}
bool Empty(const SqStack& s)
{
    return s.top == -1;
}
bool Full(const SqStack& s)
{
    return s.top == MaxSize - 1;
}
bool Push(SqStack& s, int num)
{
    if (!Full(s))
    {
        s.data[++s.top] = num;
        return true;
    }
    else return false;
}
bool Pop(SqStack& s, int& res)
{
    if (!Empty(s))
    {
        res = s.data[s.top--];
        return true;
    }
    else return false;
}

/// <summary>
/// 无头节点链栈
/// </summary>
namespace SingleStack
{
    struct SNode
    {
        int val;
        SNode* next;
    };
    typedef struct
    {
        SNode* top;
    }SingleStack;

    bool Empty(const SingleStack& s)
    {
        return s.top == nullptr;
    }
    /*bool Full(const SingleStack& s)
    {

    }*/
    void Push(SingleStack& s, int num)
    {
        SNode* node = new SNode;
        node->val = num;
        node->next = s.top;
        s.top = node;
    }
    bool Pop(SingleStack& s, int& res)
    {
        if (Empty(s))return false;

        SNode* s1 = s.top;
        res = s1->val;
        s.top = s.top->next;
        delete s1;
        return true;
    }
    /// <summary>
    /// 一定要初始化，不然s.top 为 野指针，不属于本程序的地址空间，会严重报错！！！！
    /// </summary>
    /// <param name="s"></param>
    void InitStack(SingleStack& s)
    {
        s.top = nullptr;
    }
}
/// <summary>
/// 带头结点链栈
/// </summary>
namespace SingleStack2
{
    typedef struct SNode
    {
        int val;
        SNode* next;
    }*SingleStack;

    bool Empty(const SingleStack& s)
    {
        return s->next == nullptr;
    }
    /*bool Full(const SingleStack& s)
    {

    }*/
    void Push(SingleStack& s, int num)
    {
        SNode* node = new SNode;
        node->val = num;

        node->next = s->next;
        s->next = node;
    }
    bool Pop(SingleStack& s, int& res)
    {
        if (Empty(s))return false;

        SNode* s1 = s->next;
        res = s1->val;
        s->next = s1->next;
        delete s1;
        return true;
    }
    /// <summary>
    /// 一定要初始化，不然s.top 为 野指针，不属于本程序的地址空间，会严重报错！！！！
    /// </summary>
    /// <param name="s"></param>
    void InitStack(SingleStack& s)
    {
        s = new SNode;
        s->next = nullptr;
    }
}
namespace DoubleStack
{
    struct DNode
    {
        int val;
        DNode* pre;
        DNode* next;
    };
    typedef struct
    {
        DNode* top;
        DNode* tail;
    }DStack;

    void InitStack(DStack& s)
    {
        s.top = new DNode{ 0, nullptr, nullptr }; // 分配头结点
        s.tail = s.top;                         // 初始时栈顶(尾)即为头
    }
    bool Empty(const DStack& s)
    {
        return s.top == s.tail;
    }
    bool Push(DStack& s, int num)
    {
        DNode* node = new DNode{ num };

        //头插法
        node->pre = s.tail;
        s.tail->next = node;
        s.tail = node;
        return true;
    }
    bool Pop(DStack& s, int& res)
    {
        if (Empty(s))return false;

        DNode* p = s.tail;
        res = p->val;

        s.tail = p->pre;
        p->pre->next = nullptr;

        delete p;
        return true;

    }
}

#pragma endregion

#pragma region 排序算法


void InsertSort(int a[], int n)
{
    for (int i = 1; i < n; ++i)
    {
        int key = a[i];
        if (key > a[i - 1]) continue;
        int j = i - 1;
        for (j = i - 1; j >= 0 && a[j] > key;--j)
        {
            a[j + 1] = a[j];
        }
        a[j+1] = key;
    }
}
void InsertSort2(int a[], int n)
{
    for (int i = 1; i < n; ++i)
    {
        int key = a[i];
        int r = i - 1, l = 0;
        while (l <= r)
        {
            int m = (l + r) >> 1;
            if (a[m] > key) r = m-1;
            else l = m + 1;
        }
        for (int k = i - 1; k >= l; --k)
        {
            a[k + 1] = a[k];
        }
        a[l] = key;
    }
}
void SelectSort(int a[], int n)
{
    int idx = 0;
    for (int i = 0; i < n - 1; ++i)
    {
        idx = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[idx])
            {
                idx = j;
            }
        if (idx != i) {                  // 交换到正确位置
            swap(a[i], a[idx]);
        }
    }
}
void QuickSort(int *a, int l, int r)
{
    if (l >= r)return;

    int i = l, j = r;
    while (i < j)
    {
        while (i<j && a[j]>=a[l])--j;
        while (i<j && a[i]<=a[l])++i;
        swap(a[i], a[j]);
    }
    swap(a[l], a[i]);
    QuickSort(a, l, i - 1);
    QuickSort(a, i+1, r);
}   

void quicksort(int a[], int l, int r)
{
    if (l >= r)return;

    int i = l, j = r;

    while (i < j)
    {
        while(i < j && a[j] <= a[l]) --j;
        while (i < j && a[i] >= a[l]) ++i;
        swap(a[i], a[j]);
    }
    swap(a[i], a[l]);

    quicksort(a, l, i - 1);
    quicksort(a, i + 1, r);

}

void mergesort(int a[], int l, int r)
{
    if (l >= r)return;


}
void MergeSort(int a[], int l, int r)
{
    if (l >= r)return;

    int m = (l + r) >> 1;

    MergeSort(a, l, m);
    MergeSort(a, m+1, r);

    int* tmp = new int[r-l+1](); // 初始化为0
    for (int i = l; i <= r; ++i)tmp[i - l] = a[i];

    int i = 0, j = m - l + 1;

    for (int k = l; k <= r; ++k)
    {
        if (i == m - l + 1) a[k] = tmp[j++];
        else if (j == r - l + 1 || tmp[j] >= tmp[i])a[k] = tmp[i++];
        else a[k] = tmp[j++];
    }
    delete[] tmp;
}

void ShellSort(int a[], int n, int step)
{
    for (int gap = step; gap > 0; gap /= 2)
    {
        for (int i = gap; i < n ; ++i)
        {
            int t = a[i];
            int j;
            for (j = i - gap; j >= 0 && a[j + gap] < t; j-=gap)
            {
                a[j + gap] = a[j];
            }
            a[j + gap] = t;
        }
    }
}

void CountSort(int a[], int res[], int n, int k)
{
    int* C = new int[k]();

    for (int i = 0; i < n; ++i)
    {
        C[a[i]]++;
    }
    for (int i = 1; i < k; ++i)
    {
        C[i] += C[i - 1];
    }
    for (int i = n - 1; i >= 0; --i)
    {
        res[C[a[i]] - 1] = a[i];
        C[a[i]]--;
    }
}

#pragma region 链表的归并排序
// 创建带头结点的单链表
LinkNode* CreateList(const std::vector<int>& arr) {
    LinkNode* head = new LinkNode(); // 头结点，data 不用
    LinkNode* tail = head;
    for (int x : arr) {
        tail->link = new LinkNode(x);
        tail = tail->link;
    }
    return head;
}

// 打印带头结点的单链表
void PrintList(LinkNode* head) {
    LinkNode* p = head->link;
    while (p) {
        std::cout << p->data << " ";
        p = p->link;
    }
    std::cout << std::endl;
}

// 释放带头结点的单链表
void FreeList(LinkNode* head) {
    while (head) {
        LinkNode* tmp = head;
        head = head->link;
        delete tmp;
    }
}
LinkNode* MergeSortList(LinkNode* L1, LinkNode* L2)
{
    if (!L1)return L2;
    if (!L2)return L1;
    //不可用未初始化的指针
    LinkNode dummy;
    LinkNode* cur = &dummy;
    LinkNode* l = L1->link;
    LinkNode* r = L2->link;

    while (l && r)
    {
        if (l->data <= r->data)
        {
            cur->link = l;
            l = l->link;
            cur = cur->link;
        }
        else
        {
            cur->link = r;
            r = r->link;
            cur = cur->link;
        }
    }
    cur->link = l ? l : r;
    // 复用 L1 作为结果头结点，释放 L2 的头结点
    L1->link = dummy.link;
    delete L2;
    return L1;
}

LinkNode* MergeSortSL(LinkNode* L)
{
    //使用快慢指针递归，必须要有的函数头！！！！
    if (!L || !L->link || !L->link->link)return L;
    LinkNode* fast = L->link, *slow = L->link;
    while (fast->link && fast->link->link)
    {
        fast = fast->link->link;
        slow = slow->link;
    }
    LinkNode* mid = slow->link;
    // 为后半部分创建头结点，保证递归统一处理带头结点链表
    LinkNode* rh = new LinkNode();
    rh->link = mid;
    slow->link = nullptr;

    LinkNode* left = MergeSortSL(L);
    LinkNode* right = MergeSortSL(rh);
    return MergeSortList(left, right);
}

// 测试一个案例
void TestOne(const std::string& name, const std::vector<int>& arr) {
    LinkNode* head = CreateList(arr);

    std::cout << "【" << name << "】" << std::endl;
    std::cout << "输入: ";
    PrintList(head);

    head = MergeSortSL(head);

    std::cout << "输出: ";
    PrintList(head);
    std::cout << std::endl;

    FreeList(head);
}
#pragma endregion


#pragma endregion

#pragma region 并查集UFS
//// 宏定义 10 个元素
//constexpr int N = 10;
//int UFS[N];
//// 初始化：全部置为 -1，代表10个独立的集合，规模均为 1
//void Init() 
//{
//    for (int i = 0; i < N; ++i) UFS[i] = -1;
//}
//// 核心操作 1：查 (带路径压缩)
//int Find(int x) 
//{
//    // 递归基：值为负数，说明找到了龙头老大
//    if (UFS[x] < 0) return x;
//
//    // 递归向上传递寻找根节点
//    int root = Find(UFS[x]);
//
//    // 核心考点：递归回溯阶段执行路径压缩
//    // 如果当前节点的直接父亲不是根节点，则将其拍平挂到根节点下
//    if (UFS[x] != root) 
//    {
//        UFS[x] = root; // 核心压缩赋值
//    }
//
//    return root;
//}
//
//// 核心操作 2：并 (按规模合并 Union by Size)
//void Union(int x, int y) {
//    int root_x = Find(x);
//    int root_y = Find(y);
//
//    if (root_x == root_y) return; // 已在同一集合
//
//    // 注意：存的是负数规模，值越小说明绝对规模越大 (小树并入大树)
//    if (UFS[root_x] <= UFS[root_y]) {
//        UFS[root_x] += UFS[root_y]; // 大树合并小树规模
//        UFS[root_y] = root_x;       // 小树根节点认大树根节点为父
//    }
//    else {
//        UFS[root_y] += UFS[root_x];
//        UFS[root_x] = root_y;
//    }
//}
//
//
//
//// 测试代码
//// // --- 辅助可视化函数 ---
////void PrintArray(const char* msg) {
////    std::cout << msg << "\n[ ";
////    for (int i = 0; i < N; ++i) {
////        if (UFS[i] >= 0) std::cout << " "; // 对齐负号
////        std::cout << UFS[i] << (i == N - 1 ? " " : ", ");
////    }
////    std::cout << "]\n";
////}
////// 递归打印单棵树的层级结构
////void PrintTreeRecursive(int node, int depth, const std::string& prefix) {
////    if (depth == 0) {
////        std::cout << "根节点 " << node << " (集合规模: " << -UFS[node] << ")\n";
////    }
////
////    // 收集该节点的所有子节点
////    std::vector<int> children;
////    for (int i = 0; i < N; ++i) {
////        if (UFS[i] == node) {
////            children.push_back(i);
////        }
////    }
////
////    // 递归打印子树
////    for (size_t i = 0; i < children.size(); ++i) {
////        int child = children[i];
////        std::cout << prefix << (i == children.size() - 1 ? "└── " : "├── ");
////        std::cout << "子节点 " << child << "\n";
////        // 继续向下查找该子节点的后代
////        PrintTreeRecursive(child, depth + 1, prefix + (i == children.size() - 1 ? "    " : "│   "));
////    }
////}
////
////// 打印整个森林（所有根节点及子树）
////void PrintForest(const char* msg) {
////    std::cout << "\n==== " << msg << " ====\n";
////    for (int i = 0; i < N; ++i) {
////        if (UFS[i] < 0) { // 负数代表该节点是当前集合的根
////            PrintTreeRecursive(i, 0, "");
////        }
////    }
////    std::cout << "========================\n";
////}
////
////// 初始化：全部置为 -1，代表10个独立的集合，规模均为 1
////void Init() {
////    for (int i = 0; i < N; ++i) UFS[i] = -1;
////    PrintArray("==== 初始化 (Initial State) ====");
////    PrintForest("初始树形状态 (10 个孤立节点)");
////}
////// 核心操作 1：查 (带路径压缩)
////int Find(int x) {
////    // 递归基：值为负数，说明找到了龙头老大
////    if (UFS[x] < 0) return x;
////
////    // 递归向上传递寻找根节点
////    int root = Find(UFS[x]);
////
////    // 核心考点：递归回溯阶段执行路径压缩
////    // 如果当前节点的直接父亲不是根节点，则将其拍平挂到根节点下
////    if (UFS[x] != root) {
////        std::cout << "  -> 触发路径压缩: 将节点 " << x
////            << " 的父节点从 " << UFS[x] << " 直接修改为根节点 " << root << "\n";
////        UFS[x] = root; // 核心压缩赋值
////        PrintArray("  -> 压缩后数组状态:");
////    }
////
////    return root;
////}
////// 核心操作 2：并 (按规模合并 Union by Size)
////void Union(int x, int y) {
////    int root_x = Find(x);
////    int root_y = Find(y);
////
////    if (root_x == root_y) return; // 已在同一集合
////
////    std::cout << "\n执行 Union(" << x << ", " << y << "): \n";
////
////    // 注意：存的是负数规模，值越小说明绝对规模越大 (小树并入大树)
////    if (UFS[root_x] <= UFS[root_y]) {
////        UFS[root_x] += UFS[root_y]; // 大树合并小树规模
////        UFS[root_y] = root_x;       // 小树根节点认大树根节点为父
////        std::cout << "  (规模判定: " << root_x << " 规模 >= " << root_y << ") 将节点 "
////            << root_y << " 挂载到 " << root_x << " 下\n";
////    }
////    else {
////        UFS[root_y] += UFS[root_x];
////        UFS[root_x] = root_y;
////        std::cout << "  (规模判定: " << root_y << " 规模 > " << root_x << ") 将节点 "
////            << root_x << " 挂载到 " << root_y << " 下\n";
////    }
////    PrintArray("  => Union完成后的状态:");
////}
#pragma endregion

#pragma region 串的匹配KMP算法

int match(char a[], int n, char b[], int m)
{
    for (int i = 0; i <= n - m; ++i)
    {
        int j;
        for (j = 0; j < m; ++j)
        {
            if (a[i + j] != b[j]) break;

        }
        if (j == m) return i;
    }
    return -1;
}

/**
 * 构建 next 数组（前缀表），同时打印构造过程。
 * @param a 模式串
 * @param n 模式串长度
 * @return next 数组（需调用者 delete[]）
 */
int* BuildNext(char a[], int n) {
    int prefix_len = 0;
    int* next = new int[n];
    next[0] = 0;
    int i = 1;

    cout << "===== 开始构造 next 数组 =====" << endl;
    cout << "模式串: ";
    for (int k = 0; k < n; ++k) cout << a[k] << ' ';
    cout << endl;
    cout << "i=" << 0 << "\tprefix_len=" << prefix_len
        << "\tnext[" << 0 << "]=" << next[0] << endl;

    while (i < n) {
        cout << "----------------------------------------" << endl;
        cout << "当前 i=" << i << ", 比较 a[i]='" << a[i]
            << "' 与 a[prefix_len]='" << a[prefix_len] << "'" << endl;

            if (a[i] == a[prefix_len]) {
                prefix_len++;
                next[i] = prefix_len;
                cout << "相等 -> prefix_len 增加为 " << prefix_len
                    << ", next[" << i << "]=" << next[i] << endl;
                ++i;
            }
            else {
                cout << "不相等 -> ";
                if (prefix_len == 0) {
                    next[i] = 0;
                    cout << "prefix_len 已为 0, next[" << i << "]=" << next[i] << endl;
                    ++i;
                }
                else {
                    int old = prefix_len;
                    prefix_len = next[prefix_len - 1];
                    cout << "回溯 prefix_len: " << old
                        << " -> " << prefix_len << " (next[" << old - 1 << "])" << endl;
                }
            }
    }

    cout << "===== next 数组构造完毕 =====" << endl;
    cout << "next = [";
    for (int k = 0; k < n; ++k) {
        cout << next[k];
        if (k != n - 1) cout << ", ";
    }
    cout << "]" << endl << endl;
    return next;
}

/**
 * KMP 字符串匹配，同时打印匹配过程。
 * @param a 主串
 * @param n 主串长度
 * @param b 模式串
 * @param m 模式串长度
 * @return 首次匹配的起始位置，没找到返回 -1
 */
int KMP(char a[], int n, char b[], int m) {
    if (m == 0) {
        cout << "模式串为空，直接返回 0" << endl;
        return 0;
    }

    int* next = BuildNext(b, m);

    int i = 0, j = 0;
    cout << "===== 开始 KMP 匹配 =====" << endl;
    cout << "主串: ";
    for (int k = 0; k < n; ++k) cout << a[k] << ' ';
    cout << endl;
    cout << "模式串: ";
    for (int k = 0; k < m; ++k) cout << b[k] << ' ';
    cout << endl << endl;

    while (i < n) {
        cout << "i=" << i << ", j=" << j << " -> 比较 a[" << i << "]='"
            << a[i] << "' 与 b[" << j << "]='" << b[j] << "'" << endl;

        if (a[i] == b[j]) {
            cout << "  匹配成功，两指针同时前进" << endl;
            i++;
            j++;
        }
        else if (j > 0) {
            int old_j = j;
            j = next[j - 1];
            cout << "  失配！j>0，使用 next[" << old_j - 1 << "]="
                << next[old_j - 1] << " 回退 j: " << old_j << " -> " << j << endl;
        }
        else {
            cout << "  失配且 j=0，主串指针 i 前进" << endl;
            i++;
        }

        if (j == m) {
            int start = i - j;
            cout << "\n*** 匹配成功！j==m，返回起始位置 i - j = " << start << " ***" << endl;
            delete[] next;
            return start;
        }
        cout << "  当前状态: i=" << i << ", j=" << j << endl << endl;
    }

    cout << "主串遍历完毕，未找到匹配，返回 -1" << endl;
    delete[] next;
    return -1;
}
#pragma endregion


#pragma region k路归并
/* ============ 1. 递归分治版 k 路归并排序（内存中） ============ */

// k 个有序段归并（最小堆，O(n log k)）
vector<int> kMerge(const vector<vector<int>>& parts) {
    struct Node { int val, i, nxt; };
    auto cmp = [](const Node& a, const Node& b) { return a.val > b.val; };
    priority_queue<Node, vector<Node>, decltype(cmp)> pq(cmp);

    for (int i = 0; i < (int)parts.size(); ++i)
        if (!parts[i].empty()) pq.push({ parts[i][0], i, 1 });

    vector<int> out;
    while (!pq.empty()) {
        Node cur = pq.top(); pq.pop();
        out.push_back(cur.val);
        if (cur.nxt < (int)parts[cur.i].size())
            pq.push({ parts[cur.i][cur.nxt], cur.i, cur.nxt + 1 });
    }
    return out;
}

vector<int> kMergeSort(const vector<int>& arr, int k) {
    int n = arr.size();
    if (n <= 1 || k <= 1) return arr;

    int size = (n + k - 1) / k;                       // 每份大小 ceil(n/k)
    vector<vector<int>> parts;
    for (int i = 0; i < n; i += size) {
        int len = min(size, n - i);
        parts.emplace_back(arr.begin() + i, arr.begin() + i + len);
    }
    for (auto& p : parts) p = kMergeSort(p, k);        // 递归排序各段
    return kMerge(parts);
}

/* ============ 2. 败者树版 k 路归并（外部排序核心） ============ */

const int INF = INT_MAX;
class LoserTree {
    int k;
    vector<int> key;   // 大小为 2*k，叶子关键字存放在 [k, 2k-1]
    vector<int> ls;    // 大小为 k，内部节点 ls[1..k-1] 存败者编号，ls[0] 存冠军
public:
    explicit LoserTree(int k) : k(k), key(2 * k, INF), ls(k, 0) {}

    // 从第 s 路（0 <= s < k）向上调整
    void adjust(int s) {
        int t = (s + k) / 2;          // 找到父节点
        while (t > 0) {
            // 此时 s 为当前胜者，ls[t] 为当前节点上的败者
            if (key[s + k] > key[ls[t] + k]) {
                swap(s, ls[t]);       // 败者留在 ls[t]，胜者 s 继续往上比
            }
            t /= 2;
        }
        ls[0] = s;                    // 最后的胜者记在根节点（冠军）
    }

    // 建树
    void build(const vector<int>& keys) {
        // 1. 将传入的 k 个关键字放入叶子位置 [k, 2k-1]
        for (int i = 0; i < k; ++i) {
            key[i + k] = keys[i];
        }
        // 2. 内部节点初始化全部指向 0 号叶子（此时 0 号叶子值为 INF）
        fill(ls.begin(), ls.end(), 0);
        // 3. 从下往上（或从后往前）依次调整，建立初始败者树
        for (int i = k - 1; i >= 0; --i) {
            adjust(i);
        }
    }

    // 获取当前冠军路号
    int winner() const {
        return ls[0];
    }

    // 获取第 s 路的关键字
    int keyOf(int s) const {
        return key[s + k];
    }

    // 替换第 s 路的关键字并重新调整
    void replace(int s, int nk) {
        key[s + k] = nk;
        adjust(s);
    }
};

// k 个有序段归并成一个有序序列
vector<int> kWayMerge(const vector<vector<int>>& runs, int k) {
    LoserTree lt(k);
    vector<int> ptr(k, 0), keys(k, INF);

    for (int i = 0; i < k && i < (int)runs.size(); ++i) {
        if (!runs[i].empty()) {
            keys[i] = runs[i][0];
        }
    }
    lt.build(keys);

    vector<int> out;
    while (true) {
        int w = lt.winner();
        if (lt.keyOf(w) == INF) break;   // 所有路都取完

        out.push_back(runs[w][ptr[w]]);
        ++ptr[w];

        int nk = (ptr[w] < (int)runs[w].size()) ? runs[w][ptr[w]] : INF;
        lt.replace(w, nk);               // 替换并调整
    }
    return out;
}

/* ============ 测试 ============ */

bool check(const vector<int>& v) {
    vector<int> e = v;
    sort(e.begin(), e.end());
    return v == e;
}
#pragma endregion

int testA[MaxSize];
void InitMyUFS(int k)
{
    // 修正：只初始化前 k 个元素
    for (int i = 0; i < k; ++i) testA[i] = -1;
}
int MyFind(int k)
{
    if (testA[k] < 0) return k;
    //如果不是根节点，继续向上查，直至查到根节点，
    int root = MyFind(testA[k]);

    //并且实现路径压缩
    if (testA[k] != root)
    {
        testA[k] = root; //压缩
        return root;//将根依次传递给其他调用栈
    }
}
bool MyUnion(int a, int b)
{

    int rootA = MyFind(a);
    int rootB = MyFind(b);

    if (rootA == rootB) return false;

    if (testA[rootA] <= testA[rootB])
    {
        testA[rootA] += testA[rootB];
        testA[rootB] = rootA;
    }
    else
    {
        testA[rootB] += testA[rootA];
        testA[rootA] = rootB;
    }
    return true; // 修正：加上返回值
}

/// <summary>
/// 并查集判环
/// </summary>
/// <param name="n"></param>
/// <param name="G"></param>
/// <returns></returns>
bool HasCycle_Matrix(int n, int G[][MaxSize])
{
    InitMyUFS(n); // 初始化 n 个顶点

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) { // 只看上三角，无向图去重
            if (G[i][j] == 1) { // 存在一条边
                if (!MyUnion(i, j)) {
                    // 如果合并失败，说明 i 和 j 已经在同一个集合里，成环！
                    return true;
                }
            }
        }
    }
    return false;
}

// 定义边的结构体
struct Edge {
    int u, v;
};

bool HasCycle_Edges(int n, vector<Edge>& edges)
{
    InitMyUFS(n);

    for (int i = 0; i < edges.size(); i++) {
        int u = edges[i].u;
        int v = edges[i].v;

        // 尝试合并边的两个顶点
        if (!MyUnion(u, v)) {
            return true; // 合并失败，说明 u 和 v 已连通，存在环
        }
    }
    return false;
}
int Mid(int a[], int b[], int L)
{
    int p1 = 0, p2 = 0, c=0;
    while (c<L)
    {
        if (a[p1] <= b[p2])
        {
            c++; 
            if (c == L)return a[p1];
            p1++;
        }
        else
        {
            c++;
            if (c == L)return b[p2];
            p2++;
        }
    }
}


void AbsOnly(LinkNode* head, int n)
{
    if (head == NULL || head->link == NULL) return; // 链表为空或只有一个头结点  // 提前判断链表中的结点数量，如果只有一个结点则直接返回即可
    int* tmp = new int[n + 1](); // 初始化为0，方便标记
    LinkNode* cur = head; // 作为遍历指针
    while (cur && cur->link)
    {
        LinkNode* node = cur; // 保存前一个结点
        cur = cur->link;  // 指针向后遍历
        if (tmp[abs(cur->data)] == 0)  tmp[abs(cur->data)] = 1; // 如果未出现过，将其在数组中对应绝对值下标位置处的值设为1，标记为已出现
        else
        {
            LinkNode* delNode = cur;
            node->link = delNode->link;
            delNode->link = nullptr;
            delete delNode;
            cur = node;
        }
    }
    ////////!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!注意释放内存！！！！！！！！！！！
    delete[] tmp;////////!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
}


void printFloatBitsManual(float f) {
    unsigned char* bytePtr = reinterpret_cast<unsigned char*>(&f);
    // 从最后一个字节开始，以按大端序输出（更符合阅读习惯）
    for (int i = sizeof(float) - 1; i >= 0; --i) {
        std::cout << std::bitset<8>(bytePtr[i]) << " ";
    }
    std::cout << std::endl;
}

void main231412() {
    
#pragma region  并查集
    //Init(); // 初始状态已在内部打印
    //// 1. 制造底层树形结构 (基础合并)
    //Union(0, 1);
    //Union(2, 3);
    //Union(4, 5);
    //Union(6, 7);
    //Union(8, 9);
    //// 2. 加深树的层级
    //Union(0, 2); // 集合0 (包含0,1) 并入 集合2 (包含2,3)，此时规模变为 4
    //Union(4, 6); // 集合4 (包含4,5) 并入 集合6 (包含6,7)，此时规模变为 4
    //// 3. 构建最深树：集合0 和 集合4 合并，总规模为8
    //Union(0, 4);
    //// 打印此时的未压缩的深树结构
    //PrintForest("合并完成后的树形状态 (Find(7) 之前)");
    //std::cout << "\n============================================\n";
    //std::cout << "准备执行 Find(7) ，观察回溯时的完整路径压缩过程：\n";
    //std::cout << "============================================\n";
    //Find(7);
    //// 打印最终路径压缩后的深树结构
    //PrintForest("路径压缩完成后的最终树形状态 (Find(7) 之后)");
#pragma endregion
#pragma region 读文件
    //// 路径使用双反斜杠或正斜杠均可
        //// 也可使用 C++11 原始字符串 R"(...)" 避免转义
        //FILE* fp;
        //errno_t err = fopen_s(&fp, "C:\\Users\\DELL\\Desktop\\py解析文件重启环境.txt", "r");
        //if (err != 0 || fp == nullptr) { // 注意：fopen_s 的返回值 0 代表成功
        //    perror("打开文件失败");
        //    return 1;
        //}
        //char line[1024];  // 缓冲区
        //fread(line, 1024, 1024, fp);
        //while (fgets(line, sizeof(line), fp) != nullptr) {
        //    // fgets 会保留读到的换行符，用 fputs 输出不额外添加换行
        //    fputs(line, stdout);
        //}
        //fclose(fp);


        //std::ifstream file(R"(C:\Users\DELL\Desktop\py解析文件重启环境.txt)");
        //if (!file.is_open()) {
        //    std::cerr << "无法打开文件" << std::endl;
        //    return 1;
        //}
        //std::string line;
        //while (std::getline(file, line)) {
        //    std::cout << line << endl;
        //}
#pragma endregion
//char a[] = { "ababcababcabc" };
//char b[] = { "cab" };
//cout << match(a, 14, b, 3)<<endl;
//
//char text[] = "ababcababcababd";
//char pattern[] = "ababcababa";
//int pos = KMP(text, 15, pattern, 10);
//cout << "\n最终结果: 匹配位置 = " << pos << endl;
//int amm[11] = { -5, 18, 24, 123, 32, 21 , 5, 13, 2,  21, 1 };
//MergeSort(amm, 11, 0, 10);
//for (int n : amm) cout << n << " ";
// ==========================================
    // 场景 1：连通无向图 (8个节点)
    // ==========================================
#pragma region DFS，BFS遍历案例
//cout << "========== 测试场景 1：连通图 (8个节点) ==========" << endl;
//GraphMatrix GM1; ALGraph ALG1;
//initGraphs(GM1, ALG1, 8);
//
//int edges1[][2] = { {0,1}, {0,2}, {1,3}, {1,4}, {2,5}, {2,6}, {3,7}, {4,7} };
//for (auto& e : edges1) {
//    addEdgeM(GM1, e[0], e[1]);
//    addEdgeAL(ALG1, e[0], e[1]);
//}
//
//DFS(GM1);      // 预期输出: 0 1 3 7 4 2 5 6 
//DFS_ALG(ALG1); // 头插法邻接表输出顺序会因为链表次序不同而与矩阵不同
//BFS(GM1);      // 预期输出: 0 1 2 3 4 5 6 7 
//BFS_ALG(ALG1);
//
//// ==========================================
//// 场景 2：非连通无向图 (9个节点，3个连通分量)
//// ==========================================
//cout << "\n========== 测试场景 2：非连通图 (9个节点，孤岛测试) ==========" << endl;
//GraphMatrix GM2; ALGraph ALG2;
//initGraphs(GM2, ALG2, 9);
//
//int edges2[][2] = {
//    {0,1}, {1,2}, {2,3}, {0,3}, // 分量1: 0,1,2,3 形成环
//    {4,5}, {5,6}, {6,7}         // 分量2: 4,5,6,7 链状
//    // 分量3: 8 孤立
//};
//for (auto& e : edges2) {
//    addEdgeM(GM2, e[0], e[1]);
//    addEdgeAL(ALG2, e[0], e[1]);
//}
//
//// 注意观察输出序列，外层for循环会强制唤醒不同分量的遍历
//DFS(GM2);      // 预期: (0 1 2 3) (4 5 6 7) (8)
//DFS_ALG(ALG2);
//BFS(GM2);      // 预期: (0 1 3 2) (4 5 6 7) (8)
//BFS_ALG(ALG2);
#pragma endregion

//LinkNode* dummy;
//TestOne("随机无序", { 49, 38, 65, 97, 76, 13, 27, 49 });
//TestOne("完全升序", { 1, 2, 3, 4, 5, 6, 7, 8, 9 });
//TestOne("完全逆序", { 9, 8, 7, 6, 5, 4, 3, 2, 1 });
//TestOne("全部相同", { 5, 5, 5, 5, 5, 5, 5, 5 });
//TestOne("大量重复", { 3, 1, 2, 3, 2, 1, 3, 2, 1, 3 });
//TestOne("正负混合", { -3, 0, 5, -8, 2, -1, 7, -4, 6, -2 });
//TestOne("int极值", { INT_MAX, INT_MIN, 0, 1, -1, 100, -100, 42 });
//TestOne("奇数长度", { 10, 9, 8, 7, 6, 5, 4, 3, 2 });
//TestOne("部分有序", { 1, 3, 5, 7, 9, 2, 4, 6, 8, 10 });
//TestOne("两值交替", { 2, 1, 2, 1, 2, 1, 2, 1, 2 });
//TestOne("已排序含重复", { 1, 1, 2, 2, 3, 3, 4, 4, 5, 5 });
//TestOne("全负数", { -5, -1, -9, -3, -7, -2, -8, -4, -6 });


//int a[10] = {3, 1, 2, 8, 2, 9, 3, 2, 1, 8};
//int a1[15] = {3, 1, 2, 8, 2, 9, 3, 2, 1, 8, 213, 22, 32, 11, 45};
//int* res = new int[10]();
////CountSort(a, res, 10, 10);
//quicksort(a1, 0, 14);
////for (int i = 0; i < 10; ++i) cout << res[i] << " ";
//for (int i = 0; i < 15; ++i) cout << a1[i] << " ";

////==============================================================//
//    // 案例 1：十字链表（有向图，8 个顶点，12 条弧）
//    //
//    //   A -> B,  A -> C
//    //   B -> D,  B -> E
//    //   C -> D,  C -> F
//    //   D -> E
//    //   E -> F,  E -> H
//    //   F -> G
//    //   G -> H
//    //   H -> A
//    //==============================================================//
//{
//    vector<char> vd = { 'A','B','C','D','E','F','G','H' };
//    vector<vector<int>> oe = {
//        {0,1},{0,2},          // A->B, A->C
//        {1,3},{1,4},          // B->D, B->E
//        {2,3},{2,5},          // C->D, C->F
//        {3,4},                // D->E
//        {4,5},{4,7},          // E->F, E->H
//        {5,6},                // F->G
//        {6,7},                // G->H
//        {7,0}                 // H->A
//    };
//
//    OLGraph OL;
//    CreateOLGraph(OL, vd, oe);
//
//    cout << "========== 十字链表测试（8 顶点 12 弧） ==========" << endl;
//    CountOLGin(OL, 1);        // 入度
//    cout << endl;
//    CountOLGin(OL, 0);        // 出度
//    cout << endl;
//
//    // 期望结果（校验用）：
//    //   出度: A=2 B=2 C=2 D=1 E=2 F=1 G=1 H=1   (合计 12)
//    //   入度: A=1 B=1 C=1 D=2 E=2 F=2 G=1 H=2   (合计 12)
//}
//
////==============================================================//
//// 案例 2：邻接多重表（无向图，8 个顶点，11 条边）
////
////   A-B, A-C, A-H
////   B-D, B-E
////   C-D, C-F
////   D-E
////   E-F
////   F-G
////   G-H
////==============================================================//
//{
//    vector<char> vd = { 'A','B','C','D','E','F','G','H' };
//    vector<vector<int>> ae = {
//        {0,1},{0,2},{0,7},    // A-B A-C A-H
//        {1,3},{1,4},          // B-D B-E
//        {2,3},{2,5},          // C-D C-F
//        {3,4},                // D-E
//        {4,5},                // E-F
//        {5,6},                // F-G
//        {6,7}                 // G-H
//    };
//
//    AMLGraph AM;
//    CreateAMLGraph(AM, vd, ae);
//
//    cout << "========== 邻接多重表测试（8 顶点 11 边） ==========" << endl;
//    AMLG(AM);
//    cout << endl;

    // 期望每个顶点的度数：
    //   A=3  B=3  C=3  D=3  E=3  F=3  G=2  H=2   (合计 22 = 11*2)

mt19937 rng(42);

// 测试 1：递归分治版
for (int n : {0, 1, 7, 16, 97, 1000}) {
    vector<int> a(n);
    for (int& x : a) x = rng() % 1000;
    for (int k : {2, 3, 4, 5, 8}) {
        vector<int> r = kMergeSort(a, k);
        cout << "kMergeSort n=" << n << " k=" << k
            << " : " << (check(r) ? "OK" : "FAIL") << "\n";
    }
}

// 测试 2：败者树版 5 路归并
vector<vector<int>> runs = { {1,5,9,13}, {2,6,10}, {3,7,11,15}, {4,8,12}, {0} };
vector<int> res = kWayMerge(runs, 5);
cout << "\nkWayMerge(5路) 结果: ";
for (int x : res) cout << x << " ";
cout << "\n是否有序: " << (check(res) ? "OK" : "FAIL") << "\n";

// 测试 3：败者树版随机多段归并
for (int k : {2, 4, 8}) {
    vector<vector<int>> rs(k);
    for (int i = 0; i < 200; ++i) rs[i % k].push_back(rng() % 10000);
    for (auto& r : rs) sort(r.begin(), r.end());
    vector<int> out = kWayMerge(rs, k);
    cout << "kWayMerge k=" << k << " 总数=" << out.size()
        << " : " << (check(out) ? "OK" : "FAIL") << "\n";
}
}
