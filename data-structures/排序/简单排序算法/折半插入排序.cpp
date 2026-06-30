#include<stdio.h>

//实现折半插入排序（升序）
void binaryInsertSort(int* data, int len);
//遍历输出数组
void Show(int* data, int len);

int main()
{
	int data[] = { 47,35,60,95,77,15,28 };

	int len = sizeof(data) / sizeof(data[0]);

	Show(data, len);

	binaryInsertSort(data, len);

	Show(data, len);

	return 0;
}

//实现选择排序（升序）
void binaryInsertSort(int* data, int len)
{
	int low, high, mid;
	int key;

	for (int i = 1; i < len; i++)
	{
		key = data[i];
		low = 0;
		high = i-1;

		//使用折半法找到最终插入位置，即low的位置
		while (low <= high)
		{
			mid = (low + high) / 2;
			if (key < data[mid])
			{
				high = mid - 1;
			}
			else
			{
				low = mid + 1;
			}
			
		}
		
		int j = i - 1;
		while (j >= low)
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

