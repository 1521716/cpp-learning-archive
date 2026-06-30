/*

栈和队列均有顺序实现和链式实现
本文件队列采用顺序表方式实现（链式实现的结构也会声明）



本文件设后续部分函数调用的前提是队列已经存在，故在部分函数中未检查队列是否存在
*/

#include<stdio.h>
#include<stdlib.h>

#define MAXSIZE 100
#define OK 1
#define ERROR 0

typedef int ElemType;
typedef int Status;

/*
//队列的链式结构
typedef struct QNode
{
	ElemType data;
	struct QNode* next;
}QNode;

typedef QNode* QueuePtr;

typedef struct
{
	QueuePtr front;		//队头指针
	QueuePtr rear;		//队尾指针
}LinkQueue;
*/

//队列的顺序结构
typedef struct
{
	ElemType* base;		//存储空间的基地址
	int front;			//队头指针
	int rear;			//队尾指针
}SqQueue;

//函数声明
//构造空队列
Status InitQueue(SqQueue* Q);
//销毁队列
Status DestroyQueue(SqQueue* Q);
//清空队列
Status ClearQueue(SqQueue* Q);
//判断队列是否为空
int QueueEmpty(const SqQueue Q);
//返回队列长度
int QueueLength(const SqQueue Q);
//返回队头元素
ElemType GetHead(const SqQueue Q);
//入队
Status EnQueue(SqQueue* Q, ElemType e);
//出队
Status DeQueue(SqQueue* Q, ElemType* e);
//遍历
void QueueTraverse(const SqQueue Q);

int main()
{
	SqQueue Q;
	return 0;
}

//函数声明
//构造空队列
Status InitQueue(SqQueue* Q)
{
	Q->base = (ElemType*)malloc(sizeof(ElemType) * MAXSIZE);
	if (!Q->base)
		return ERROR;
	Q->front = 0;
	Q->rear = 0;
	return OK;
}
//销毁队列
Status DestroyQueue(SqQueue* Q) {
	if (Q->base) {
		free(Q->base);
		Q->base = NULL;
	}
	Q->front = Q->rear = 0;
	return OK;
}
//清空队列
Status ClearQueue(SqQueue* Q)
{
	if (Q->front == Q->rear)
		return OK;
	Q->front = 0;
	Q->rear = 0;
	return OK;
}
//判断队列是否为空
int QueueEmpty(const SqQueue Q)
{
	if (Q.front == Q.rear)
		return 1;
	return 0;
}
//返回队列长度
int QueueLength(const SqQueue Q)
{
	if (Q.front <= Q.rear)
		return Q.rear - Q.front;
	return MAXSIZE - Q.front + Q.rear;
}
//返回队头元素
ElemType GetHead(const SqQueue Q)
{
	return Q.base[Q.front];
}
//入队
Status EnQueue(SqQueue* Q, ElemType e)
{
	if ((Q->rear + 1) % MAXSIZE == Q->front)
		return ERROR;
	Q->base[Q->rear] = e;

	Q->rear = (Q->rear + 1) % MAXSIZE;
	return OK;
}
//出队
Status DeQueue(SqQueue* Q, ElemType* e)
{
	if (Q->front == Q->rear)
		return ERROR;
	*e = Q->base[Q->front];
	Q->front = (Q->front+1)%MAXSIZE;
	return OK;
}
//遍历
void QueueTraverse(const SqQueue Q)
{
	if (Q.front == Q.rear)
		return;
	int cur = Q.front;

	while (cur != Q.rear)
	{
		printf("%d ", Q.base[cur]);
		cur = (cur + 1) % MAXSIZE;
	}
	printf("\n");
}