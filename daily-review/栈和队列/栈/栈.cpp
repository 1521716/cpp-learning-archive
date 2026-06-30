/*

栈和队列均有顺序实现和链式实现
本文件栈采用链表方式实现（顺序实现的结构也会声明）




本文件设后续部分函数调用的前提是栈已经存在，故在部分函数中未检查栈是否存在

*/

#include<stdio.h>
#include<stdlib.h>

#define MAXSIZE 100
#define OK 1
#define ERROR 0

typedef int ElemType;
typedef int Status;

/*
	栈的顺序结构
	typedef struct
	{
		ElemType *base;//栈底指针
		ElemType *top;//栈顶指针
		int stacksize;//栈可用的最大容量
	}SqStack;


	//初始化
	SqStack S;
	S.base = (ElemType *)malloc(sizeof(ElemType)*MAXSIZE);
	if(!S.base)
		"分配失败"
		return ERROR;
	S.top = S.base;
	S.stacksize = MAXSIZE;
	return OK;
*/

//栈的链式结构声明
typedef struct StackNode
{
	ElemType data;
	struct StackNode* next;
}StackNode;

//栈
typedef StackNode* LinkStack;

//函数声明
//构造空栈
Status InitStack(LinkStack* S);
//销毁栈
Status DestroyStack(LinkStack* S);
//清空栈
Status ClearStack(LinkStack* S);
//判断栈是否存在
Status StackEmpty(const LinkStack S);
//求栈的长度
int StackLength(const LinkStack S);
//获取栈顶元素
ElemType GetTop(const LinkStack S);
//入栈
Status Push(LinkStack* S, ElemType e);
//出栈
Status Pop(LinkStack* S, ElemType* e);
//遍历栈
Status StackTraverse(const LinkStack S);

int main()
{
	LinkStack S;
	InitStack(&S);

	return 0;
}

//函数定义
//构造空栈
Status InitStack(LinkStack* S)
{
	*S = (StackNode*)malloc(sizeof(StackNode));
	(*S) = NULL;

	return OK;
}
//销毁栈
Status DestroyStack(LinkStack* S)
{
	if (S == NULL)
		return OK;
	StackNode* curr = (*S)->next;
	while (curr != NULL)
	{
		StackNode* tem = curr;
		curr = curr->next;
		free(tem);
	}

	free(*S);
	(*S) = NULL;

	return OK;
}
//清空栈
Status ClearStack(LinkStack* S)
{
	if (S == NULL)
		return ERROR;
	StackNode* curr = (*S)->next;
	while (curr != NULL)
	{
		StackNode* tem = curr;
		curr = curr->next;
		free(tem);
	}

	(*S)->next = NULL;
	return OK;
}
//判断栈是否为空
Status StackEmpty(const LinkStack S)
{
	if (S->next == NULL)
		return 0;
	return 1;
}
//求栈的长度
int StackLength(const LinkStack S)
{
	if (S == NULL || S->next == NULL)
		return 0;
	int length = 0;
	StackNode* curr = S->next;
	while (curr != NULL)
	{
		length++;
		curr = curr->next;
	}

	return length;
}
//获取栈顶元素
ElemType GetTop(const LinkStack S)
{
	return S->next->data;
}
//入栈
Status Push(LinkStack* S, ElemType e)
{
	StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
	newNode->data = e;
	if ((*S)->next == NULL)
	{
		(*S)->next = newNode;
		newNode->next = NULL;
	}
	else
	{
		newNode->next = (*S)->next;
		(*S)->next = newNode;
	}

	return OK;
}
//出栈
Status Pop(LinkStack* S, ElemType* e)
{
	if ((*S)->next == NULL)
		return ERROR;
	StackNode* tem = (*S)->next;
	*e = tem->data;
	(*S)->next = tem->next;
	free(tem);
	return OK;
}
//遍历栈
Status StackTraverse(const LinkStack S)
{
	if (S->next == NULL)
		return ERROR;
	StackNode* curr = S->next;
	while (curr != NULL)
	{
		printf("%d ", curr->data);
		curr = curr->next;
	}
	printf("\n");

	return OK;
}