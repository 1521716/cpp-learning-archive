#pragma once
#ifndef __CONFIG_H__
#define __CONFIG_H__

#include <iostream>
#include <string>

extern int number;


// 用户信息
typedef struct User{
	std::string user_Id;
	std::string user_Name;
	char user_Gender;
	int user_Age;
	User* next;
} User;

// 运动信息
typedef struct Sport{
	long steps;
	long average_steps;
	int running_days;
	Sport* next;
} Sport;

extern User* phead, * ptail;

#endif 


