#include<stdio.h>


//函数声明
//遍历输出数组
void Show(int* data, int len);
//希尔排序
void shellSort(int* data, int len);

int main()
{
	int data[] = { 22,87,47,5,83,28,19,9,59 };
	int len = sizeof(data) / sizeof(data[0]);

	printf("排序前：\n");
	Show(data, len);

	shellSort(data, len);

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
//希尔排序
void shellSort(int* data, int len)
{
	int step = len / 2;//设置步长

	while (step >= 1)
	{
		for (int i = step; i < len; i++)
		{
			if (data[i] < data[i - step])
			{
				int tem = data[i];
				int j = i - step;

				while (j >= 0 && data[j] > tem)
				{
					data[j + step] = data[j];
					j -= step;
				}

				data[j + step] = tem;
			}
		}

		step = step / 2;
	}
}