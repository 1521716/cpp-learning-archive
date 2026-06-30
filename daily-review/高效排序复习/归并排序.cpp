#include<stdio.h>


//函数声明
//遍历输出数组
void Show(int* data, int len);
//归并排序
void merge(int* data, int left, int mid, int right);
void mergeSort(int* data, int left, int right);


int main()
{
	int data[] = { 22,87,47,5,83,28,19,9,59 };
	int len = sizeof(data) / sizeof(data[0]);

	printf("排序前：\n");
	Show(data, len);

	mergeSort(data, 0, len - 1);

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
//归并排序
void merge(int* data, int left, int mid, int right)
{
	int tem[100];
	int i= left;
	int j = mid + 1;
	int k = 0;

	while (i <= mid && j <= right)
	{
		if (data[i] < data[j])
		{
			tem[k++] = data[i++];
		}
		else
		{
			tem[k++] = data[j++];
		}
	}

	while (i <= mid)
	{
		tem[k++] = data[i++];
	}

	while (j <= right)
	{
		tem[k++] = data[j++];
	}

	for (int t = 0; t < k; t++)
	{
		data[left + t] = tem[t];
	}
}
void mergeSort(int* data, int left, int right)
{
	if (left < right)
	{
		int mid = (left + right) / 2;

		mergeSort(data, left, mid);

		mergeSort(data, mid + 1, right);

		merge(data, left, mid, right);
	}
}
