#include<stdio.h>

//函数声明
//两数交换
void swap(int* data, int m, int n);
//堆排序主函数
void heapSort(int* data, int len);
//向下调整堆（从root开始，len为当前堆的大小）
void adjust(int *data,int root,int len);


int main()
{
	int data[] = { -1,47,35,60,95,77,15,28 };
	int len = sizeof(data) / sizeof(data[0]);

	heapSort(data, len - 1);

	for (int i = 1; i < len; i++)
	{
		printf("%d ", data[i]);
	}
	return 0;
}
//函数定义
//两数交换
void swap(int* data, int m, int n)
{
	int tem = data[m];
	data[m] = data[n];
	data[n] = tem;
}
//堆排序主函数
void heapSort(int* data, int len)
{
	//建堆过程：从最后一个非叶子节点开始向上调整
	for (int i = len / 2; i > 0; i--)
	{
		adjust(data, i, len);
	}

	//排序过程：将堆顶最大值依次交换到数组末尾，并调整剩余部分
	for (int i = len; i > 1; i--)
	{
		swap(data, 1, i);
		adjust(data, 1, i - 1);
	}
}
//向下调整堆（从root开始，len为当前堆的大小）
void adjust(int* data, int root, int len)
{
	int child;//最大孩子
	int tem = data[root];
	child = 2 * root;//root左孩子

	//只要存在孩子节点
	while (child <= len)
	{
		//如果有右孩子，并且右孩子比左孩子大，则child指向右孩子
		if (child < len && data[child] < data[child + 1])
		{
			child = child + 1;
		}

		//如果当前根节点比两个孩子的最大值大。不调整
		if (tem > data[child])
		{
			break;
		}

		//否则根节点值小，子孩子较大值上移
		data[child / 2] = data[child];

		//继续向下调整
		child = child * 2;

	}

	//将原根节点数据放在合适位置
	data[child / 2] = tem;
}
