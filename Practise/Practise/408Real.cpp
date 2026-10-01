#include<iostream>
#include<vector>
#include <queue>
#define MaxSize 10
using namespace std;
struct LinkNode
{
    int data;
    LinkNode* link;

    LinkNode(int val = 0, LinkNode* next = nullptr) : data(val), link(next) {}
};
struct TreeNode {
    int data;
    TreeNode* left, * right;
    TreeNode(int d) : data(d), left(nullptr), right(nullptr) {}
};
void MergeSort408(int a[], int l, int r)
{
    if (l >= r)return;

    int m = (l + r) >> 1;
    MergeSort408(a, l, m);
    MergeSort408(a, m+1, r);

    int* tmp = new int[r - l + 1];

    for (int i = l; i <= r; ++i)tmp[i - l] = a[i];

    int i = 0, j = m - l + 1;

    for (int k = l; k <= r; ++k)
    {
        if (i == m - l + 1) a[k] = tmp[j++];
        else if (j == r - l + 1 || tmp[j] >= tmp[i]) a[k] = tmp[i++];
        else a[k] = tmp[j++];
    }
    delete[] tmp;
}
#pragma region 2010算法数组循环左移p真题

void MyReverseArray(int a[], int l, int r)
{
    //循环次数向上取整
    for (int i = 0; i < (r - l + 1) / 2; ++i)
    {
        swap(a[l + i], a[r - i]);
    }
}
void ReverseArray(int a[], int b, int e)
{
    while (b < e)
    {
        swap(a[b], a[e]);
        b++;
        e--;
    }
}
void MoveArrayPro(int a[], int n, int p)
{
    p = p % n;

    ReverseArray(a, 0, p - 1);
    ReverseArray(a, p, n - 1);
    ReverseArray(a, 0, n - 1);
    for (int i = 0; i < n; ++i)
    {
        cout << a[i] << " ";
    }
}
//暴力解
void MoveArray(int a[], int n, int p)
{
    int* t = new int[n];
    p = p % n;
    for (int i = 0; i < n; ++i)
    {
        t[i] = a[i];
    }
    for (int i = n - p; i < n; ++i)
    {
        a[i] = t[i - n + p];
    }
    for (int i = 0; i < n - p; ++i)
    {
        a[i] = t[i + p];
    }
    for (int i = 0; i < n; ++i)
    {
        cout << a[i] << " ";
    }
}
#pragma endregion

#pragma region 二叉树转中缀表达式2017
typedef struct node
{
    char data[10];
    struct node* left, * right;
}BTree;

void InOrderToInfix(BTree* b, int depth, char res[], int& pos)
{
    if (!b) return;

    //当前为叶子结点
    if (!b->left && !b->right)
    {
        int i = 0;
        while (b->data[i] != '\0')
        {
            res[pos++] = b->data[i++];
        }
        return;
    }

    //当前为操作符内部结点 
    //非根节点时，需要加上括号
    if (depth > 0) res[pos++] = '(';

    bool isNegtive = (b->right && !b->left);
    if (isNegtive)
    {
        //插入运算符
        int i = 0;
        while (b->data[i] != '\0')
        {
            res[pos++] = b->data[i++];
        }
        InOrderToInfix(b->right, depth + 1, res, pos);
    }
    else
    {
        //左中右遍历
        InOrderToInfix(b->left, depth + 1, res, pos);

        //插入运算符
        int i = 0;
        while (b->data[i] != '\0')
        {
            res[pos++] = b->data[i++];
        }

        InOrderToInfix(b->right, depth + 1, res, pos);
    }

    if (depth > 0) res[pos++] = ')';
}

// 以下为我的最优解  眉毛！！！！
void MidOrder(BTree* root, char res[], int& i)
{
    if (!root)return;
    if (!root->left && !root->right)
    {
        int j = 0;
        while (root->data[j] != '\0') res[i++] = root->data[j++];
        return;
    }
    if (root->data[0] == '-' && !root->left)
    {
        res[i++] = '(';
        res[i++] = root->data[0];
        MidOrder(root->right, res, i);
        res[i++] = ')';
    }
    else
    {
        res[i++] = '(';
        MidOrder(root->left, res, i);
        res[i++] = root->data[0];
        MidOrder(root->right, res, i);
        res[i++] = ')';
    }
}
void MyInOrder(BTree* root, char res[], int& i)
{
    if (!root) return;
    MidOrder(root->left, res, i);
    res[i++] = root->data[0];
    MidOrder(root->right, res, i);

}

