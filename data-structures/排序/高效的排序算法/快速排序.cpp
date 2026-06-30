#include<stdio.h>


//函数声明
int partition(int *data, int low, int high);
void quickSort(int* data, int low, int high);

int main()
{
	//待排序数组
	int data[] = { 47,35,60,95,77,15,28,52 };
	int len = sizeof(data) / sizeof(data[0]);

	quickSort(data, 0, len - 1);

	//输出结果
	for (int i = 0; i < len; i++)
	{
		printf("%d ", data[i]);
	}
	return 0;
}

//函数声明
int partition(int *data, int low, int high)
{
	//选择最左侧元素作为基准值
	int pivot = data[low];

	//当low与high没有像于是，继续循环
	while (low < high)
	{
		//从右向左寻找第一个比pivot小的数
		while (low < high && data[high] >= pivot)
		{
			high--;
		}

		//将较小值放入左边的位置
		data[low] = data[high];

		//从左向右寻找第一个比pivot大的数
		while (low < high && data[low] <= pivot)
		{
			low++;
		}

		//将较大值放入右侧
		data[high] = data[low];
	}

	//当low == high 时，即找到pivot最终位置
	data[low] = pivot;

	return low;
}

void quickSort(int* data, int low, int high)
{
	int pivot;
	if (low < high)
	{
		//对当前区间进行划分，并获取pivot的位置
		pivot = partition(data, low, high);

		//对pivot左边子数组进行快速排序
		quickSort(data, low, pivot - 1);

		//对pivot右边子数组进行快速排序
		quickSort(data, pivot + 1, high);
	}
}