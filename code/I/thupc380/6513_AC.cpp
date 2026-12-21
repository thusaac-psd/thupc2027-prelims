#include<bits/stdc++.h>
using namespace std;
template <typename T>inline void read(T &x)
{
    x=0;char c=getchar();bool f=0;
    for(;c<'0'||c>'9';c=getchar())f|=(c=='-');
    for(;c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c-'0');
    x=(f?-x:x);
}
const int N = 5e5+7;
typedef long long LL;
struct node 
{
	LL x,y;
	void rd()
	{
		read(x);read(y);
	}
}P[3],Q[3],W[3];
node operator +(node a,node b)
{
	return (node){a.x+b.x,a.y+b.y};
}
node operator -(node a,node b)
{
	return (node){a.x-b.x,a.y-b.y};
}
bool fl=0;
node X,Y;
LL cross(node A,node B)
{
	return A.x*B.y-A.y*B.x;
}
bool ok[4];
void chk(node p)
{
	if(p.x==0&&abs(p.y)==1)ok[0]=1;
	else if(p.y==0&&abs(p.x)==1)ok[1]=1;
	else if(abs(p.x)==1&&abs(p.y)==1&&p.x+p.y==0)ok[2]=1;
	else ok[3]=1;
}
void solve()
{
	for(int i=0;i<3;i++)P[i].rd();
	for(int i=0;i<3;i++)Q[i].rd();
	X=P[1]-P[0];Y=P[2]-P[0];
	LL D=cross(X,Y);
	for(int i=0;i<3;i++)
	{
		node q=Q[i]-P[0];
		LL x=cross(q,Y),y=cross(X,q);
		if(x%D!=0||y%D!=0)
		{
			printf("NO\n");
			return;
		} 
		x/=D;y/=D;
		W[i]=(node){x,y};
		int c=((x-y)%3+3)%3;
		if(c!=i)
		{
			printf("NO\n");
			return;
		}
	}
	ok[0]=ok[1]=ok[2]=ok[3]=0;
	chk(W[1]-W[0]);chk(W[2]-W[1]);chk(W[0]-W[2]);
	if(ok[1]&&ok[2]&&ok[0]&&(!ok[3]))
	{
		printf("YES\n");
		return;
	}
	printf("NO\n");
}
int main()
{
	int t;
	read(t);
	while(t--)
	{
		solve();
	}
    return 0;
}