void PrintInExpression(BTree* B1) {
    // 避免使用 STL 动态扩容，直接分配一块足够大的内存（例如 10000 字符）
    // 真题树一般较小，此大小足够容纳所有括号和操作数
    char* res = new char[10000];
    int pos = 0; // 追踪写入到 res 数组的下标
    //InOrderToInfix(B1, 0, res, pos);
    MyInOrder(B1, res, pos);

    res[pos] = '\0'; // 务必添加 C 风格字符串的结束符

    printf("%s\n", res); // 不使用 cout，直接用 C 标准输出

    delete[] res; // 释放申请的内存，防止内存泄漏
}
// 辅助构建节点的函数
BTree* CreateBNode(const char* data, BTree* left = nullptr, BTree* right = nullptr) {
    BTree* node = new BTree;
    strcpy_s(node->data, data);
    node->left = left;
    node->right = right;
    return node;
}
#pragma endregion

#pragma region 2019真题链表的换序排列
void reverseList(LinkNode* head)
{
    if (!head || !head->link || !head->link->link) return;

    LinkNode* fast = head->link, * slow = head->link;

    while (fast->link && fast->link->link)
    {
        fast = fast->link->link;
        slow = slow->link;
    }
    LinkNode* rh = slow->link; //右边链表首部
    slow->link = nullptr; //断开链表

    //翻转右侧链表
    LinkNode* tmp = rh;
    LinkNode* rhead = nullptr;
    while (tmp)
    {
        LinkNode* node = tmp->link;
        tmp->link = rhead;
        rhead = tmp;
        tmp = node;
    }
    LinkNode* cur = head;
    LinkNode* l = head->link;
    LinkNode* r = rhead;
    while (l && r)
    {
        cur->link = l;
        l = l->link;
        cur = cur->link;

        cur->link = r;
        r = r->link;
        cur = cur->link;
    }
    if (l) {
        cur->link = l;
    }
}
LinkNode* reverseLinkList(LinkNode* head)
{
    LinkNode* pre = nullptr;
    LinkNode* cur = head;
    while (cur)
    {
        LinkNode* node = cur->link;
        cur->link = pre;
        pre = cur;
        cur = node;
    }
    return pre;
}
LinkNode* ReverseList(LinkNode* head)
{
    if (!head || !head->link || !head->link->link)return head;
    LinkNode* f = head->link, * s = head->link;
    //后半个链表的个数大于等于前半个链表 
    while (f->link && f->link->link)
    {
        f = f->link->link;
        s = s->link;
    }
    LinkNode* rhead = s->link;
    s->link = nullptr;


    LinkNode* r = reverseLinkList(rhead);

    LinkNode* l = head->link;
    //后半个链表的个数大于等于前半个链表 
    // 4. 交替合并两个链表
    LinkNode* cur = head; // 指向头结点，用于串联新链表
    while (r && l) {
        LinkNode* tempL = l->link;
        LinkNode* tempR = r->link;

        cur->link = l;
        cur = cur->link;

        cur->link = r;
        cur = cur->link;

        l = tempL;
        r = tempR;
    }
    // 4. 如果有剩余节点（链表长度为奇数时，前半部分多1个），直接接在后面
    if (l) {
        cur->link = l;
    }
    return head->link;
}
// 创建带头结点的链表
LinkNode* createList(int arr[], int n) {
    LinkNode* head = new LinkNode(); // 创建头结点（不存数据）
    head->link = nullptr;
    LinkNode* tail = head;
    for (int i = 0; i < n; ++i) {
        LinkNode* newNode = new LinkNode();
        newNode->data = arr[i];
        newNode->link = nullptr;
        tail->link = newNode;
        tail = newNode;
    }
    return head;
}
// 打印链表（从第一个数据节点开始打印）
void printList(LinkNode* head) {
    LinkNode* cur = head->link;
    while (cur) {
        printf("%d", cur->data);
        if (cur->link) printf(" -> ");
        cur = cur->link;
    }
    printf("\n");
}
void testReverseList(int arr[], int n) {
    LinkNode* head = createList(arr, n);

    printf("输入: ");
    printList(head);

    reverseList(head);

    printf("输出: ");
    printList(head);
    printf("\n");

    // 实际项目中需要释放链表，此处省略
}
#pragma endregion

