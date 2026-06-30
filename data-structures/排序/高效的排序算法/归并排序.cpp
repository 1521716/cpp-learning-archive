#include<stdio.h>


//函数声明
void merge(int *data,int left,int mid,int right);
void mergeSort(int* data, int left,int right);

int main()
{
	//待排序数组
	int data[] = { 47,35,60,95,77,15,28,52 };
	int len = sizeof(data) / sizeof(data[0]);

	mergeSort(data, 0, len - 1);

	//输出结果
	for (int i = 0; i < len; i++)
	{
		printf("%d ", data[i]);
	}
	return 0;
}

//函数声明
void merge(int* data, int left, int mid, int right)
{
	int tem[100];//临时数组，用于储存合并结果
	int i = left;//左半部分起始索引
	int j = mid+1;//右半部分起始索引
	int k = 0;//tem数组下标

	//将两个有序部分按照大小关系放入数组
	while (i <= mid && j <= right)
	{
		if (data[i] <= data[j])
		{
			tem[k++] = data[i++];
		}
		else
		{
			tem[k++] = data[j++];
		}
	}
	//将剩余部分放入数组
	while (i <= mid)
	{
		tem[k++] = data[i++];
	}
	while (j <= right)
	{
		tem[k++] = data[j++];
	}

	//将tem数组中数据拷贝到原数组
	for (int t = 0; t < k; t++)
	{
		data[left + t] = tem[t];
	}
}

void mergeSort(int* data, int left,int right)
{
	if (left < right)//至少要两个元素才能排序
	{
		int mid = (left + right) / 2;

		//对左半部分排序
		mergeSort(data, left, mid);

		//对右半部分排序
		mergeSort(data, mid + 1, right);

		//将排好序的左右部分合并
		merge(data, left, mid, right);
	}
}