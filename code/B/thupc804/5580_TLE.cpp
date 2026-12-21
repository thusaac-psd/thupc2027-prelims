#include<stdio.h>
long long arr[2000][2000];
int compare(long long a[][2000],int t,int p,int tl,int pl)//t,p是二维数组的行，tl,pl是对应行的列数，末尾元素要-1 
{
	int cnt=0;
	int min;
	int max=0;
	if(tl>pl)
	   min=pl;
	else
	   min=tl;
	for(int i=0;i<min;i++)
	{
		for(int j=0;j<=i;j++)
		{
			if(a[t][j]==a[p][pl-i+j-1])
			    cnt++;
			else
			    break;
		}
		if(max<cnt)
		   max=cnt;
		cnt=0;
	}
	//printf("%d\n",max);
	return max;
	
}
int main()
{
	int n;
	scanf("%d",&n);
	getchar();
	for(int i=1;i<=n;i++)
	{
		int j=0;
		int c;
		while((c=getchar())&&(c!='\n')&&(c!=EOF))
		{
			arr[i][j]=c;
			j++;
		}
		arr[0][i]=j;
	}
	int min2=0;
	for(int i=1;i<=n;i++)
	{
		for(int j=1;j<=n;j++)
		{   int num=65535;
			if(i==j)
			   continue;
			if(min2==0)
			   min2=compare(arr,i,j,arr[0][i],arr[0][j]);
			else
			   num=compare(arr,i,j,arr[0][i],arr[0][j]);
			if(num<min2)
			   min2=num;
		}
	}
	printf("%d",min2);
	return 0;
}