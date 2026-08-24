#include "menu.h"
#include "user_manager.h"


void menu_user()
{
	static int option_user = 0;
	std::cout << "******************************  欢迎使用用户信息管理功能  ******************************" << std::endl;
	std::cout << "              **********  1.添加用户信息         2.删除用户信息  **********               " << std::endl;
	std::cout << "              **********  3.查询用户信息         4.修改用户信息  **********               " << std::endl;
	std::cout << "              **********  5.显示全部用户         0.退出          **********               " << std::endl;
	std::cout << "********************************************************************************************" << std::endl;
	std::cout << "请选择要使用的功能：";
	std::cin >> option_user;
	switch (option_user)
	{
	case 1: user_manager_add();
		break;
	case 2: break;
	case 3: break;
	case 4: break;
	case 5: user_manager_showall();
		break;
	case 0: break;
	default: break;
	}
}

void menu_main()
{
	static int option_main = 0;
	std::cout << "******************************  欢迎使用手机运动信息管理系统  ******************************" << std::endl;
	std::cout << "              **********  1.用户信息管理         2.运动信息管理  **********               " << std::endl;
	std::cout << "              **********  3.运动排行榜           4.定制运动路线  **********               " << std::endl;
	std::cout << "              **********                  0.退出                 **********               " << std::endl;
	std::cout << "********************************************************************************************" << std::endl;
	std::cout << "请选择要使用的功能：";
	std::cin >> option_main;
	switch (option_main)
	{
	case 1: menu_user(); break;
	case 2: break;
	case 3: break;
	case 4: break;
	case 0: break;
	default: break;
	}

}

