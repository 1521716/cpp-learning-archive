#include<stdio.h>

//交换下标为m,n的两个元素的值
void swap(int* data, int m, int n);
//实现冒泡排序（升序）
void bubbleSort(int* data, int len);
//遍历输出数组
void Show(int* data, int len);

int main()
{
	int data[] = { 47,35,60,95,77,15,28 };

	int len = sizeof(data) / sizeof(data[0]);

	Show(data, len);

	bubbleSort(data, len);

	Show(data, len);

	return 0;
}

//交换下标为m,n的两个元素的值
void swap(int* data, int m, int n)
{
	int tem = data[m];
	data[m] = data[n];
	data[n] = tem;
}
//实现冒泡排序（升序）
void bubbleSort(int* data, int len)
{
	for (int i = 0; i < len - 1; i++)
	{
		for (int j = 0; j < len - i - 1; j++)
		{
			if (data[j] > data[j + 1])
			{
				swap(data, j, j + 1);
			}
		}
	}
}

//遍历输出数组
void Show(int* data, int len)
{
	for (int i = 0; i < len; i++)
	{
		printf("%d ", data[i]);
	}
	printf("\n");
}