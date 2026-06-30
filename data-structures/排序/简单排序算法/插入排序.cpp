#include<stdio.h>

//实现插入排序（升序）
void insertSort(int* data, int len);
//遍历输出数组
void Show(int* data, int len);

int main()
{
	int data[] = { 47,35,60,95,77,15,28 };

	int len = sizeof(data) / sizeof(data[0]);

	Show(data, len);

	insertSort(data, len);

	Show(data, len);

	return 0;
}

//实现选择排序（升序）
void insertSort(int* data, int len)
{
	int key;

	for (int i = 1; i < len; i++)
	{
		key = data[i];

		int j = i - 1;

		while (j >= 0 && data[j] > key)
		{
			data[j + 1] = data[j];
			j--;
		}

		data[j + 1] = key;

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

