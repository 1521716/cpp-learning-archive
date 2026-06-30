#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
#define MAX 0x7fffffff;
typedef struct {
	char vertex[MAXSIZE];
	int arc[MAXSIZE][MAXSIZE];
	int vertex_num;
	int edge_num;
}Mat_Grph;


//函数声明
//创建图
void create_graph(Mat_Grph* G);
//普里姆
void prim(Mat_Grph* G);
int main()
{
	Mat_Grph G;
	create_graph(&G);
	prim(&G);
	return 0;
}

//函数定义
//创建图
void create_graph(Mat_Grph* G)
{
	G->vertex_num = 9;
	G->edge_num = 15;
	//顶点下标与顶点的值
	G->vertex[0] = 'A';
	G->vertex[1] = 'B';
	G->vertex[2] = 'C';
	G->vertex[3] = 'D';
	G->vertex[4] = 'E';
	G->vertex[5] = 'F';
	G->vertex[6] = 'G';
	G->vertex[7] = 'H';
	G->vertex[8] = 'I';

	//将邻接矩阵初始为0
	for (int i = 0; i < G->vertex_num; i++)
	{
		for (int j = 0; j < G->vertex_num; j++)
		{
			if (i == j)
			{
				G->arc[i][j] = 0;
			}
			else
			{
				G->arc[i][j] = MAX;
			}

		}
	}

	//开始连线
	//A-B  A-F
	G->arc[0][1] = 10;
	G->arc[0][5] = 11;
	//B-C  B-G  B-I 
	G->arc[1][2] = 18;
	G->arc[1][6] = 16;
	G->arc[1][8] = 12;
	//C-D  C-I
	G->arc[2][3] = 22;
	G->arc[2][8] = 8;
	//D-E  D-G  D-H  D-I
	G->arc[3][4] = 20;
	G->arc[3][6] = 24;
	G->arc[3][7] = 16;
	G->arc[3][8] = 21;
	//E-F  E-H
	G->arc[4][5] = 26;
	G->arc[4][7] = 7;
	//F-G
	G->arc[5][6] = 17;
	//G-H
	G->arc[6][7] = 19;

	//因为是无向图，所以邻接矩阵关于对角线对称
	for (int i = 0; i < G->vertex_num; i++)
	{
		for (int j = i; j < G->vertex_num; j++)
		{
			G->arc[j][i] = G->arc[i][j];
		}
	}
}
//普里姆
void prim(Mat_Grph* G)
{
	int weight[MAXSIZE];//后选边
	int vex_index[MAXSIZE];//辅助数组，值表示起始顶点，下标表示被连接顶点
	int i, j, k, min;

	//从顶点开始，初始化数组
	for (int i = 0; i < G->vertex_num; i++)
	{
		weight[i] = G->arc[0][i];
		vex_index[i] = 0;
	}

	//开始循环，不断链接
	for (int i = 1; i < G->vertex_num; i++)
	{
		j = 0;
		min = MAX;

		//开始循环，从候选边中找到最小的边以及下标
		while (j < G->vertex_num)
		{
			if (weight[j] != 0 && weight[j] < min)
			{
				min = weight[j];
				k = j;
			}
			j++;
		}

		//找到后输出
		printf("（%c，%c）\n", G->vertex[vex_index[k]], G->vertex[k]);

		//更新weight[k],防止重复连接
		weight[k] = 0;

		//更新候选边数组
		for (int j = 0; j < G->vertex_num; j++)
		{
			if (weight[j] != 0 && weight[j] > G->arc[k][j])
			{
				weight[j] = G->arc[k][j];
				vex_index[j] = k;
			}
		}
	}
}
