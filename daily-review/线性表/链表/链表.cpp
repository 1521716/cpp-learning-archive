//在此值实现单链表的功能，双向链表与循环链表实际操作思路大同小异，涉及循环部分问题在数据结构文件夹有解决思路
#include<stdio.h>
#include<stdlib.h>

#define OK 1
#define ERROR 0

typedef int ElemType;
typedef int Status;

typedef struct LinkNode
{
	ElemType data;
	LinkNode* next;
}LinkNode;

typedef struct {
	LinkNode* H;
	LinkNode* head;
	LinkNode* tail;
	int len;
}LinkList;

//函数声明
//初始化
Status InitList(LinkList* L);
//插入
Status ListInsert(LinkList* L, int pos, ElemType e);
//删除
Status ListDelete(LinkList* L, int pos);
//遍历
void TraverseList(const LinkList* L);
//获取第pos个位置元素
Status GetElem(const LinkList* L, int pos, ElemType& e);
//查找链表中第一个值为val的值，并返回地址
LinkNode* LocateElem(const LinkList* L, ElemType val);
//销毁链表
Status ListDestroy(LinkList* L);

int main()
{
	LinkList* L = (LinkList*)malloc(sizeof(LinkList));
	if (L == NULL)
	{
		printf("内存分配失败！\n");
		return -1;
	}
	
	//初始化
	InitList(L);
	//插入
	ListInsert(L, 1, 20);
	ListInsert(L, 2, 10);
	ListInsert(L, 2, 30);
	//遍历
	TraverseList(L);
	//删除
	ListDelete(L,1);
	TraverseList(L);
	//获取第pos个位置元素
	ElemType e;
	if(GetElem(L, 1, e))
		printf("%d", e);
	//销毁链表
	ListDestroy(L);
	free(L);
	L = NULL;
	return 0;
}

//函数声明
//初始化
Status InitList(LinkList* L)
{
	L->H = (LinkNode*)malloc(sizeof(LinkNode));
	if (!(L->H))
		return ERROR;
	L->H->next = NULL;
	L->head = NULL;
	L->tail = NULL;
	L->len = 0;
	return OK;
}
//插入
Status ListInsert(LinkList* L, int pos, ElemType e)
{
	if (pos > L->len + 1 || pos < 1)
	{
		printf("插入位置异常，插入失败！\n");
		return ERROR;
	}
	LinkNode* newNode = (LinkNode*)malloc(sizeof(LinkNode));
	LinkNode *cur = L->head;
	LinkNode* pre = L->H;
	int i = 1;
	if (cur == NULL)
	{
		//链表为空，插入位置为第一个
		newNode->data = e;
		newNode->next = NULL;
		L->H->next = newNode;
		L->head = newNode;
		L->tail = newNode;
		L->len++;
		return OK;
	}

	while (i!= pos)
	{
		/*if (i == pos)
		{
			break;
		}*/
		i++;
		pre = cur;
		cur = cur->next;
	}
	//cur为插入位置
	if (i == L->len + 1)
	{
		L->tail = newNode;
	}
	newNode->data = e;
	newNode->next = cur;
	pre->next = newNode;
	L->head = L->H->next;
	L->len++;
	return OK;
}
//删除
Status ListDelete(LinkList* L, int pos)
{
	if (pos<1 || pos>L->len)
	{
		printf("输入位置错误，删除失败！\n");
		return ERROR;
	}
	if (L->len == 1)
	{
		LinkNode* tem = L->head;
		L->head = NULL;
		L->tail = NULL;
		L->H->next = NULL;
		L->len = 0;
		free(tem);
		tem = NULL;
		return OK;
	}
	LinkNode* cur = L->head;
	LinkNode* pre = L->H;
	int i = 1;
	while (i != pos)
	{
		i++;
		pre = cur;
		cur = cur->next;
	}
	//cur为删除位置
	if (pos == L->len)
	{
		L->tail = pre;
	}
	pre->next = cur->next;
	free(cur);
	cur = NULL;
	L->head = L->H->next;
	L->len--;
	return OK;
}
//遍历
void TraverseList(const LinkList* L)
{
	LinkNode* cur = L->head;
	while (cur != NULL)
	{
		printf("%d ", cur->data);
		cur = cur->next;
	}
	printf("\n");
}
//获取第pos个位置元素
Status GetElem(const LinkList* L, int pos, ElemType& e)
{
	if (pos<1 || pos>L->len)
	{
		printf("位置输入错误，获取失败！\n");
		return ERROR;
	}
	LinkNode* cur = L->head;
	int i = 1;
	while (i != pos)
	{
		i++;
		cur = cur->next;
	}
	e = cur->data;
	return OK;
}
//查找链表中第一个值为val的值，并返回地址
LinkNode* LocateElem(const LinkList* L, ElemType val)
{
	LinkNode* cur = L->head;
	while (cur != NULL)
	{
		if (val == cur->data)
			return cur;
		cur = cur->next;
	}
	return cur;
}
//销毁链表
Status ListDestroy(LinkList* L)
{
	LinkNode* cur = L->head;
	while (cur != NULL)
	{
		LinkNode* tem = cur;
		cur = cur->next;
		free(tem);
		tem = NULL;
	}
	free(L->H);
	L->H = NULL;
	L->head = NULL;
	L->tail = NULL;
	L->len = 0;
	return OK;
}