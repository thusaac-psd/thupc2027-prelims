#include<bits/stdc++.h>
using namespace std;
int T;
struct P{
	long long x,y;
}A[3],B[3];
int id[3];
P operator - (P a,P b){return {a.x-b.x,a.y-b.y};}
bool check(int r)
{
	P dlt;
	dlt.x=A[id[0]].x-B[0].x;
	dlt.y=A[id[0]].y-B[0].y;
	for(int i=1;i<3;i++)
	{
		if(dlt.x!=A[id[i]].x-B[i].x)return false;
		if(dlt.y!=A[id[i]].y-B[i].y)return false;
	}
	P a=A[2]-A[1],b=A[1]-A[0];
	if(b.x*a.y-b.y*a.x==0)return false;
	if((dlt.x*a.y-dlt.y*a.x)%(b.x*a.y-b.y*a.x)!=0)return false;
//	if(((dlt.x*a.y-dlt.y*a.x)/(b.x*a.y-b.y*a.x))%2)return false;
	if((a.x*b.y-a.y*b.x)==0)return false;
	if((dlt.x*b.y-dlt.y*b.x)%(a.x*b.y-a.y*b.x)!=0)return false;
//	if(((dlt.x*b.y-dlt.y*b.x)/(a.x*b.y-a.y*b.x))%2)return false;
	long long c=(dlt.x*a.y-dlt.y*a.x)/(b.x*a.y-b.y*a.x)+(dlt.x*b.y-dlt.y*b.x)/(a.x*b.y-a.y*b.x);
	if((c%3+3)%3==r)return true;
	return false;
	return true;
}
int main()
{
	cin>>T;
	while(T--)
	{
		for(int i=0;i<3;i++)cin>>A[i].x>>A[i].y;
		for(int i=0;i<3;i++)cin>>B[i].x>>B[i].y;
		int fg=0;
		id[0]=0,id[1]=1,id[2]=2;
		if(check(0))fg=1;
		id[0]=2,id[1]=0,id[2]=1;
		if(check(2))fg=1;
		id[0]=1,id[1]=2,id[2]=0;
		if(check(1))fg=1;
		A[0].x=A[1].x+A[2].x-A[0].x;
		A[0].y=A[1].y+A[2].y-A[0].y;
		id[0]=0,id[1]=1,id[2]=2;
		if(check(0))fg=1;
		id[0]=2,id[1]=0,id[2]=1;
		if(check(2))fg=1;
		id[0]=1,id[1]=2,id[2]=0;
		if(check(1))fg=1;
		puts(fg?"YES":"NO");
	}
	return 0;
}
/*
7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0


1
0 0 2 0 0 2
2 2 2 0 0 2
*/