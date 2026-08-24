#include "user_manager.h"

void user_manager_add()
{
	User* pcurr = phead;
	char flag = 0;
	User new_user;
	std::cout << "请输入要添加用户的用户号：";
	while (flag == 0)
	{
		std::cin >> new_user.user_Id;
		while (pcurr != NULL)
		{
			if (new_user.user_Id == pcurr->user_Id)
			{
				flag = 0;
				pcurr = phead;
				std::cout << "改用户号已存在，请重新输入：";
				break;
			}
			flag = 1;
			pcurr = pcurr->next;
		}
	}
	flag = 0;
	std::cout << "请输入要添加用户的昵称：";
	std::cin >> new_user.user_Name;
	std::cout << "请输入要添加用户的性别（f|m）：";
	while (flag == 0)
	{
		std::cin >> new_user.user_Gender;
		if (new_user.user_Gender == 'm' || new_user.user_Gender == 'M' || new_user.user_Gender == 'f' || new_user.user_Gender == 'F')
			break;
		else
			std::cout << "性别输入不合法，请重新输入：";
	}
	
	std::cout << "请输入要添加用户的年龄(0-120)：";
	while (flag == 0)
	{
		std::cin >> new_user.user_Age;
		if (new_user.user_Age>=0&&new_user.user_Age<=120)
			break;
		else
			std::cout << "性别输入不合法，请重新输入：";
	}

	new_user.next = NULL;
	ptail->next = &new_user;
	ptail = ptail->next;

	std::cout << "添加用户成功" << std::endl;
}

void user_manager_showall()
{
	std::cout << "用户号\t\t昵称\t\t性别\t年龄\t本日步数\t平均步数\t连续运动天数\t" << std::endl;
	User* pcurr = phead;
	while (pcurr != NULL)
	{
		std::cout << pcurr->user_Id << "\t\t" << pcurr->user_Name << "\t\t" << pcurr->user_Gender << "\t" << pcurr->user_Age << "\t" << std::endl;
		pcurr = pcurr->next;

	}
}