#pragma region 最小三元组2020年真题

int res(int a, int b)
{
    if (a > b) return a - b;
    else return b - a;
}
void FindMin(int a[], int b[], int c[], int l, int m, int n)
{
    int i = 0, j = 0, k = 0;

    int minDis = INT_MAX;
    int a1, b1, c1;

    while (i < l && j < m && k < n)
    {
        int op1 = a[i], op2 = b[j], op3 = c[k];
        int Dis = res(op1, op2) + res(op1, op3) + res(op2, op3);
        if (minDis > Dis)
        {
            minDis = Dis;
            a1 = i, b1 = j, c1 = k;
        }

        if (op1 <= op2 && op1 <= op3)
        {
            i++;
        }
        else if (op2 <= op1 && op2 <= op3)
        {
            j++;
        }
        else
        {
            ++k;
        }
    }
    // 输出结果
    cout << "最小距离为: " << minDis << endl;
    cout << "对应的三元组为: (" << a[a1] << ", " << b[b1] << ", " << c[c1] << ")" << endl;
}


void FindPos(int a[], int n)
{
    int res = 1;
    MergeSort408(a, 0, n - 1);
    for (int i = 0; i < n; ++i)
    {
        if (a[i] == res) res++;
    }
    cout << res;
}
#pragma endregion

#pragma region 2024真题寻找唯一拓扑排序序列
#define MAXV 10
typedef struct
{
    int numVertices, numEdges;
    char VerticesList[MAXV];
    int Edge[MAXV][MAXV];
}MGraph;

// 辅助函数：初始化图为空图
void InitGraph(MGraph& G, int numV, const char* vertices) {
    G.numVertices = numV;
    G.numEdges = 0;
    for (int i = 0; i < numV; ++i) {
        G.VerticesList[i] = vertices[i];
    }
    memset(G.Edge, 0, sizeof(G.Edge));
}

// 辅助函数：添加有向边 from -> to
void AddEdge(MGraph& G, int from, int to) {
    if (G.Edge[from][to] == 0) {
        G.Edge[from][to] = 1;
        G.numEdges++;
    }
}

int uniquely(MGraph G)
{
    //！！！拓扑排序的数据结构！！！
    //入度用vector存储
    vector<int> inDegree(G.numVertices);
    //图使用二维vector存储，即类似邻接表存储其出度所对应的顶点，
    // 便于后续在入度数组中直接定位,将入度-1
    //
    vector<vector<int>> graph(G.numVertices);
    for (int i = 0; i < G.numVertices; ++i)
    {
        for (int j = 0; j < G.numVertices; ++j)
        {
            if (G.Edge[j][i] == 1)
            {
                //构造邻接表
                graph[j].push_back(i);
                ++inDegree[i];
            }

        }
    }
    int cnt = 0;
    queue<int> q;
    //先遍历入度为0的节点
    for (int i = 0; i < G.numVertices; ++i)
    {
        if (inDegree[i] == 0)
        {
            cnt++;
            if (cnt > 1)return 0;
            q.push(i);
        }

    }

    while (!q.empty())
    {
        int top = q.front();
        q.pop();
        int cnt = 0;
        //将所有该点连接的顶点入度-1
        for (auto next : graph[top])
        {
            inDegree[next]--;
            if (inDegree[next] == 0)
            {
                //记得压入入度为0的结点
                q.push(next);
                cnt++;
            }
            if (cnt > 1)return 0;

        }
    }
    //判断有环的情况
    for (int i = 0; i < G.numVertices; ++i)
    {
        if (inDegree[i] != 0)return 0;
    }
    return 1;

}
//优化版本，直接在邻接矩阵中操作
int uniquely2(MGraph G)
{
    vector<int> inDegree(G.numVertices);
    for (int i = 0; i < G.numVertices; ++i)
    {
        for (int j = 0; j < G.numVertices; ++j)
        {
            if (G.Edge[j][i] == 1)
            {
                ++inDegree[i];
            }

        }
    }
    int cnt = 0;
    queue<int> q;
    //先遍历入度为0的节点
    for (int i = 0; i < G.numVertices; ++i)
    {
        if (inDegree[i] == 0)
        {
            cnt++;
            if (cnt > 1)return 0;
            q.push(i);
        }

    }

    while (!q.empty())
    {
        int top = q.front();
        q.pop();
        int cnt = 0;
        //将所有该点连接的顶点入度-1
        for (int next = 0; next < G.numVertices; ++next)
        {
            if (G.Edge[top][next] == 1)
            {
                inDegree[next]--;
                if (inDegree[next] == 0)
                {
                    //记得压入入度为0的结点
                    q.push(next);
                    cnt++;
                }
                if (cnt > 1)return 0;
            }


        }
    }
    //判断有环的情况
    for (int i = 0; i < G.numVertices; ++i)
    {
        if (inDegree[i] != 0)return 0;
    }
    return 1;

}
#pragma endregion

