#include"Sequential_List.h"

//初始化顺序表
SList* init()
{
	SList* s = (SList*)malloc(sizeof(SList));
	s->slist = (MTYPE*)malloc(sizeof(MTYPE) * MAXSIZE);
	s->lenth = 0;
	return s;
}
//插入数据
//尾插
void Insert_tail(SList* s, MTYPE n)
{
	if (s->lenth >= MAXSIZE)
	{
		printf("顺序表已满，插入失败！\n");
		return;
	}
	s->slist[s->lenth] = n;
	s->lenth++;
}
//头插
void Insert_head(SList* s, MTYPE n)
{
	if (s->lenth >= MAXSIZE)
	{
		printf("顺序表已满，插入失败！\n");
		return;
	}
	for (int i = s->lenth; i > 0; i--)
	{
		s->slist[i] = s->slist[i - 1];
	}
	s->slist[0] = n;
	s->lenth++;
}
//指定位置插入
void Insert_pos(SList* s, int pos, MTYPE n)
{
	if (pos > s->lenth)
	{
		printf("插入失败，该位置为空！\n");
		return;
	}
	for (int i = s->lenth; i >= pos; i--)
	{
		s->slist[i] = s->slist[i - 1];
	}
	s->slist[pos - 1] = n;
	s->lenth++;
}
//遍历
void Show(SList* s)
{
	if (s->lenth == 0)
	{
		printf("顺序表为空！\n");
		return;
	}
	for (int i = 0; i < s->lenth; i++)
	{
		printf("%d ",s->slist[i]);
	}
	printf("\n");
}

//删除数据
//尾删
void Delete_tail(SList* s, MTYPE* del)
{
	if (s->lenth == 0)
	{
		printf("顺序表为空，删除失败！\n");
		return;
	}
	*del = s->slist[s->lenth-1];
	s->lenth--;
}
//头删
void Delete_head(SList* s, MTYPE* del)
{
	if (s->lenth == 0)
	{
		printf("顺序表为空，删除失败！\n");
		return;
	}
	*del = s->slist[0];
	s->lenth--;
	for (int i = 0; i < s->lenth; i++)
	{
		s->slist[i] = s->slist[i + 1];
	}
}

//查找
//按位置查找
MTYPE Search_pos(SList* s, int pos)
{
	if (pos > s->lenth)
	{
		printf("查找失败，当前位置为空！\n");
		return -1;
	}
	return s->slist[pos - 1];
}
//按数据查找
int Search_val(SList* s, MTYPE val)
{
	for (int i = 0; i < s->lenth; i++)
	{
		if (val == s->slist[i])
		{
			return i + 1;
		}
	}
	return -1;
}

//修改
void Change(SList* s, int pos, MTYPE val, MTYPE* init)
{
	if (pos > s->lenth)
	{
		printf("修改失败，当前位置为空！\n");
		return;
	}
	*init = s->slist[pos - 1];
	s->slist[pos - 1] = val;
}