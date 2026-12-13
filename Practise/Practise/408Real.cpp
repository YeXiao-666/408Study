#include<iostream>
#include<vector>
#include <queue>
#include <stack>
#include <cassert>
#define MaxSize 100
using namespace std;
#define MAXV 10
typedef struct
{
	int numVertices, numEdges;
	char VerticesList[MAXV];
	int Edge[MAXV][MAXV];
}MGraph;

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
struct BinNode {
	int weight;
	BinNode* left, * right;
};

struct SqBiTNode {
	int SqBiTNode[MaxSize];
	int Elemnum;
};

#pragma endregion
#pragma region 并查集数组
#define MAX_SIZE 10   // 定义并查集的最大容量

// Task 1: 定义一个并查集 (用长度为n的数组实现)
// UFS[i] < 0 表示 i 是根节点，且绝对值 |UFS[i]| 表示该集合的节点总数
// UFS[i] >= 0 表示 i 的直接父节点是 UFS[i]
int UFS[MAX_SIZE];

//// 初始化并查集
//// 考点：初始化时，必须将所有元素设为独立集合，规模均为1（存放-1）
//void Initial(int n) {
//	for (int i = 0; i < n; i++) {
//		UFS[i] = -1;
//	}
//}
//
//// Task 3: 实现并查集的基本操作 —— 查 Find (带路径压缩)
//// 作用：返回元素 x 所属集合的根节点，并顺手将路径上的节点直接挂到根上
//int Find(int x) {
//	// 递归边界：找到了根节点（值为负数）
//	if (UFS[x] < 0) {
//		return x;
//	}
//
//	// 逻辑跃迁：递归寻找根节点，并在回溯归位时执行路径压缩
//	// 这里是408大题极易漏写的得分点，将当前节点的父指针直接指向最终找到的根
//	UFS[x] = Find(UFS[x]);
//
//	return UFS[x];
//}
//
//// Task 2: 实现并查集的基本操作 —— 并 Union (按规模合并 / Union by Size)
//// 作用：将元素 x 和 y 所在的两个集合合并，小树并入大树
//void Union(int x, int y) {
//	int root_x = Find(x);
//	int root_y = Find(y);
//
//	// 若已经属于同一个集合，则无需合并
//	if (root_x == root_y) {
//		return;
//	}
//
//	// 核心心法：小树并入大树 (按规模合并)
//	// 注意：UFS中根节点存的是负数，负数越小，代表集合规模越大 (绝对值大)
//	if (UFS[root_x] < UFS[root_y]) {
//		// 此时 |UFS[root_x]| > |UFS[root_y]|，x 所在的树节点更多
//		UFS[root_x] += UFS[root_y]; // 将 y 的规模累加给 x
//		UFS[root_y] = root_x;       // y 所在树的根节点认 root_x 为父
//	}
//	else {
//		// y 所在的树规模更大，或者两者规模相等
//		UFS[root_y] += UFS[root_x]; // 将 x 的规模累加给 y
//		UFS[root_x] = root_y;       // x 所在树的根节点认 root_y 为父
//	}
//}
 //测试代码
 // --- 辅助可视化函数 ---
void PrintArray(const char* msg) {
    std::cout << msg << "\n[ ";
    for (int i = 0; i < MAX_SIZE; ++i) {
        if (UFS[i] >= 0) std::cout << " "; // 对齐负号
        std::cout << UFS[i] << (i == MAX_SIZE - 1 ? " " : ", ");
    }
    std::cout << "]\n";
}
// 递归打印单棵树的层级结构
void PrintTreeRecursive(int node, int depth, const std::string& prefix) {
    if (depth == 0) {
        std::cout << "根节点 " << node << " (集合规模: " << -UFS[node] << ")\n";
    }

    // 收集该节点的所有子节点
    std::vector<int> children;
    for (int i = 0; i < MAX_SIZE; ++i) {
        if (UFS[i] == node) {
            children.push_back(i);
        }
    }

    // 递归打印子树
    for (size_t i = 0; i < children.size(); ++i) {
        int child = children[i];
        std::cout << prefix << (i == children.size() - 1 ? "└── " : "├── ");
        std::cout << "子节点 " << child << "\n";
        // 继续向下查找该子节点的后代
        PrintTreeRecursive(child, depth + 1, prefix + (i == children.size() - 1 ? "    " : "│   "));
    }
}

// 打印整个森林（所有根节点及子树）
void PrintForest(const char* msg) {
    std::cout << "\n==== " << msg << " ====\n";
    for (int i = 0; i < MAX_SIZE; ++i) {
        if (UFS[i] < 0) { // 负数代表该节点是当前集合的根
            PrintTreeRecursive(i, 0, "");
        }
    }
    std::cout << "========================\n";
}

// 初始化：全部置为 -1，代表10个独立的集合，规模均为 1
void Init() {
    for (int i = 0; i < MAX_SIZE; ++i) UFS[i] = -1;
    PrintArray("==== 初始化 (Initial State) ====");
    PrintForest("初始树形状态 (10 个孤立节点)");
}
// 核心操作 1：查 (带路径压缩)
int Find(int x) {
    // 递归基：值为负数，说明找到了龙头老大
    if (UFS[x] < 0) return x;

    // 递归向上传递寻找根节点
    int root = Find(UFS[x]);

    // 核心考点：递归回溯阶段执行路径压缩
    // 如果当前节点的直接父亲不是根节点，则将其拍平挂到根节点下
    if (UFS[x] != root) {
        std::cout << "  -> 触发路径压缩: 将节点 " << x
            << " 的父节点从 " << UFS[x] << " 直接修改为根节点 " << root << "\n";
        UFS[x] = root; // 核心压缩赋值
        PrintArray("  -> 压缩后数组状态:");
    }

    return root;
}
// 核心操作 2：并 (按规模合并 Union by Size)
void Union(int x, int y) {
    int root_x = Find(x);
    int root_y = Find(y);

    if (root_x == root_y) return; // 已在同一集合

    std::cout << "\n执行 Union(" << x << ", " << y << "): \n";

    // 注意：存的是负数规模，值越小说明绝对规模越大 (小树并入大树)
    if (UFS[root_x] <= UFS[root_y]) {
        UFS[root_x] += UFS[root_y]; // 大树合并小树规模
        UFS[root_y] = root_x;       // 小树根节点认大树根节点为父
        std::cout << "  (规模判定: " << root_x << " 规模 >= " << root_y << ") 将节点 "
            << root_y << " 挂载到 " << root_x << " 下\n";
    }
    else {
        UFS[root_y] += UFS[root_x];
        UFS[root_x] = root_y;
        std::cout << "  (规模判定: " << root_y << " 规模 > " << root_x << ") 将节点 "
            << root_x << " 挂载到 " << root_y << " 下\n";
    }
    PrintArray("  => Union完成后的状态:");
}
#pragma endregion