#pragma region 25年最大乘积
void CalMulSum(int a[], int res[], int n)
{
    int NerMax = INT_MAX;
    int PosMax = INT_MIN;
    int PosMaxi = -1;
    int NerMaxi = -1;


    for (int i = 0; i < n; ++i)
    {

        //////!!!!!!! 
        if (NerMaxi < i || PosMaxi < i)
        {
            NerMax = INT_MAX;
            PosMax = INT_MIN;
            for (int k = i; k < n; ++k)
            {
                /////!!!!!!!

                ///////!!!!!!!
                if (NerMax > a[k])
                {
                    NerMaxi = k;
                    NerMax = a[k];
                }

                if (PosMax < a[k])
                {
                    PosMax = a[k];
                    PosMaxi = k;
                }

            }
        }

        //////!!!!!!!
        if (a[i] < 0) res[i] = a[i] * NerMax;
        else res[i] = a[i] * PosMax;
    }
    for (int i = 0; i < n; ++i)
    {
        cout << res[i] << " ";
    }
}
void CalMulSumPro(int a[], int res[], int n)
{
    int NerMax = a[n - 1];
    int PosMax = a[n - 1];
    for (int i = n - 1; i >= 0; --i)
    {

        //////!!!!!!! 
        if (NerMax > a[i]) NerMax = a[i];
        if (PosMax < a[i]) PosMax = a[i];
        //////!!!!!!!
        if (a[i] < 0) res[i] = a[i] * NerMax;
        else res[i] = a[i] * PosMax;
    }
    for (int i = 0; i < n; ++i)
    {
        cout << res[i] << " ";
    }
}
void CalMulSumMy(int* a, int res[], int n)
{
    int PosMax = INT_MIN, NegMax = INT_MAX;  // 都为0也可
    for (int i = n - 1; i >= 0; --i)
    {
        if (a[i] > 0)
        {
            if (a[i] > PosMax)  PosMax = a[i];
            res[i] = a[i] * PosMax;
        }
        else if (a[i] < 0)
        {
            if (a[i] < NegMax)NegMax = a[i];
            res[i] = a[i] * NegMax;
        }
        else res[i] = 0;
    }
}
// 辅助函数：打印原始数组
void printArray(int a[], int n) {
    cout << "原数组:   ";
    for (int i = 0; i < n; ++i) {
        cout << a[i] << " ";
    }
    cout << endl;
}
#pragma endregion

#pragma region 2026算法题二叉树搜索真题
//res[0]初始化为INT_MAX
///递归到叶节点，自底向上运行
void Least(TreeNode* T, int K, TreeNode* res[], int& cnt, int& minAbs)
{
    if (!T) return;
    if (T->data < K)
    {
        Least(T->right, K, res, cnt, minAbs);
    }
    else if (T->data == K)
    {
        res[0] = T;
        minAbs = 0;
        cnt = 1;
        return;
    }
    else Least(T->left, K, res, cnt, minAbs);

    int abs = (T->data - K > 0) ? T->data - K : K - T->data;
    if (minAbs > (abs))
    {
        minAbs = abs;
        res[0] = T;
        cnt = 1;
    }
    else if (minAbs == (abs))
    {
        res[cnt++] = T;
    }
    else
    {
        return;
    }
}

