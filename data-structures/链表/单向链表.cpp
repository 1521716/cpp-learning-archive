#include<stdio.h>
#include<stdlib.h>

//数据类型
#define MTYPE int

//节点
typedef struct LinkNode
{
	MTYPE data;
	LinkNode* next;
}LinkNode;

//头尾指针
LinkNode* pHead = NULL;
LinkNode* pTail = NULL;

//链表长度
int lenth = 0;

//函数声明
//初始化链表
LinkNode* init();
//插入
//头插
void Insert_head(LinkNode* L, MTYPE val);
//尾插
void Insert_tail(LinkNode* L, MTYPE val);
//遍历
void Show(LinkNode* L);
//删除
//头删
void Delete_head(LinkNode* L, MTYPE* del);
//尾删
void Delete_tail(LinkNode* L, MTYPE* del);
//查找
//按位置查找
MTYPE Search_pos(LinkNode* L, int pos);
//按数据大小查找
int Search_val(LinkNode* L, MTYPE val);
//修改（简单，不再实现）
//按位置修改

//按数据修改

//查找链表中间位置
//设置两个指针，一个一次走两步，一个一次走一步，慢的为结果

//反转链表
//设置三个指针，依次调整指向

int main()
{
	//初始化链表
	LinkNode* L = init();
	//插入
	//头插
	Insert_head(L, 10);
	Insert_head(L, 20);
	Insert_head(L, 30);
	//尾插
	Insert_tail(L, 30);
	Insert_tail(L, 50);
	Insert_tail(L, 40);
	//遍历
	Show(L);
	//删除
	MTYPE del;
	//头删
	Delete_head(L,&del);
	Show(L);
	//尾删
	Delete_tail(L, &del);
	Show(L);
	//查找
	MTYPE val;
	int pos = 2;
	//按位置查找
	val = Search_pos(L, pos);
	printf("第%d个数据大小为：%d\n", pos, val);
	//按数据大小查找
	Search_val(L,val);
	return 0;
}

//函数定义
//初始化链表
LinkNode* init()
{
	LinkNode* L = (LinkNode*)malloc(sizeof(LinkNode));
	L->next = NULL;
	return L;
}

//插入
//头插
void Insert_head(LinkNode* L, MTYPE val)
{
	if (L == NULL)
	{
		printf("链表不存在，插入失败！\n");
		return;
	}

	LinkNode* newnode = (LinkNode*)malloc(sizeof(LinkNode));
	newnode->data = val;

	if (L->next != NULL)
	{
		newnode->next = L->next;
		L->next = newnode;
		pHead = newnode;
	}
	else
	{
		newnode->next = NULL;
		L->next = newnode;
		pHead = newnode;
		pTail = newnode;
	}
	lenth++;
}
//尾插
void Insert_tail(LinkNode* L, MTYPE val)
{
	if (L == NULL)
	{
		printf("链表不存在，插入失败！\n");
		return;
	}

	LinkNode* newnode = (LinkNode*)malloc(sizeof(LinkNode));
	newnode->data = val;
	newnode->next = NULL;

	if (pHead == NULL)
	{
		L->next = newnode;
		pHead = newnode;
		pTail = newnode;
	}
	else
	{
		pTail->next = newnode;
		pTail = newnode;
	}
	lenth++;
}
//遍历
void Show(LinkNode* L)
{
	if (L == NULL)
	{
		printf("链表不存在！\n");
		return;
	}
	if (pHead == NULL)
	{
		printf("链表为空！\n");
		return;
	}

	LinkNode* con = pHead;

	printf("当前链表为：\n");
	while (con != pTail->next)
	{
		printf("%d ", con->data);
		con = con->next;
	}
	printf("\n");
}
//删除
//头删
void Delete_head(LinkNode* L, MTYPE* del)
{
	if (L == NULL)
	{
		printf("链表不存在！\n");
		return;
	}
	if (pHead == NULL)
	{
		printf("链表为空,删除失败！\n");
		return;
	}

	LinkNode *tem = pHead;
	*del = tem->data;

	if (pHead->next == NULL)
	{
		pHead = NULL;
		pTail = NULL;
		L->next = NULL;

		free(tem);
		tem = NULL;
	}
	else
	{
		L->next = pHead->next;
		pHead = pHead->next;

		free(tem);
		tem = NULL;
	}
	lenth--;
}
//尾删
void Delete_tail(LinkNode* L, MTYPE* del)
{
	if (L == NULL)
	{
		printf("链表不存在！\n");
		return;
	}
	if (pHead == NULL)
	{
		printf("链表为空,删除失败！\n");
		return;
	}

	LinkNode* tem = pTail;
	*del = tem->data;

	if (pHead->next == NULL)
	{
		pHead = NULL;
		pTail = NULL;
		L->next = NULL;

		free(tem);
		tem = NULL;
	}
	else
	{
		LinkNode* temp = pHead;
		while (temp->next != pTail)
		{
			temp = temp->next;
		}
		pTail = temp;
		pTail->next = NULL;

		free(tem);
		tem = NULL;
	}
	lenth--;
}
//查找
//按位置查找
MTYPE Search_pos(LinkNode* L, int pos)
{
	if (L == NULL)
	{
		printf("链表不存在！\n");
		return -1;
	}
	if (pos > lenth)
	{
		printf("链表长度不足，查找失败！\n");
		return -1;
	}

	LinkNode* tem = L;
	for (int i = 0; i < pos; i++)
	{
		tem = tem->next;
	}

	return tem->data;
}
//按数据大小查找
int Search_val(LinkNode* L, MTYPE val)
{
	printf("逻辑相同，不在实现！\n");
	return -1;
}