#include<stdio.h>


//函数声明
void shellSort(int* data, int len);

int main()
{
	//待排序数组
	int data[] = { 47,35,60,95,77,15,28,52 };
	int len = sizeof(data) / sizeof(data[0]);

	shellSort(data, len);

	//输出结果
	for (int i = 0; i < len; i++)
	{
		printf("%d ", data[i]);
	}
	return 0;
}

//函数声明
void shellSort(int* data, int len)
{
	int tem;
	//初始化步长伪数组一半
	int step = len / 2;
	//当步长不小于1时继续排序
	while (step >= 1)
	{
		//对每个分组进行插入排序
		for (int i = step; i < len; i++)
		{
			//当前元素小于其步长前的元素，需要进行插入排序
			if (data[i] < data[i - step])
			{
				//暂时存储当前值
				tem = data[i];
				int j = i - step;

				//继续向前寻找合适插入位置，并逐步移动大于tem的值
				while (j >= 0 && tem < data[j])
				{
					//将较大值向后移动
					data[j + step] = data[j];
					j = j - step;
				}

				//找到合适位置，插入
				data[j + step] = tem;
			}
		}

		//更新step
		step = step / 2;
	}
}