void FindClosetNodes(TreeNode* root, int k)
{
    TreeNode* res[2];

    int cnt = 0;

    TreeNode* cur = root;
    int minDiff = INT_MAX;
    while (cur)
    {
        int diff = (cur->data > k) ? cur->data - k : k - cur->data;
        if (diff > minDiff)
        {
            minDiff = diff;
            res[0] = cur;
            cnt = 1;
        }
        else if (diff == minDiff)
        {
            res[cnt++] = cur;
        }
        if (cur->data == k) break;
        else if (cur->data > k) cur = cur->left;
        else cur = cur->right;
    }
    // 4. 按题目要求输出结果
    for (int i = 0; i < cnt; ++i) {
        std::cout << "绝对值: " << minDiff << ", 节点关键字: " << res[i]->data << std::endl;
    }
}
#pragma endregion

#pragma region 2022 二叉排序树的证明
typedef struct {                    // MAX_SIZE 为已定义常量
    int SqBiTNode[MaxSize];   // 保存二叉树结点值的数组
    int ElemNum;                    // 实际占用的数组元素个数
}SqBiTree;
bool JudgeBSTHelper(SqBiTree root, int j, int& prev)
{
    if (j >= root.ElemNum || root.SqBiTNode[j] == -1)return true;

    if (!JudgeBSTHelper(root, 2 * j + 1, prev)) return false;
    if (root.SqBiTNode[j] <= prev) return false;

    prev = root.SqBiTNode[j];

    return JudgeBSTHelper(root, 2 * j + 2, prev);

}
// 主调函数
bool JudgeBinTree(SqBiTree T) {
    // 题目已知节点均为正整数，所以初始前驱可以设为 -1（空节点的值也是-1，正好作为极小值）
    int prev = -1;
    return JudgeBSTHelper(T, 0, prev);
}
#pragma endregion
//int cur = root.SqBiTNode[i];
//int l = root.SqBiTNode[2 * i + 1];
//int r = root.SqBiTNode[2 * i + 2];
//if (l != -1 && r != -1)
//{
//    if (l < cur && r > cur) continue;
//}
//else if (l != -1) if (l < cur) continue;
//else if (r != -1) if (r > cur) continue;
//else
//{
//    return true;
//}
//return false;

#pragma region 2013找众数摩尔投票法

// （1）暴力解题思路为：先排序，然后取中位数，再遍历数组，统计中位数出现的次数，
// 如果小于n/2，则return -1， 如果大于 则为众数
// （2）取中位数的原因，如果中位数不是众数，那么其他数更不可能是众数

int MoerVote(int a[], int n)
{
    int candiate = a[0];
    int cnt = 0;
    for (int i = 1; i < n; ++i)
    {
        if (a[i] != candiate)
        {
            if (cnt > 0)
            {
                cnt--;
            }
            else
            {
                candiate = a[i];
                cnt++;
            }
        }
        else cnt++;
    }

    cnt = 0;
    for (int i = 0; i < n; ++i) if (a[i] == candiate) cnt++;

    return candiate > (n / 2) ? candiate : -1;
}
#pragma endregion


