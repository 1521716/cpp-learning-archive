#include<stdio.h>

//前提：折半查找只对有序数组起作用
 
//排序
void sort(int* data, int len);
//折半查找函数
int binary_search(int* data, int len, int val);

int main()
{
	int data[] = { 10,28,87,48,57,6,89,30,98 };

	int len = sizeof(data) / sizeof(data[0]);

	sort(data, len);

	int pos = binary_search(data, len, 87);

	printf("%d\n", pos);
	return 0;
}

//排序
void sort(int* data, int len)
{
	for (int i = 0; i < len - 1; i++)
	{
		for (int j = 0; j < len - 1 - i; j++)
		{
			if (data[j] > data[j + 1])
			{
				int tem = data[j];
				data[j] = data[j + 1];
				data[j + 1] = tem;
			}
		}
	}
}
//折半查找函数
int binary_search(int* data, int len, int val)
{
	int low = 0;
	int high = len - 1;
	int mid;

	while (low <= high)
	{
		mid = (low + high) / 2;

		if (data[mid] < val)
		{
			low = mid + 1;
		}
		else if (data[mid] > val)
		{
			high = mid - 1;
		}
		else
		{
			return mid;
		}
	}

	return -1;
}