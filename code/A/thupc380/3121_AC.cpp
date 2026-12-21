#include<bits/stdc++.h>
using namespace std;
template <typename T>inline void read(T &x)
{
    x=0;char c=getchar();bool f=0;
    for(;c<'0'||c>'9';c=getchar())f|=(c=='-');
    for(;c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c-'0');
    x=(f?-x:x);
}
const int N = 1e6+7;
char A[N],B[N];
int cntA[200],cntB[200];
int main()
{
	int t;
	read(t);
	while(t--)
	{
		for(int i='a';i<='z';i++)
		cntA[i]=cntB[i]=0;
		scanf("%s",A+1);
		int n=strlen(A+1);
		scanf("%s",B+1);
		for(int i=1;i<=n;i++)
		cntA[A[i]]^=1;
		n=strlen(B+1);
		for(int i=1;i<=n;i++)
		cntB[B[i]]^=1;
		bool fl=1;
		for(int i='a';i<='z';i++)
		if(cntA[i]!=cntB[i])fl=0;
		if(fl)putchar('1');
		else putchar('0');
	}
    return 0;
}