void main()
{

#pragma region 2010数组左移p
    //int case1[] = { 0, 1,2,3,4,5,6,7,8 };
    //int case2[] = { 0, 1,2,3,4,5,6,7,8 };
    //int case3[] = { 0, 1,2,3,4,5,6,7,8 };
    //int case4[] = { 0, 1,2,3,4,5,6,7,8 };
    //int case5[] = { 0, 1,2,3,4,5,6,7,8 };
    //MoveArrayPro(case1, 9, 1);
    //cout << endl;
    //MoveArrayPro(case2, 9, 2);
    //cout << endl;
    //MoveArrayPro(case3, 9, 3);
    //cout << endl;
    //MoveArray(case4, 9, 4);
    //cout << endl;
    //MoveArray(case5, 9, 5);
#pragma endregion

#pragma region 13摩尔
    int a5[] = { 1,1,2,1,3,2,4,4,4,5 };
    int a1[] = { 1,1,2,2,3,2,4,4,4,5 };
    int a2[] = { 1,1,2,6,6,6,4,4,6,5 };
    cout << MoerVote(a5, 10) << endl;
    cout << MoerVote(a2, 10) << endl;
    cout << MoerVote(a1, 10) << endl;
#pragma endregion


#pragma region 二叉树转中缀表达式2017
//// 构造叶子节点
//BTree* a = CreateBNode("a");
//BTree* b = CreateBNode("b");
//BTree* c = CreateBNode("c");
//BTree* d = CreateBNode("d");
//// 构造运算符节点：-(d)
//BTree* neg_d = CreateBNode("-", nullptr, d);
//// 构造 *(c, -(d))
//BTree* mul_c_neg = CreateBNode("*", c, neg_d);
//// 构造 +(a, b)
//BTree* add_a_b = CreateBNode("+", a, b);
//// 构造根节点 *( +(a,b), *(c, -(d)) )
//BTree* root = CreateBNode("*", add_a_b, mul_c_neg);
//// 调用题目要求的输出函数
//cout << "算法输出结果: ";
//PrintInExpression(root);
//cout << "真题样例结果: (a+b)*(c*(-d))" << endl;
//
//BTree* t1 = CreateBNode("-",
//    CreateBNode("*",
//        CreateBNode("+", CreateBNode("a"), CreateBNode("b")),
//        CreateBNode("-", CreateBNode("c"), CreateBNode("d"))
//    ),
//    CreateBNode("/", CreateBNode("e"), CreateBNode("f"))
//);
//
//PrintInExpression(t1);
//BTree* t2 = CreateBNode("-",
//    CreateBNode("+",
//        CreateBNode("-", nullptr, CreateBNode("a")),
//        CreateBNode("*",
//            CreateBNode("b"),
//            CreateBNode("-", nullptr, CreateBNode("c"))
//        )
//    ),
//    CreateBNode("d")
//);
//
//PrintInExpression(t2);
//BTree* t3 = CreateBNode("/",
//    CreateBNode("*",
//        CreateBNode("+", CreateBNode("12"), CreateBNode("34")),
//        CreateBNode("-", CreateBNode("56"), CreateBNode("78"))
//    ),
//    CreateBNode("90")
//);
//
//PrintInExpression(t3);
//BTree* t4 = CreateBNode("+",
//    CreateBNode("a"),
//    CreateBNode("+",
//        CreateBNode("b"),
//        CreateBNode("+",
//            CreateBNode("c"),
//            CreateBNode("+",
//                CreateBNode("d"),
//                CreateBNode("+", CreateBNode("e"), CreateBNode("f"))
//            )
//        )
//    )
//);
//
//PrintInExpression(t4);
//BTree* t5 = CreateBNode("+",
//    CreateBNode("+",
//        CreateBNode("+",
//            CreateBNode("+",
//                CreateBNode("+", CreateBNode("a"), CreateBNode("b")),
//                CreateBNode("c")
//            ),
//            CreateBNode("d")
//        ),
//        CreateBNode("e")
//    ),
//    CreateBNode("f")
//);
//
//PrintInExpression(t5);
//BTree* t6 = CreateBNode("/",
//    CreateBNode("-",
//        CreateBNode("+", CreateBNode("a"), CreateBNode("b")),
//        CreateBNode("*", CreateBNode("c"), CreateBNode("d"))
//    ),
//    CreateBNode("+", CreateBNode("e"), CreateBNode("f"))
//);
//
//PrintInExpression(t6);
//BTree* t7 = CreateBNode("-", nullptr,
//    CreateBNode("*",
//        CreateBNode("+", CreateBNode("a"), CreateBNode("b")),
//        CreateBNode("-", CreateBNode("c"), CreateBNode("d"))
//    )
//);
//
//PrintInExpression(t7);
#pragma endregion

#pragma region 2019链表换序案例
//int a1[] = { 1,2,3,4,5,6,7,8,9,10 };
//testReverseList(a1, 10);
//
//int a2[] = { 1,2,3,4,5,6,7,8,9,10,11 };
//testReverseList(a2, 11);
//
//int a3[] = { 12,11,10,9,8,7,6,5,4,3,2,1 };
//testReverseList(a3, 12);
//
//int a4[] = { 7,7,7,7,7,7,7,7,7,7 };
//testReverseList(a4, 10);
//
//int a5[] = { 1,1,2,2,3,3,4,4,5,5 };
//testReverseList(a5, 10);
//
//int a6[] = { -5,-4,-3,-2,-1,0,1,2,3,4,5 };
//testReverseList(a6, 11);
//
//int a7[] = { -3,0,7,7,-1,2,9,0,-3,4,8,-2 };
//testReverseList(a7, 12);
//
//int a8[] = { 10,20,30,40,50,60,70,80,90,100,110,120,130 };
//testReverseList(a8, 13);
//
//int a9[] = { 5,3,8,1,9,2,7,4,6,0,12,11,10,13 };
//testReverseList(a9, 14);
//
//int a10[] = { 1,2,3,4,5,6,5,4,3,2,1 };
//testReverseList(a10, 11);
//
//int a11[] = { 1,12,2,11,3,10,4,9,5,8,6,7 };
//testReverseList(a11, 12);
//
//int a12[] = { 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15 };
//testReverseList(a12, 15);
//
//int a13[] = { 9,8,7,6,5,4,3,2,1,0 };
//testReverseList(a13, 10);
//
//int a14[] = { -1,-2,-3,-4,-5,-6,-7,-8,-9,-10,-11 };
//testReverseList(a14, 11);
#pragma endregion

//int amm[11] = { -5, 18, 24, 123, 32, 21 , 5, 13, 2,  21, 1 };
//FindPos(amm, 11);

#pragma region 2022
// 案例1：T1树 (true)
SqBiTree t1 = { {40, 25, 60, -1, 30, -1, 80, -1, -1, 27}, 10 };
printf("Case 1 (T1): %s\n", JudgeBinTree(t1) ? "true" : "false");

// 案例2：T2树 (false)
SqBiTree t2 = { {40, 50, 60, -1, 30, -1, -1, -1, -1, 35}, 11 };
printf("Case 2 (T2): %s\n", JudgeBinTree(t2) ? "true" : "false");

// 案例3：全局违规 (false)
SqBiTree t3 = { {10, 5, 15, -1, 12}, 5 };
printf("Case 3 (Global): %s\n", JudgeBinTree(t3) ? "true" : "false");

// 案例4：相等值 (false)
SqBiTree t4 = { {10, 10, -1}, 3 };
printf("Case 4 (Equal): %s\n", JudgeBinTree(t4) ? "true" : "false");

// 案例5：空树 (true)
SqBiTree t5 = { {0}, 0 };
printf("Case 5 (Empty): %s\n", JudgeBinTree(t5) ? "true" : "false");

// 案例6：单节点 (true)
SqBiTree t6 = { {5}, 1 };
printf("Case 6 (Single): %s\n", JudgeBinTree(t6) ? "true" : "false");

// 案例7：左斜树 (true)
SqBiTree t7 = { {3, 2, -1, 1}, 4 };
printf("Case 7 (Left Skew): %s\n", JudgeBinTree(t7) ? "true" : "false");

// 案例8：右斜树 + 越界 (true)
SqBiTree t8 = { {1, -1, 2, -1, -1, -1, 3}, 7 };
printf("Case 8 (Right Skew): %s\n", JudgeBinTree(t8) ? "true" : "false");

#pragma endregion

#pragma region 2024唯一拓扑测试案例


//MGraph G1;
//InitGraph(G1, 4, "ABCD"); // 4个顶点：A(0), B(1), C(2), D(3)

//// 构造菱形：A -> B, A -> C, B -> D, C -> D
//AddEdge(G1, 0, 1); // A -> B
//AddEdge(G1, 0, 2); // A -> C
//AddEdge(G1, 1, 3); // B -> D
//AddEdge(G1, 2, 3); // C -> D

//MGraph G2;
//InitGraph(G2, 4, "ABCD"); // 4个顶点：A(0), B(1), C(2), D(3)

//// 构造单链：A -> B -> C -> D
//AddEdge(G2, 0, 1); // A -> B
//AddEdge(G2, 1, 2); // B -> C
//AddEdge(G2, 2, 3); // C -> D

///* 邻接矩阵形态：
//   0 1 0 0
//   0 0 1 0
//   0 0 0 1
//   0 0 0 0
//*/
//MGraph G3;
//InitGraph(G3, 4, "ABCD"); // 4个顶点：A(0), B(1), C(2), D(3)

//// 构造单链：A -> B -> C -> D
//AddEdge(G3, 0, 1); // A -> B
//AddEdge(G3, 1, 2); // B -> C
//AddEdge(G3, 2, 0); // C -> D
//AddEdge(G3, 3, 0); // C -> D

//cout << "我是有向无环图，且有多个菱形" << uniquely(G1) << endl;
//cout << "我是有向无环图，且单链序列" << uniquely(G2) << endl;
//cout << "我是有环图" << uniquely(G3) << endl;
#pragma endregion

#pragma region 2025最大乘积
    //int a[4] = { 1, 4, -9, 6 };
    //// ---------------- 案例 1：混合正负数（常规情况） ----------------
    //int case1[] = { 1, 4, -9, 6, -3, 2, 5, -1, 8, -2, 3 };
    //int n1 = sizeof(case1) / sizeof(case1[0]);
    //int* res = new int[11];
    //int* res1 = new int[11];
    //cout << "--- 测试案例 1 ---" << endl;
    //printArray(case1, n1);
    //CalMulSumMy(case1, res, n1);//printArray(res, n1);
    //cout << endl;
    //CalMulSumPro(case1, res1, n1);
    //cout << endl;
    //printArray(res1, n1);
    //// ---------------- 案例 2：全是正数（包含 0） ----------------
    //int case2[] = { 2, 5, 0, 3, 8, 1, 9, 4, 7, 6, 1 };
    //int n2 = sizeof(case2) / sizeof(case2[0]);
    //int* res1 = new int[11];
    //cout << "--- 测试案例 2 ---" << endl;
    //printArray(case2, n2);
    //CalMulSumPro(case2, res1, n2);
    //cout << endl;
    // //// ---------------- 案例 3：全是负数（没有正数，包含 0） ----------------
    //int case3[] = { -1, -5, -2, -9, -3, 0, -8, -4, -6, -7, -3 };
    //int n3 = sizeof(case3) / sizeof(case3[0]);
    //int* res2 = new int[11];
    //cout << "--- 测试案例 3 ---" << endl;
    //printArray(case3, n3);
    //CalMulSumPro(case3, res2, n3);
    //cout << endl;
    //// ---------------- 案例 4：递减序列（考验倒序寻找极值） ----------------
    //int case4[] = { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, -5 };
    //int n4 = sizeof(case4) / sizeof(case4[0]);
    //int* res3 = new int[11];
    //cout << "--- 测试案例 4 ---" << endl;
    //printArray(case4, n4);
    //CalMulSumPro(case4, res3, n4);
    //cout << endl;
#pragma endregion

#pragma region 2026算法题二叉树搜索真题
//// 案例1
//TreeNode* root1 = nullptr;
//int vals1[] = { 5,3,7,2,4,6,8,1,0,9 };
//for (int v : vals1) root1 = insert(root1, v);
//TreeNode* res1[10];
//int cnt1 = 0, minAbs1 = INT_MAX;
//Least(root1, 5, res1, cnt1, minAbs1);
//cout << "Case1: minAbs=" << minAbs1 << " cnt=" << cnt1 << " nodes: ";
//for (int i = 0; i < cnt1; i++) cout << res1[i]->data << " ";
//cout << endl;
//
//// 案例2
//TreeNode* root2 = nullptr;
//int vals2[] = { 10,5,15,3,7,13,18,1,6,12 };
//for (int v : vals2) root2 = insert(root2, v);
//TreeNode* res2[10];
//int cnt2 = 0, minAbs2 = INT_MAX;
//Least(root2, 8, res2, cnt2, minAbs2);
//cout << "Case2: minAbs=" << minAbs2 << " cnt=" << cnt2 << " nodes: ";
//for (int i = 0; i < cnt2; i++) cout << res2[i]->data << " ";
//cout << endl;
//
//// 案例3
//TreeNode* root3 = nullptr;
//int vals3[] = { 10,5,15,3,7,12,18,1,4,9,11 };
//for (int v : vals3) root3 = insert(root3, v);
//TreeNode* res3[10];
//int cnt3 = 0, minAbs3 = INT_MAX;
//Least(root3, 8, res3, cnt3, minAbs3);
//cout << "Case3: minAbs=" << minAbs3 << " cnt=" << cnt3 << " nodes: ";
//for (int i = 0; i < cnt3; i++) cout << res3[i]->data << " ";
//cout << endl;
#pragma endregion





return;
}