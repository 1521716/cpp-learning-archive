#pragma once
#include<stdio.h>
#include<stdlib.h>

//容量
#define MAXSIZE 100

//数据类型
#define MTYPE int

//顺序表
typedef struct {
	MTYPE* slist;
	int lenth;
}SList;


//初始化顺序表
SList* init();

//插入数据
//尾插
void Insert_tail(SList*s,MTYPE n);
//头插
void Insert_head(SList* s, MTYPE n);
//指定位置插入
void Insert_pos(SList* s, int pos, MTYPE n);

//遍历
void Show(SList* s);

//删除数据
//尾删
void Delete_tail(SList* s, MTYPE* del);
//头删
void Delete_head(SList* s, MTYPE* del);

//查找
//按位置查找
MTYPE Search_pos(SList* s, int pos);
//按数据查找
MTYPE Search_val(SList* s, MTYPE val);

//修改
void Change(SList* s, int pos, MTYPE val, MTYPE* init);