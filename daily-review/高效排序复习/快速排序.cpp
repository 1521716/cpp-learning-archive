#include<stdio.h>


//函数声明
//遍历输出数组
void Show(int* data, int len);
int partition(int* data, int low, int high);
//快速排序
void quickSort(int* data, int low, int high);

int main()
{
	int data[] = { 22,87,47,5,83,28,19,9,59 };
	int len = sizeof(data) / sizeof(data[0]);

	printf("排序前：\n");
	Show(data, len);

	quickSort(data, 0,len-1);

	printf("排序后：\n");
	Show(data, len);

	return 0;
}

//函数声明
//遍历输出数组
void Show(int* data, int len)
{
	for (int i = 0; i < len; i++)
	{
		printf("%d ", data[i]);
	}
	printf("\n");
}
int partition(int* data, int low, int high)
{
	int pivot = data[low];

	while (low < high)
	{
		while (low < high && data[high] >= pivot)
		{
			high--;
		}

		data[low] = data[high];

		while (low < high && data[low] <= pivot)
		{
			low++;
		}

		data[high] = data[low];
	}

	data[low] = pivot;

	return low;
}

//快速排序
void quickSort(int* data, int low, int high)
{
	int pivot;
	if (low < high)
	{
		pivot = partition(data,low,high);

		quickSort(data, low, pivot - 1);

		quickSort(data, pivot + 1, high);
	}
}