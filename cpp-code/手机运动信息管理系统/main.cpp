#include "config.h"
#include "menu.h"

int number = 0;
User* phead, *ptail;

int main()
{
	number = 0;
	phead = NULL, ptail = NULL;
	menu_main();
	return 0;
}