void MergeSort408(int a[], int l, int r)
{
	if (l >= r)return;

	int m = (l + r) >> 1;
	MergeSort408(a, l, m);
	MergeSort408(a, m + 1, r);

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

#pragma region 2011找两数组中位数

int findMid(int A[], int B[], int n)
{
	int cnt = 0;
	int l =0, r = 0;
	while (l < n && r < n)
	{
		if (A[l] <= B[r])
		{
			if (cnt == n - 1) return A[l];
			l++;
			cnt++;
		}
		else 
		{
			if (cnt == n - 1) return B[r];
			r++;
			cnt++;
		}
	}
	return -1; // 实际走不到这里，为了代码规范性加上
}
#pragma endregion

#pragma region 2012共同后缀

LinkNode* CoPostfix(LinkNode* l, LinkNode* r)
{
	LinkNode* f1 = l, * f2 = r;

	while (f1 != f2)
	{
		f1 = (f1 == nullptr) ? r : f1->link;
		f2 = (f2 == nullptr) ? l : f2->link;
	}
	return f1;
}
#pragma endregion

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

#pragma region 2014WPL


int Wpl(BinNode* root, int depth)
{
	if (root == nullptr) return 0;
	if (!root->left && !root->right) return depth * root->weight;

	return Wpl(root->left, depth + 1) + Wpl(root->right, depth + 1);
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
	res[i++] = '(';
	MidOrder(root->left, res, i);
	res[i++] = root->data[0];

	MidOrder(root->right, res, i);
	res[i++] = ')';
}
void MyInOrder(BTree* root, char res[], int& i)
{
	if (!root) return;
	MidOrder(root->left, res, i);
	res[i++] = root->data[0];
	MidOrder(root->right, res, i);

}

void InOrderPro(BTree* T, int depth)
{
	if (!T)return;

	if (!T->left && !T->right)
	{
		cout << T->data; // 直接输出 char 数组即可
		return;
	}
	if (depth > 1) cout << '(';

	InOrderPro(T->left, depth + 1);
	cout << T->data;
	InOrderPro(T->right, depth + 1);
	// 6. 非根节点，加右括号闭合
	if (depth > 1) cout << ")";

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

#pragma region 快排 或者堆2016

void AdjstDwn(int A[], int i, int n)
{
	while (i < n)
	{
		int maxidx = i;
		int l = i * 2 + 1, r = i * 2 + 2;

		if (l < n && A[l] > A[maxidx])maxidx = l;
		if (r < n && A[r] > A[maxidx])maxidx = r;
		if (maxidx == i)return;
		swap(A[maxidx], A[i]);
		i = maxidx;
	}
}
int Distrbute(int A[], int n)
{
	for (int i = (n / 2) - 1; i >= 0; --i)
	{
		AdjstDwn(A, i, n);
	}

	int n2 = (n % 2 == 1) ? n / 2 + 1 : n / 2;

	for (int i = n - 1; i >= n - n2; --i) {
		swap(A[0], A[i]);       // 堆顶（当前最大值）换到当前末尾
		AdjstDwn(A, 0, i);      // 堆大小缩小为 i，重新调整
	}
	return n - n2;
}

int patition(int a[], int l, int r)
{
	int i = l, j = r;
	while (i < j)
	{
		while (i < j && a[j] >= a[l])--j;
		while (i < j && a[i] <= a[l])++i;
		swap(a[i], a[j]);
	}
	swap(a[l], a[i]);
	return i;
}

int QuickSe(int a[], int n)
{
	int l = 0, r = n - 1;
	int n1 = n / 2;      // A1 的大小（较小的集合）
	int n2 = n - n1;     // A2 的大小（较大的集合）
	while (l <= r)
	{
		int i = patition(a, l, r);

		if (i == n1 - 1)return i;
		else if (i > n1 - 1) r = i - 1;
		else l = i + 1;
	}
	return n1 - 1;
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

int dis(int a, int b)
{
	return (a > b) ? a - b : b - a;
}

int isMin(int a, int b, int c)
{
	if (a <= b && a <= c) return a;
	else if (b <= a && b <= c) return b;
	else return c;
}
int MyFindMin(int a[], int b[], int c[], int l, int m, int n)
{
	int i = 0, j = 0, k = 0;
	int res = INT_MAX;
	int a1, b1, c1;

	while (i < l && j < m && k < n)
	{
		int D = dis(a[i], b[j]) + dis(a[i], c[k]) + dis(b[j], c[k]);

		res = min(res, D);

		if (a[i] <= b[j] && a[i] <= c[k]) i++;
		else if (b[j] <= a[i] && b[j] <= c[k]) j++;
		else k++;
	}
	return res;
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

#pragma region 2022 二叉搜索树判定
bool InOrder(SqBiTNode root, int i, int* prev)
{
	if (i >= root.Elemnum || root.SqBiTNode[i] == -1) return true;

	//遍历到左子树最左结点， 如果中途有不成立的就返回false
	if (!InOrder(root, 2 * i + 1, prev)) return false;


	//升序开始，处理当前节点（每颗子树的根节点中序），当前结点严格大于之前的结点, 初始 最左结点大于 INT_MIN
	if (root.SqBiTNode[i] <= *prev) return false;

	//设为前驱，即当前节点
	*prev = root.SqBiTNode[i];

	return InOrder(root, 2 * i + 2, prev);

}
bool isBinSTree(SqBiTNode root)
{
	int prev = INT_MIN;          // 或更小的值，确保第一个结点能通过
	return InOrder(root, 0, &prev);
}

// 辅助函数：安全构造 SqBiTNode，避免 C++ 指定初始化器报错
SqBiTNode createTree(int arr[], int elemNum) {
	SqBiTNode node;
	node.Elemnum = elemNum;
	for (int i = 0; i < elemNum; i++) {
		node.SqBiTNode[i] = arr[i];
	}
	return node;
}

// 测试执行辅助函数
void test_case(const char* name, SqBiTNode root, bool expected) {
	bool result = isBinSTree(root);
	printf("%-30s 预期: %-5s 实际: %-5s %s\n",
		name,
		expected ? "true" : "false",
		result ? "true" : "false",
		result == expected ? "[通过]" : "[失败]");
}
#pragma endregion

#pragma region 2023统计出度大于入度，邻接矩阵的遍历

int printVM(MGraph G)
{
	int n = G.numVertices;
	int* ind = new int[n](), *outd = new int[n]();
	for (int i = 0; i < n; ++i)
	{
		for (int j = 0; j < n; ++j)
		{
			if (G.Edge[i][j] == 1)
			{
				ind[j]++, outd[i]++;
			}
		}
	}
	int cnt = 0;
	for (int i = 0; i < n; ++i)
	{
		if (outd[i] > ind[i])
		{
			cout << G.VerticesList[i];
			cnt++;
		}
	}
	// 释放内存（注意必须分开写）
	delete[] ind;
	delete[] outd;
	return cnt;
}


int printVAdj(ALGraph G)
{
	int n = G.n;
	int* ind = new int[n](), * outd = new int[n]();
	for (int i = 0; i < n; ++i)
	{
		ArcNode* cur = G.vertices[i].firstarc;
		
		while (cur)
		{
			int idx = cur->adjvex;
			outd[i]++, ind[idx]++;
			cur = cur->next;
		}
	}
	int cnt = 0;
	for (int i = 0; i < n; ++i)
	{
		if (outd[i] > ind[i])
		{
			cout << G.vertices[i].data;
			cnt++;
		}
	}
	// 释放内存（注意必须分开写）
	delete[] ind;
	delete[] outd;
	return cnt;
}
#pragma endregion

int FindMid(int A[], int B[], int n)
{
	int cnt = 0, l = 0, r = 0;

	while (l < n && r < n)
	{
		if (A[l] < B[r])
		{
			cnt++;
			if (cnt == n)return A[l];
			l++;
		}
		else
		{
			cnt++;
			if (cnt == n)return B[r];
			r++;
		}
	}

}

#pragma region 2024真题寻找唯一拓扑排序序列

// ================= 辅助函数 =================
void InitGraph(MGraph& G, int numV, const char* vertices) {
	G.numVertices = numV;
	G.numEdges = 0;
	for (int i = 0; i < numV; ++i) {
		G.VerticesList[i] = vertices[i];
	}
	memset(G.Edge, 0, sizeof(G.Edge));
}

void AddEdge(MGraph& G, int from, int to) {
	if (G.Edge[from][to] == 0) {
		G.Edge[from][to] = 1;
		G.numEdges++;
	}
}
//优化版本，使用数组模拟队列
int uniquely2(MGraph G)
{
	int n = G.numVertices;
	int ind[MAXV] = { 0 };

	for (int i = 0; i < n; ++i)
	{
		for (int j = 0; j < n; ++j)
		{
			if (G.Edge[i][j] == 1) ind[j]++;
		}
	}

	int q[MAXV]; 
	int f = 0, r = 0;
	int cnt = 0;
	for (int i = 0; i < n; ++i)
	{
		if (ind[i] == 0)
		{
			q[r++] = i;
			cnt++;
		}
		if (cnt > 1) {
			return 0;
		}
	}

	//r最多为0,不必考虑之后的f r的变化是吗，比如取余等，每个元素只需要入队一次
	//当r为0时，f = n-1， 此时遍历结束
	while (f < r)
	{
		int top = q[f++];
		
		cnt = 0;
		for (int i = 0; i < n; ++i)
		{
			if (G.Edge[top][i] == 1)
			{
				ind[i]--;
				if (ind[i] == 0)
				{
					q[r++] = i;
					cnt++;
				}
			}
		}
		// 如果同一时刻有超过1个入度为0的顶点，说明有分叉，排序不唯一
		if (cnt > 1) {
			return 0;
		}
	}

	// 4. 检查是否存在环路（有环则无法产生全部拓扑序列）
	return (r == n) ? 1 : 0;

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
// ================= 测试框架 =================
void runTest(int testId, MGraph& G, int expected) {
	cout << "========== 测试案例 " << testId << " ==========" << endl;
	cout << "顶点数: " << G.numVertices << ", 边数: " << G.numEdges << endl;

	int result = uniquely2(G);

	cout << "算法输出: " << result << " | 预期结果: " << expected;
	if (result == expected) cout << "  [ PASS ]" << endl;
	else cout << "  [ FAIL ]" << endl;
	cout << endl;
}
#pragma endregion

#pragma region 25年最大乘积
void CalMulSumPro(int a[], int res[], int n)
{
	//暴力解

	/*for (int i = 0; i < n; ++i)
	{
		int sum = INT_MIN;
		for (int j = i; j < n; ++j)
		{
			int t = a[i] * a[j];
			sum = max(sum, t);
		}
		res[i] = sum;
	}
	for (int i = 0; i < n; ++i) cout << res[i] << " ";*/

	int minV = INT_MAX, maxV = INT_MIN;
	for (int i = n - 1; i >= 0; --i)
	{
		if (a[i] > 0)
		{
			maxV = max(a[i], maxV);
			res[i] = maxV * a[i];
		}
		else
		{
			minV = min(a[i], minV);
			res[i] = minV * a[i];
		}
	}

}
// ==========================================
// 测试辅助函数：打印数组
// ==========================================
void printArray(int arr[], int n) {
	cout << "[";
	for (int i = 0; i < n; ++i) {
		cout << arr[i] << (i == n - 1 ? "" : ", ");
	}
	cout << "]";
}

// ==========================================
// 测试框架：执行单个测试案例
// ==========================================
void runTest(int testId, vector<int> input) {
	int n = input.size();
	int* a = new int[n];
	int* res = new int[n];

	// 将 vector 转为 C 风格数组，完全模拟题目输入
	for (int i = 0; i < n; ++i) a[i] = input[i];

	cout << "========== 测试案例 " << testId << " ==========" << endl;
	cout << "输入 A:   ";
	printArray(a, n);
	cout << endl;	

	// 调用你的算法
	CalMulSumPro(a, res, n);

	cout << "输出 res: ";
	printArray(res, n);
	cout << "\n" << endl;

	delete[] a;
	delete[] res;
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

void MyFirst(TreeNode* T, int K, TreeNode* res[], int& cnt, int& minAbs)
{
	int d = abs(T->data - K);

	if (d == 0)
	{
		res[0] = T; cnt = 1; minAbs = 0;
		return;
	}
	//沿途保存结点信息，只有发现【严格更小】的差值，才清空旧记录，重新开始存
	if (d < minAbs)
	{
		res[0] = T; cnt = 1; minAbs = d;
	}
	if (T->data > K)
	{
		//到了最终结点
		if (!T->left)
		{
			//防止保存该结点两次！！
			if (d == minAbs && res[0] != T)
			{
				res[1] = T; cnt = 2;
				return;
			}
		}
		else MyFirst(T->left, K, res, cnt, minAbs);
	}
	else if (T->data < K)
	{
		//到了最终结点
		if (!T->right)
		{
			if (d == minAbs && res[0] != T)
			{
				res[1] = T; cnt = 2;
				return;
			}
		}
		else MyFirst(T->right, K, res, cnt, minAbs);

	}
}
void MyFirstPROAi(TreeNode* T, int K, TreeNode* res[], int& cnt, int& minAbs)
{
	if (T == NULL) return;

	int d = abs(T->data - K);

	// 1. 只有发现【严格更小】的差值，才清空旧记录，重新开始存
	if (d < minAbs)
	{
		minAbs = d;
		cnt = 1;
		res[0] = T;
	}
	// 2. 如果差值【等于】当前最小差值，并且不是同一个结点，追加保存
	else if (d == minAbs) // 你的防重逻辑在这里生效
	{
		res[cnt] = T; // res[1], res[2] 都能存
		cnt++;
	}

	// 3. 如果差值已经是0，直接结束
	if (d == 0) return;

	// 4. 正常向下递归，不需要管有没有左右孩子
	if (T->data > K)
		MyFirst(T->left, K, res, cnt, minAbs);
	else if (T->data < K)
		MyFirst(T->right, K, res, cnt, minAbs);
}
void searchX(TreeNode* root, int k) {
	if (root == NULL) return;

	TreeNode* res[2]; // 假设结点数不超过100，足够容纳结果
	int cnt = 0;
	int minAbs = INT_MAX;
	char data[10];
	cout << data;
	// 调用递归函数
	MyFirstPROAi(root, k, res, cnt, minAbs);

	// 输出结果：输出差值的绝对值和结点的关键字值
	for (int i = 0; i < cnt; i++) {
		printf("绝对差值: %d, 关键字值: %d\n", minAbs, res[i]->data);
	}
}

// --- 辅助函数：创建新结点 ---   
TreeNode* createNode(int data) {
	TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
	newNode->data = data;
	newNode->left = NULL;
	newNode->right = NULL;
	return newNode;
}

// --- 辅助函数：按二叉搜索树规则插入结点 ---
TreeNode* insert12(TreeNode* root, int data) {
	if (root == NULL) return createNode(data);
	if (data < root->data) root->left = insert12(root->left, data);
	else if (data > root->data) root->right = insert12(root->right, data);
	return root;
}

// --- 辅助函数：释放树内存 ---
void freeTree(TreeNode* root) {
	if (root == NULL) return;
	freeTree(root->left);
	freeTree(root->right);
	free(root);
}
// ==========================================================
// 测试用例主函数
// ==========================================================
void runTest(int caseNum, string desc, vector<int> nodes, int k, string expected) {
	cout << "----------------------------------------" << endl;
	cout << "案例 " << caseNum << ": " << desc << endl;
	cout << "BST插入序列: [";
	for (int i = 0; i < nodes.size(); i++) cout << nodes[i] << (i == nodes.size() - 1 ? "" : ", ");
	cout << "], 查找 K=" << k << endl;
	cout << "预期结果:\n" << expected << endl;

	TreeNode* root = NULL;
	for (int val : nodes) {
		root = insert12(root, val);
	}

	cout << "运行你的代码:" << endl;
	searchX(root, k);

	freeTree(root);
	cout << endl;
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
bool Judge(SqBiTree T, int j, int& pre)
{
	if (j >= T.ElemNum || T.SqBiTNode[j] == -1)
		return true;

	//中序遍历 左子树
	if (!Judge(T, 2 * j + 1, pre))return false;

	//若当前结点小于之前的节点值，表明中序遍历序列非严格升序，则返回false
	if (T.SqBiTNode[j] < pre)return false;

	pre = T.SqBiTNode[j];

	//继续遍历右子树
	return (Judge(T, 2 * j + 2, pre));
}
bool JudgeBinTree(SqBiTree T)
{
	int prev = -1; // 初始前驱，因为全是正整数，用 -1 或 0 均可
	return Judge(T, 0, prev);
}



// ================= 辅助构建函数 =================
SqBiTree buildTree(vector<int> arr) {
	SqBiTree T;
	T.ElemNum = arr.size();
	for (int i = 0; i < arr.size(); ++i) {
		T.SqBiTNode[i] = arr[i];
	}
	return T;
}

void runTest(int testId, vector<int> arr, bool expected) {
	SqBiTree T = buildTree(arr);

	cout << "========== 测试案例 " << testId << " ==========" << endl;
	cout << "存储数组 (ElemNum=" << T.ElemNum << "): [";
	for (int i = 0; i < T.ElemNum; ++i) {
		cout << T.SqBiTNode[i] << (i == T.ElemNum - 1 ? "" : ", ");
	}
	cout << "]" << endl;

	bool res = JudgeBinTree(T);
	cout << "判断结果: " << (res ? "true" : "false")
		<< " | 预期: " << (expected ? "true" : "false");
	cout << (res == expected ? "  [ PASS ]" : "  [ FAIL ]") << endl << endl;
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


typedef LinkNode *Link;

void SelectSort1(int a[], int n)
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

void SubFun(TreeNode* T, int k, TreeNode* res[], int& cnt, int& minAbs)
{

}

void dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& postorder) {
	visited[u] = true;

	for (int v : adj[u]) {
		if (!visited[v]) {
			dfs(v, adj, visited, postorder);
		}
	}
	// 核心：所有出边探索完后，记录当前顶点（完成时间）
	postorder.push_back(u);
}

//26王道
TreeNode* searchBST(TreeNode* T, int k)
{
	if (!T)
	{
		TreeNode* node = new TreeNode(k);
		return node;
		
	}
	// 2. 找到了目标节点，直接返回
	if (T->data == k)
	{
		return T;
	}
	if (T->data > k)
	{
		T->left = searchBST(T->left, k);
	}
	else if (T->data < k)
	{
		T->right = searchBST(T->right, k);
	}

	return T;
}
void CountNodes(BinNode* T, int j , int a[])
{
	if (!T)return;

	a[j]++;
	CountNodes(T->left, j + 1, a);
	CountNodes(T->right, j + 1, a);
}
// 主函数：求二叉树的宽度
// T: 二叉树根节点
// h: 已知的树的高度
int GetTreeWidth(BinNode* T, int h) {
	if (T == NULL) return 0;

	// 动态分配数组，大小为 h+1（因为层数从1开始，0号位不用）
	// 也可以直接用 int a[100] = {0}; 但动态分配更严谨
	int* a = new int[h + 1]();

	// 初始化数组所有元素为 0
	for (int i = 0; i <= h; i++) {
		a[i] = 0;
	}

	// 从根节点（第1层）开始统计
	CountNodes(T, 1, a);

	// 遍历数组，找出最大值即二叉树的宽度
	int max_width = 0;
	for (int i = 1; i <= h; i++) {
		if (a[i] > max_width) {
			max_width = a[i];
		}
	}

	delete[] a;
	return max_width; // 返回最大宽度
}

int subfunc(TreeNode* root, int& cnt, bool left, bool right)
{
	if (!root)return -1;

	int cur = root->data;
	int l = max(subfunc(root->left, cnt, 1, 0), - 1);
	int r = max(subfunc(root->right, cnt, 0, 1), - 1);
	int maxV = max(l, r);
	int minV = min(l, r);
	if (l == -1 || r == -1)return left ? max(cur, maxV) : min(minV, cur);

	if(abs(cur - l) == abs((r - cur))) cnt++;
}
void countNodes(TreeNode* root)
{
	int cnt = 0;
	subfunc(root, cnt,0,0);
	cout << cnt<<endl;
}

int WPLCal(TreeNode* T, int depth = 0)
{
	if (!T)return 0;
	if (!T->left && !T->right) return T->data * depth;

	return WPLCal(T->left, depth + 1) + WPLCal(T->right, depth + 1);
}

LinkNode* reverList(LinkNode* h)
{
	if (!h || !h->link || !h->link->link) return h;

	LinkNode* f = h->link, * s = h->link;

	while (f->link && f->link->link)
	{
		f = f->link->link;
		s = s->link;
	}
	
	LinkNode* r = s->link;
	s->link = nullptr;

	//翻转右侧链表 新头为rh
	LinkNode* rh = nullptr;
	while (r)
	{
		LinkNode* node = r->link;
		r->link = rh;
		rh = r;
		r = node;
	}

	//cur用来重新串联整个链表，h作为返回该新链表的首部
	LinkNode* cur = h, *l = h->link;
	while (l && rh)
	{
		cur->link = l;
		l = l->link;
		cur = cur->link;

		cur->link = rh;
		rh = rh->link;
		cur = cur->link;
	}
	if (l)cur->link = l;
	if (rh)cur->link = rh;

	return h;
}

void reverSub(int a[], int l, int r)
{
	while (l < r)
	{
		swap(a[l], a[r]);
		--r, ++l;
	}
}
void reverse2010(int a[], int n, int k)
{
	k = k % n;
	reverSub(a, 0, k - 1);
	reverSub(a, k, n - 1);
	reverSub(a, 0, n - 1);
	for (int i = 0; i < n; ++i)cout << a[i] << " ";
}

void MaxRes(int a[], int res[], int n)
{
	for (int i = 0; i < n; ++i)
	{
		int cnt = i + 1, cur = i+1, sum = a[i];
		while (cur < n)
		{
			sum += a[cur];
		}
	}
}


int PrefixSum(int a[], int n)
{
	Link a;
	int t1[MAXV] = { 0 };
	int t2[MAXV] = { 0 };
	int sum = 0;
	for (int i = 0; i < n; ++i)
	{
		t1[i] = sum;
		sum += a[i];
	}
	sum = 0;
	for (int i = n-1; i >= 0; --i)
	{
		t2[i] = sum;
		sum += a[i];
	}
	for (int i = 0; i < n;++i)
	{
		if (t2[i] == t1[i])
		{
			cout << "i Exist : == " << i;
			return i;
		}
	}
	
	cout << "i not Exist! ";
	return -1;
}
void main()
{
#pragma region 并查集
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

	
#pragma region 2010数组左移p
	int case1[] = { 0, 1,2,3,4,5,6,7,8 };
	int case2[] = { 0, 1,2,3,4,5,6,7,8 };
	int case3[] = { 0, 1,2,3,4,5,6,7,8 };
	int case4[] = { 0, 1,2,3,4,5,6,7,8 };
	int case5[] = { 0, 1,2,3,4,5,6,7,8 };
	
	reverse2010(case1, 9, 1);
	cout << endl;
	reverse2010(case2, 9, 2);
	cout << endl;
	reverse2010(case3, 9, 3);
	cout << endl;
	reverse2010(case4, 9, 4);
	cout << endl;
	reverse2010(case5, 9, 5);
	/*MoveArrayPro(case1, 9, 1);
	cout << endl;
	MoveArrayPro(case2, 9, 2);
	cout << endl;
	MoveArrayPro(case3, 9, 3);
	cout << endl;
	MoveArray(case4, 9, 4);
	cout << endl;
	MoveArray(case5, 9, 5);*/
#pragma endregion

#pragma region 13摩尔
	/*int a5[] = { 1,1,2,1,3,2,4,4,4,5 };
	int a1[] = { 1,1,2,2,3,2,4,4,4,5 };
	int a2[] = { 1,1,2,6,6,6,4,4,6,5 };
	cout << MoerVote(a5, 10) << endl;
	cout << MoerVote(a2, 10) << endl;
	cout << MoerVote(a1, 10) << endl;*/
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

// 案例 1：完全二叉搜索树 (满二叉树)
	// 结构：      4
	//           /   \
    //          2     6
	//         / \   / \
    //        1   3 5   7
runTest(1, { 4, 2, 6, 1, 3, 5, 7, -1 }, true);

// 案例 2：非完全二叉搜索树 (结构类似题目图1的 T1 变种)
// 根节点40，左25，右60，25的右孩子30，60的右孩子80，30的左孩子27
// 满足条件：中序遍历为 25, 27, 30, 40, 60, 80 (递增)
runTest(2, { 40, 25, 60, -1, 30, -1, 80, -1, -1, 27, -1 }, true);

// 案例 3：非二叉搜索树 (结构类似题目图2的 T2)
// 根节点40，左50，右60 (50 > 40，直接违规)
runTest(3, { 40, 50, 60, -1, 30, -1, -1, -1, -1, -1, 35 }, false);

// 案例 4：深层违规 (只有右子树违规，或者左子树违规)
// 根节点 10，左 5，右 15。 15的左孩子 12，右孩子 20。 12的左孩子 13 (违规，13 > 12 且 13 < 15，在左子树中必须小于12)
// 这里用层序数组：根(10), 左(5), 右(15), 空(-1), 空(-1), 左(12), 右(20), 空(-1), 空(-1), 左(13)
runTest(4, { 10, 5, 15, -1, -1, 12, 20, -1, -1, -1, -1, 13, -1 }, false);

// 案例 5：单边左斜树 (BST)
// 10 -> 左 8 -> 左 6 -> 左 4
// 层序数组全放左孩子，非常稀疏
runTest(5, { 10, 8, -1, 6, -1, 4, -1, -1, -1, -1, -1, 2, -1 }, true);

// 案例 6：单边右斜树 (BST)
// 2 -> 右 4 -> 右 6 -> 右 8
runTest(6, { 2, -1, 4, -1, -1, -1, 6, -1, -1, -1, -1, -1, -1, -1, 8 }, true);

// 案例 7：局部违规 (左子树中的最大值 大于 根)
// 根 10, 左 8, 右 15。8的右孩子是 12 (违规，12 > 10，但在左子树)
runTest(7, { 10, 8, 15, -1, 12, -1, -1 }, false); // 补个-1达到8个元素


#pragma endregion

#pragma region 2024唯一拓扑测试案例


//MGraph G;
//
//// 案例 1：唯一拓扑排序 (A->B->C->D->E->F->G->H)
//InitGraph(G, 8, "ABCDEFGH");
//for (int i = 0; i < 7; i++) AddEdge(G, i, i + 1);
//runTest(1, G, 1);
//
//// 案例 2：非唯一排序（多个初始入度为0：A、B均指向C）
//InitGraph(G, 8, "ABCDEFGH");
//AddEdge(G, 0, 2); // A->C
//AddEdge(G, 1, 2); // B->C
//AddEdge(G, 2, 3); // C->D
//AddEdge(G, 3, 4); // D->E
//AddEdge(G, 4, 5); // E->F
//AddEdge(G, 5, 6); // F->G
//AddEdge(G, 6, 7); // G->H
//runTest(2, G, 0);
//
//// 案例 3：非唯一排序（中途分叉：A->B, A->C）
//InitGraph(G, 8, "ABCDEFGH");
//AddEdge(G, 0, 1); // A->B
//AddEdge(G, 0, 2); // A->C
//AddEdge(G, 1, 3); // B->D
//AddEdge(G, 2, 3); // C->D
//AddEdge(G, 3, 4); // D->E
//AddEdge(G, 4, 5); // E->F
//AddEdge(G, 5, 6); // F->G
//AddEdge(G, 6, 7); // G->H
//runTest(3, G, 0);
//
//// 案例 4：非唯一排序（合并后分叉：A->B, A->C, B->D, C->D, D->E, D->F）
//InitGraph(G, 8, "ABCDEFGH");
//AddEdge(G, 0, 1); AddEdge(G, 0, 2);
//AddEdge(G, 1, 3); AddEdge(G, 2, 3);
//AddEdge(G, 3, 4); AddEdge(G, 3, 5); // 这里分叉
//AddEdge(G, 4, 6); AddEdge(G, 5, 7);
//runTest(4, G, 0);
//
//// 案例 5：存在环路 (A->B->C->D->E->F->G->H->B 形成环)
//InitGraph(G, 8, "ABCDEFGH");
//AddEdge(G, 0, 1);
//for (int i = 1; i < 7; i++) AddEdge(G, i, i + 1);
//AddEdge(G, 7, 1); // H指向B，形成环
//runTest(5, G, 0);
//
//// 案例 6：全为孤立顶点（无边，任意顶点均可排第一）
//InitGraph(G, 8, "ABCDEFGH");
//runTest(6, G, 0);
//
//// 案例 7：两个独立的链 (A->B->C->D 和 E->F->G->H)
//InitGraph(G, 8, "ABCDEFGH");
//AddEdge(G, 0, 1); AddEdge(G, 1, 2); AddEdge(G, 2, 3);
//AddEdge(G, 4, 5); AddEdge(G, 5, 6); AddEdge(G, 6, 7);
//runTest(7, G, 0);
//
//// 案例 8：唯一拓扑排序（入队顺序打乱，但仍有严格先后顺序）
//InitGraph(G, 8, "ABCDEFGH");
//// 树状但无分叉的链：H->G->F->E->D->C->B->A
//// 在拓扑排序中依然只有唯一的一个出度/入度关系
//AddEdge(G, 7, 6); AddEdge(G, 6, 5); AddEdge(G, 5, 4);
//AddEdge(G, 4, 3); AddEdge(G, 3, 2); AddEdge(G, 2, 1);
//AddEdge(G, 1, 0);
//runTest(8, G, 1);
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
	//CalMaxSum(case1, res, n1);//printArray(res, n1);
	//cout << endl;
	//CalMulSumPro(case1, res1, n1);
	//cout << endl;
	//// ---------------- 案例 2：全是正数（包含 0） ----------------
	//int case2[] = { 2, 5, 0, 3, 8, 1, 9, 4, 7, 6, 1 };
	//int n2 = sizeof(case2) / sizeof(case2[0]);
	//int* res3 = new int[11];
	//cout << "--- 测试案例 2 ---" << endl;
	//printArray(case2, n2);
	//CalMaxSum(case2, res3, n2);
	//cout << endl;
	//CalMulSumPro(case2, res3, n2);
	//cout << endl;
	////// ---------------- 案例 3：全是负数（没有正数，包含 0） ----------------
	//int case3[] = { -1, -5, -2, -9, -3, 0, -8, -4, -6, -7, -3 };
	//int n3 = sizeof(case3) / sizeof(case3[0]);
	//int* res2 = new int[11];
	//cout << "--- 测试案例 3 ---" << endl;
	//printArray(case3, n3);
	//CalMaxSum(case3, res2, n3);
	//cout << endl;
	//CalMulSumPro(case3, res2, n3);
	//cout << endl;
	//// ---------------- 案例 4：递减序列（考验倒序寻找极值） ----------------
	//int case4[] = { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, -5 };
	//int n4 = sizeof(case4) / sizeof(case4[0]);
	//int* res4 = new int[11];
	//cout << "--- 测试案例 4 ---" << endl;
	//printArray(case4, n4);
	//CalMaxSum(case4, res4, n4);
	//cout << endl;
	//CalMulSumPro(case4, res4, n4);
	//cout << endl;


//// 测试案例 1：全为正数（递增）
//runTest(1, { 2, 3, 4, 5, 6, 7, 8, 9 });
//
//// 测试案例 2：全为负数（递增）
//runTest(2, { -9, -8, -7, -6, -5, -4, -3, -2 });
//
//// 测试案例 3：正负混合（正数在右，负数在左）
//runTest(3, { -5, 2, -3, 4, -1, 6, -2, 8 });
//
//// 测试案例 4：正负混合（负数在右，正数在左）
//runTest(4, { 8, 6, -2, 4, 3, -1, -3, -5 });
//
//// 测试案例 5：包含 0 与负数的混合（0 在前）
//runTest(5, { 0, -1, -2, -3, -4, -5, -6, -7 });
//
//// 测试案例 6：包含 0 且正负数交错的复杂情况
//runTest(6, { 10, 5, 0, -5, -10, 2, -2, 1 });
//
//// 测试案例 7：极端数值（极大值/极小值）
//runTest(7, { 1000, -1000, 999, -999, 1, -1, 0, 0 });
//
//// 测试案例 8：全为 0
//runTest(8, { 0, 0, 0, 0, 0, 0, 0, 0 });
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




	//cout << "===== 测试你代码的8个经典案例 =====\n" << endl;
	//
	//runTest(1, "基础命中 (测试 d==0)",
	//    { 50, 30, 70, 20, 40, 60, 80, 10 }, 40,
	//    "  [预期] 绝对差值: 0, 关键字值: 40\n");
	//
	//runTest(2, "最接近的值在叶子结点",
	//    { 50, 30, 70, 20, 40, 60, 80, 10 }, 15,
	//    "  [预期] 绝对差值: 5, 关键字值: 20\n  [预期] 绝对差值: 5, 关键字值: 10\n");
	//
	//runTest(3, "致命漏洞 - 漏判非叶子结点",
	//    { 60, 45, 80, 30, 55, 70, 90, 52 }, 50,
	//    "  [预期] 绝对差值: 5, 关键字值: 45\n  [预期] 绝对差值: 5, 关键字值: 55\n");
	//
	//runTest(4, "致命漏洞 - 重复输出同一个结点",
	//    { 50, 30, 70, 20, 40, 60, 80, 35 }, 36,
	//    "  [预期] 绝对差值: 1, 关键字值: 35\n");
	//
	//runTest(5, "最小值在根结点",
	//    { 50, 30, 70, 20, 40, 60, 80, 10 }, 48,
	//    "  [预期] 绝对差值: 2, 关键字值: 50\n");
	//
	//runTest(6, "仅叶子结点最优(测试重复输出)",
	//    { 100, 50, 150, 25, 75, 125, 175, 60 }, 65,
	//    "  [预期] 绝对差值: 5, 关键字值: 60\n");
	//
	//runTest(7, "多个极小值，非叶子结点漏判",
	//    { 50, 20, 80, 10, 30, 70, 90, 28 }, 25,
	//    "  [预期] 绝对差值: 5, 关键字值: 20\n  [预期] 绝对差值: 5, 关键字值: 30\n");
	//
	//runTest(8, "单链状极偏树 (全在左侧)",
	//    { 100, 80, 60, 40, 20, 10, 5, 1 }, 35,
	//    "  [预期] 绝对差值: 5, 关键字值: 40\n");
#pragma endregion




//int A6[] = { 9, 8, 7, 6, 5, 4, 3, 2, 1 };
//SelectSort1(A6, 9);
//
//for (int i = 0; i < 9; ++i)
//{
//    cout << A6[i] << " ";
//}
//cout << endl;
//int A5[] = { 34, 7, 89, 12, 56, 3, 99, 45, 23, 78, 1, 67, 90, 15, 42, 8, 71, 29, 50, 11 };
//
//SelectSort1(A5, 20);
//for (int i = 0; i < 20; ++i)
//{
//    cout << A5[i] << " ";
//}
//int x = 0xff;
//cout << endl;
//cout << "x = " << x << endl;

	//int str[5] = { 4, 5, 4, 5, 6 };
	//int sum = 0;
	//int digit = 1;
	//for (int i = 4; i >= 0; --i)
	//{
	//	sum += str[i] * digit;
	//	digit *= 10;
	//}

	//cout << sum << endl;

	//int* res1 = new int[10];
	//int* res2 = new int[10];
	//delete[] res1, res2;

	// 案例6：完全逆序
	//int A6[] = { 9, 8, 7, 6, 5, 4, 3, 2, 1 };
	//cout<< QuickSe(A6, 9)<<endl;
	//
	//for (int i = 0; i<9; ++i)
	//{
	//    cout << A6[i] << " ";
	//}
	//cout<<endl;
	//int A5[] = { 34, 7, 89, 12, 56, 3, 99, 45, 23, 78, 1, 67, 90, 15, 42, 8, 71, 29, 50, 11 };
	//
	//cout << QuickSe(A5, 20) << endl;
	//for (int i = 0; i < 20; ++i)
	//{
	//    cout << A5[i] << " ";
	//}
	//int a1[] = { 1, 4, 10 };
	//int b1[] = { 2, 15, 20 };
	//int c1[] = { 3, 6, 30 };
	//cout<<MyFindMin(a1, b1, c1, 3, 3, 3)<<endl;
	//
	//int a2[] = { 5, 5, 5 };
	//int b2[] = { 5, 5 };
	//int c2[] = { 5 };
	//cout << MyFindMin(a2, b2, c2, 3, 2, 1) << endl;
	//
	//int a3[] = { 5 };
	//int b3[] = { 7 };
	//int c3[] = { 10 };
	//cout << MyFindMin(a3, b3, c3, 1, 1, 1) << endl;
	//
	//int a4[] = { -10, -1, 5 };
	//int b4[] = { -8, 0, 6 };
	//int c4[] = { -6, 2, 7 };
	//cout << MyFindMin(a4, b4, c4, 3, 3, 3) << endl;
	//
	//int a5[] = { 1, 2, 2, 3 };
	//int b5[] = { 2, 2, 4 };
	//int c5[] = { 2, 5 };
	//cout << MyFindMin(a5, b5, c5, 4, 3, 2) << endl;
	//
	//int a6[] = { 1, 4, 10 };
	//int b6[] = { 2, 15, 20, 25 };
	//int c6[] = { 3, 6, 30 };
	//cout << MyFindMin(a6, b6, c6, 3, 4, 3) << endl;
	//
	//int a7[] = { 0 };
	//int b7[] = { 1, 2 };
	//int c7[] = { 3 };
	//cout << MyFindMin(a7, b7, c7, 0, 2, 1) << endl;
	//
	//int a8[] = { 1, 100 };
	//int b8[] = { 50 };
	//int c8[] = { 51 };
	//cout << MyFindMin(a8, b8, c8, 2, 1, 1)<<endl;

	//int V = 6; // 顶点数 0~5
	//vector<vector<int>> adj(V);
	//
	//// 构建图
	//adj[0] = { 1, 2 };
	//adj[1] = { 3 };
	//adj[2] = { 3 };
	//adj[3] = {};
	//adj[4] = { 5 };
	//adj[5] = {};
	//
	//vector<bool> visited(V, false);
	//vector<int> postorder;
	//
	//// 处理所有顶点（包含非连通分量）
	//for (int i = 0; i < V; i++) {
	//    if (!visited[i]) {
	//        dfs(i, adj, visited, postorder);
	//    }
	//}
	//
	//cout << "DFS 完成顺序 (逆拓扑序列): ";
	//for (int v : postorder) {
	//    cout << v << " ";
	//}
	//cout << endl;
	//
	//// 反转得到拓扑排序
	//reverse(postorder.begin(), postorder.end());
	//
	//cout << "拓扑排序序列: ";
	//for (int v : postorder) {
	//    cout << v << " ";
	//}
	//cout << endl;
	//
	//int V1 = 5; // 顶点数 0~4
	//vector<vector<int>> adj2(V1);
	//
	//// 构建图 (唯一拓扑序列)
	//adj2[0] = { 1, 2 };
	//adj2[1] = { 2, 3 };
	//adj2[2] = { 3 };
	//adj2[3] = { 4 };
	//adj2[4] = {};
	//
	//vector<bool> visited1(V1, false);
	//vector<int> postorder2;
	//
	//// 处理所有顶点（包含非连通分量，本例是连通的）
	//for (int i = 0; i < V1; i++) {
	//    if (!visited1[i]) {
	//        dfs(i, adj2, visited1, postorder2);
	//    }
	//}
	//
	//cout << "DFS 完成顺序 (逆拓扑序列): ";
	//for (int v : postorder2) {
	//    cout << v << " ";
	//}
	//cout << endl;
	//
	//// 反转得到拓扑排序
	//reverse(postorder2.begin(), postorder2.end());
	//
	//cout << "拓扑排序序列 (唯一): ";
	//for (int v : postorder2) {
	//    cout << v << " ";
	//}
	//cout << endl;

	return;
}