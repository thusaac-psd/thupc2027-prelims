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
int gcd(int x,int y)
{
	if(!x) return y;
	return gcd(y%x,x);
}
int lowbit(int x)
{
	return x&(-x);
}
typedef pair<int,int> pb;
int T,n,a[N],b[N],tot;
basic_string<int> cnt[65][65];
basic_string<int> ans[N];
void push1(int x,int y)
{
	int a3=*(--cnt[x][y].end());cnt[x][y].pop_back();
	int a2=*(--cnt[x][y].end());cnt[x][y].pop_back();
	int a1=*(--cnt[x][y].end());cnt[x][y].pop_back();
	tot++;ans[tot]+=3,ans[tot]+=a1,ans[tot]+=a2,ans[tot]+=a3;
	cnt[x][y+1]+=min(a1,min(a2,a3));
}
void push2(int x,int y)
{
	int a2=*(--cnt[x][y].end());cnt[x][y].pop_back();
	int a1=*(--cnt[x][y].end());cnt[x][y].pop_back();
	tot++;ans[tot]+=2,ans[tot]+=a1,ans[tot]+=a2;
	cnt[x+1][y]+=min(a1,a2);
}
signed main(){
	T=read();
	while(T--){
		for(int i=0;i<=60;i++) for(int j=0;j<=60;j++) cnt[i][j].clear();tot=0;
		n=read();int mx2=0,mx3=0;for(int i=1;i<=n;i++) ans[i].clear();int s=0;
		for(int i=1;i<=n;i++) a[i]=read(),s=gcd(s,a[i]);int flag=0;
		for(int i=1;i<=n;i++){
			int v2=0,v3=0,x=a[i]/s;
			while(x%2==0) v2++,x/=2;
			while(x%3==0) v3++,x/=3;
			if(x!=1) flag=1;
			mx2=max(mx2,v2);mx3=max(mx3,v3);
			cnt[v2][v3]+=i;
		}
		if(flag){
			cout<<"No\n";
			continue;
		}
		for(int i=0;i<mx2;i++){
			for(int j=mx3;j>=0;j--){
				if(cnt[i][j].size()%2==0){
					while(cnt[i][j].size()) push2(i,j);
					continue;
				}
				int ned=1;
				for(int k=j-1;k>=0;k--){
					ned*=3;
					if(cnt[i][k].size()>=ned){
						while(ned) push1(i,k),ned-=3;
						for(int l=k+1;l<j;l++) while(cnt[i][l].size()) push1(i,l);
						break;
					}
					else ned-=cnt[i][k].size();
				}
				if(ned){
					flag=1;
					break;
				}
				while(cnt[i][j].size()) push2(i,j);
			}
			if(flag) break;
		}
		for(int i=0;i<mx3;i++){
			if(cnt[mx2][i].size()%3!=0){
				flag=1;
				break;
			}
			while(cnt[mx2][i].size()) push1(mx2,i);
		}
		if(flag){
			cout<<"No\n";
			continue;
		}
		while(cnt[mx2][mx3].size()%2==0){
			while(cnt[mx2][mx3].size()) push2(mx2,mx3);
			mx2++;
		}
		while(cnt[mx2][mx3].size()%3==0){
			while(cnt[mx2][mx3].size()) push1(mx2,mx3);
			mx3++; 
		}
		if(cnt[mx2][mx3].size()!=1){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		cout<<tot<<"\n";
		for(int i=1;i<=tot;i++){
			for(int j:ans[i]) cout<<j<<" ";
			cout<<"\n";
		}
	}
	return 0;
}