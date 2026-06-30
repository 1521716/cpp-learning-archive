#include<stdio.h>
#include<stdlib.h>
#define MAXSIZE 100
#define MAXEDGE 200
#define MAX 0x7fffffff;


typedef struct {
	char vertex[MAXSIZE];
	int arc[MAXSIZE][MAXSIZE];
	int vertex_num;
	int edge_num;
}Mat_Grph;

typedef struct {
	int begin;
	int end;
	int weight;
}Edge;


//函数声明
//创建图
void create_graph(Mat_Grph* G);
//克鲁斯卡尔
void Kruskal(Mat_Grph* G);
//按照权重将边从小到大排序
void sortEdges(Edge* edges, int n);
int main()
{
	Mat_Grph G;
	create_graph(&G);
	Kruskal(&G);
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

	//将邻接矩阵初始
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
//按照权重将边从小到大排序
void sortEdges(Edge* edges, int n)
{
	for (int i = 0; i < n - 1; i++)
	{
		for (int j = 0; j < n - i - 1; j++)
		{
			if ((edges + j)->weight > (edges + j + 1)->weight)
			{
				Edge tem = *(edges + j);
				*(edges + j) = *(edges + j + 1);
				*(edges + j + 1) = tem;
			}
		}
	}
}
int find(int* parent, int num)
{
	while (parent[num] > 0)
	{
		num = parent[num];
	}
	return num;
}
//克鲁斯卡尔
void Kruskal(Mat_Grph* G)
{
	//必要变量
	int k = 0;
	Edge edges[MAXEDGE];

	//填充EDGE数组
	for (int i = 0; i < G->vertex_num; i++)
	{
		for (int j = i + 1; j < G->vertex_num; j++)
		{
			if (G->arc[i][j] < 1000000000)
			{
				edges[k].begin = i;
				edges[k].end = j;
				edges[k].weight = G->arc[i][j];
				k++;
			}
		}
	}

	//按照权重将边从小到大排序
	sortEdges(edges, k);

	//辅助数组
	int Parent[MAXSIZE];

	for (int i = 0; i < G->vertex_num; i++)
	{
		Parent[i] = 0;
	}

	int n, m;

	for (int i = 0; i < G->edge_num; i++)
	{
		n = find(Parent, edges[i].begin);
		m = find(Parent, edges[i].end);

		if (n != m)
		{
			Parent[n] = m;

			printf("(%c,%c)	%d\n", G->vertex[edges[i].begin], G->vertex[edges[i].end], edges[i].weight);
		}
	}
}