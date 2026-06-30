#include<stdio.h>

//交换下标为m,n的两个元素的值
void swap(int* data, int m, int n);
//实现选择排序（升序）
void selectSort(int* data, int len);
//遍历输出数组
void Show(int* data, int len);

int main()
{
	int data[] = { 47,35,60,95,77,15,28 };

	int len = sizeof(data) / sizeof(data[0]);

	Show(data, len);

	selectSort(data, len);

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
//实现选择排序（升序）
void selectSort(int* data, int len)
{
	int min;

	for (int i = 0; i < len; i++)
	{
		min = i;

		for (int j = i; j < len; j++)
		{
			if (data[j] < data[min])
			{
				min = j;
			}
		}

		if (i != min)
		{
			swap(data, i, min);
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

