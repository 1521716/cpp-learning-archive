#include<stdio.h>
#include<stdlib.h>

#define OK 1
#define ERROR 0
#define MAXSIZE 100

typedef int Status;
typedef int ElemType;

//定义顺序表
typedef struct {

	ElemType* data;
	int len;
}SqList;

//函数声明
//初始化
Status InitList(SqList* L);
//销毁
Status DestroyList(SqList* L);
//清空
Status ClearList(SqList* L);
//判断顺序表是否为空
Status IsEmpty(const SqList L);
//返回顺序表元素个数
int ListLength(const SqList L);
//获取第pos个位置的元素
Status GetElem(const SqList L, int pos, ElemType& x);
//返回L中第一个与e相同的元素位置，不存在返回0
int LocateElem(const SqList L, ElemType e);
//若cur_e是顺序表中元素，且不是第一个，则用pre_e返回其前驱，否则操作失败，pre_e无定义
Status PriorElem(const SqList L, ElemType cur_e, ElemType& pre_e);
//若cur_e是顺序表中元素，且不是最后一个，则用next_e返回其后继，否则操作失败，next_e无定义
Status NextElem(const SqList L, ElemType cur_e, ElemType& next_e);
//在第pos位置插入元素
Status ListInsert(SqList* L, int pos, ElemType e);
//删除第pos位置元素
Status ListDelete(SqList* L, int pos);
//遍历
Status TraverseList(const SqList L);


int main()
{
	SqList* List = (SqList*)malloc(sizeof(SqList));
	// 1. 初始化
	InitList(List);

	// 2. 插入元素测试
	printf("插入 10, 20, 30 到位置 1,2,3:\n");
	ListInsert(List, 1, 10);
	ListInsert(List, 2, 20);
	ListInsert(List, 3, 30);
	TraverseList(*List);  // 预期：10 20 30

	// 在头部插入
	ListInsert(List, 1, 5);
	printf("头部插入 5：");
	TraverseList(*List);  // 预期：5 10 20 30

	// 在尾部插入
	ListInsert(List, List->len + 1, 40);
	printf("尾部插入 40：");
	TraverseList(*List);  // 预期：5 10 20 30 40

	// 3. 删除测试
	ListDelete(List, 3);
	printf("删除第3个元素：");
	TraverseList(*List);  // 预期：5 10 30 40

	// 4. 查找测试
	int pos = LocateElem(*List, 30);
	printf("元素30的位置：%d\n", pos);  // 预期：3

	// 5. 获取元素测试
	ElemType x;
	if (GetElem(*List, 2, x))
		printf("第2个元素：%d\n", x);  // 预期：10

	// 6. 前驱后继测试
	ElemType pre, next;
	if (PriorElem(*List, 30, pre))
		printf("30的前驱：%d\n", pre);   // 预期：10
	if (NextElem(*List, 30, next))
		printf("30的后继：%d\n", next);   // 预期：40

	// 7. 清空测试
	ClearList(List);
	printf("清空后是否为空？%s\n", IsEmpty(*List) ? "是" : "否");  // 预期：是

	// 8. 销毁数据区（结构体指针仍需手动释放）
	DestroyList(List);
	free(List);      // 释放结构体本身
	List = NULL;     // 避免野指针

	return 0;
}

//函数声明
//初始化
Status InitList(SqList* L)
{
	L->data = (ElemType*)malloc(sizeof(ElemType) * MAXSIZE);
	if (L->data == NULL)
		return ERROR;
	L->len = 0;
	printf("已初始化！\n");
	return OK;
}
//销毁
Status DestroyList(SqList* L) 
{
	if (L->data) 
	{
		free(L->data);
		L->data = NULL;
	}
	L->len = 0;
	printf("已销毁数据区！\n");
	return OK;
}
//清空
Status ClearList(SqList* L)
{
	L->len = 0;
	return OK;
}
//判断顺序表是否为空
Status IsEmpty(const SqList L)
{
	if (L.len == 0)
		return 1;
	return 0;
}
//返回顺序表元素个数
int ListLength(const SqList L)
{
	return L.len;
}
//获取第pos个位置的元素
Status GetElem(const SqList L, int pos, ElemType& x)
{
	if (pos<1 || pos>L.len)
		return ERROR;
	x = L.data[pos - 1];
	return OK;
}
//返回L中第一个与e相同的元素位置，不存在返回0
int LocateElem(const SqList L, ElemType e)
{
	for (int i = 0; i < L.len; i++)
	{
		if (e == L.data[i])
			return i + 1;
	}
	return 0;
}
//若cur_e是顺序表中元素，且不是第一个，则用pre_e返回其前驱，否则操作失败，pre_e无定义
Status PriorElem(const SqList L, ElemType cur_e, ElemType& pre_e)
{
	for (int i = 0; i < L.len; i++)
	{
		if (cur_e == L.data[i])
		{
			if (i == 0)
				return ERROR;
			pre_e = L.data[i - 1];
			return OK;
		}
	}
	return ERROR;
}
//若cur_e是顺序表中元素，且不是最后一个，则用next_e返回其后继，否则操作失败，next_e无定义
Status NextElem(const SqList L, ElemType cur_e, ElemType& next_e)
{
	for (int i = 0; i < L.len; i++)
	{
		if (cur_e == L.data[i])
		{
			if (i == L.len - 1)
				return ERROR;
			next_e = L.data[i + 1];
			return OK;
		}
	}
	return ERROR;
}
//在第 pos 位置插入元素
Status ListInsert(SqList* L, int pos, ElemType e) 
{
	if (pos < 1 || pos > L->len + 1)   
		return ERROR;
	if (L->len >= MAXSIZE)             
		return ERROR;
	for (int i = L->len - 1; i >= pos - 1; i--) 
	{
		L->data[i + 1] = L->data[i];
	}
	L->data[pos - 1] = e;
	L->len++;
	return OK;
}
//删除第 pos 位置元素
Status ListDelete(SqList* L, int pos)
{
	if (pos < 1 || pos > L->len)
		return ERROR;
	for (int i = pos; i < L->len; i++) 
	{  
		L->data[i - 1] = L->data[i];
	}
	L->len--;
	return OK;
}
//遍历
Status TraverseList(const SqList L)
{
	for (int i = 0; i < L.len; i++)
	{
		printf("%d ", L.data[i]);
	}
	printf("\n");
	return OK;
}