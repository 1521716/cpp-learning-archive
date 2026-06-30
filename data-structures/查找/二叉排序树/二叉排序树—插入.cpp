#include<stdio.h>
#include<stdlib.h>

typedef int ElemType;//定义二叉树节点数据类型

//定义二叉树节点结构体
typedef struct TreeNode
{
	ElemType data;
	struct TreeNode* lchild;
	struct TreeNode* rchild;
}TreeNode;

typedef TreeNode* BiTree;

//先序遍历打印二叉树
void preOrder(BiTree T);
//查找
/*
	查找二叉排序树中是否包含指定值 value
	参数 T：当前子树的节点
	参数 value：要查找的值
	参数 parent：当前节点的父节点
	参数 pos：指针变量，用于返回找到的节点
	返回值：1 表示找到；0 表示未找到
*/
int search_bst(BiTree T, int value, BiTree parent, BiTree* pos);
//插入
int insert_bst(BiTree* T, int value);

int main()
{
	int i = 0;
	BiTree T = NULL;

	int treeArr[] = { 70,55,49,30,39,53,80,75,98,95 };

	for (int i = 0; i < 10; i++)
	{
		insert_bst(&T, treeArr[i]);
	}

	preOrder(T);
	printf("\n");

	insert_bst(&T, 99);

	preOrder(T);
	printf("\n");
	return 0;
}


//先序遍历打印二叉树
void preOrder(BiTree T)
{
	if (T == NULL)
	{
		return;
	}
	else
	{
		printf("%d  ", T->data);
		preOrder(T->lchild);
		preOrder(T->rchild);
	}
}

//查找
int search_bst(BiTree T, int value, BiTree parent, BiTree* pos)
{
	if (T == NULL)
	{
		*pos = parent;
		return 0;
	}
	if (T->data == value)
	{
		*pos = T;
		return 1;
	}
	if (T->data > value)
	{
		return search_bst(T->lchild, value, T, pos);
	}
	else
	{
		return search_bst(T->rchild, value,T, pos);
	}
}
//插入
int insert_bst(BiTree* T, int value)
{
	BiTree parent, pos;
	BiTree curr;

	//查找插入位置
	int status = search_bst(*T, value, NULL, &pos);
	if (status == 0)
	{
		//未找到，创建新节点
		curr = (BiTree)malloc(sizeof(TreeNode));
		curr->data = value;
		curr->lchild = NULL;
		curr->rchild = NULL;

		if (pos == NULL)		//如果树为空，新节点作为根节点
		{
			*T = curr;
		}
		else if (value < pos->data)
		{
			pos->lchild = curr;
		}
		else
		{
			pos->rchild = curr;
		}
		return 1;
	}
	else
	{
		return 0;
	}
}