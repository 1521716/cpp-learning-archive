
/*

	问题描述：给定一个升序数组，原地删除重复出现元素，使得每个元素只出一次，返回删除后数组的长度。
	注意;不可以使用额外的数组空间，即空间复杂度为O（1）

	例如：
	输入：nums = {0,0,1,1,1,2,2,3,3,4}
	输出：5,nums = {0,1,2,3,4}
	解释：函数应该返回5，并且原数组的前五个元素变为0,1,2,3,4。
*/


#include<stdio.h>

int Solution(int* nums,int len);

int main()
{

	int nums[] = { 0,0,1,1,1,2,2,3,3,4 };
	int len = sizeof(nums) / sizeof(nums[0]);
	int nums1[] = { 0,0,0,1,1,3,3,3,3,4,5,6,6,7 };
	int len1 = sizeof(nums1) / sizeof(nums1[0]);
	int result = Solution(nums1,len1);

	printf("%d ", result);
	return 0;
}

int Solution(int *nums,int len)
{
	
	if (len == 0 || len == 1)
		return len;
	int i = 0;
	int j = i+1;
	while (j < len )
	{
		if (nums[i] == nums[j])
		{
			j++;
			continue;
		}
		nums[i + 1] = nums[j];
		i++;
		j++;
	}
	return i+1;
}