#include<stdio.h>
//Ë³Ğò²éÕÒº¯Êı
int search(int* data, int len, int val);

int main()
{
	int arr[] = { 15,54,37,6,76,9,45 };

	int len = sizeof(arr) / sizeof(arr[0]);

	int pos = search(arr, len, 6);

	printf("%d\n", pos);

	return 0;
}

//Ë³Ğò²éÕÒº¯Êı
int search(int* data, int len, int val)
{
	for (int i = 0; i < len; i++)
	{
		if (data[i] == val)
		{
			return i;
		}
	}

	return -1;
}