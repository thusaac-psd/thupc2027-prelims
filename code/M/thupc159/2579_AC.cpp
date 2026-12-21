#include<bits/stdc++.h>
#define N 1000010
#define int long long
#define mod 1000000007
using namespace std;
inline int read()
{
    int w=1,s=0;char ch=getchar();
    while(ch<'0'||ch>'9'){
        if(ch=='-') w=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9'){
        s*=10,s+=ch-'0';
        ch=getchar();
    }
    return w*s;
}
int qpow(int a,int b)
{
	int ret=1;
	for(int i=b;i;i>>=1){
		if(i&1) ret*=a,ret%=mod;
		a*=a,a%=mod;
	}
	return ret;
}
int lowbit(int x)
{
	return x&(-x);
}
typedef pair<int,int> pb;

signed main(){
	cout<<"Mirror";
	return 0;
}