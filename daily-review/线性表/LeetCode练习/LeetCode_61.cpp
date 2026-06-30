/*

	问题：
		给你一个链表的头节点 head ，旋转链表，将链表每个节点向右移动 k 个位置。
		示例 1：
		输入：head = [1,2,3,4,5], k = 2
		输出：[4,5,1,2,3]
		示例 2：
		输入：head = [0,1,2], k = 4
		输出：[2,0,1]


*/

#include<stdio.h>
#include<stdlib.h>

/*
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode {
    int val;
    struct ListNode* next;
};

struct ListNode* rotateRight(struct ListNode* head, int k) {
    struct ListNode* slow = head;
    struct ListNode* fast = head;
    int len = 0;
    struct ListNode* tem = head;
    while (tem != NULL)
    {
        tem = tem->next;
        len++;
    }
    if (len == 0)
        return NULL;
    k = k % len;
    for (int i = 0; i < k; i++)
    {
        fast = fast->next;
    }
    while (fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next;
    }
    fast->next = head;
    head = slow->next;
    slow->next = NULL;
    return head;
}