#include"Sequential_List.h"



int main()
{
	//初始化顺序表
	SList *s = init();
	//尾插
	Insert_tail(s, 10);
	Insert_tail(s, 20);
	Insert_tail(s, 50);
	//头插
	Insert_head(s, 40);
	Insert_head(s, 30);
	Insert_head(s, 70);
	//遍历
	Show(s);
	//指定位置插入
	Insert_pos(s, 2, 88);
	Show(s);
	//尾删
	MTYPE del;
	Delete_tail(s, &del);
	Show(s);
	//头删
	Delete_head(s, &del);
	Show(s);
	//查找
	int pos;
	MTYPE val;
	//按位置查找
	pos = 1;
	val = Search_pos(s, pos);
	printf("第%d个数据为：%d\n", pos, val);
	//按数据查找
	pos = Search_val(s, val);
	printf("值为%d的数据第一次出现位置为：%d\n", val, pos);
	//修改
	MTYPE init;
	Change(s, 2, 99, &init);
	Show(s);
	return 0;
}
