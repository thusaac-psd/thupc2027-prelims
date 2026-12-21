#include<bits/stdc++.h>
#define ll __int128
#define PLL pair<ll,ll>
using namespace std;
inline ll read(){
	ll x=0,y=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-') y=-y;
		c=getchar();
	}
	while('0'<=c&&c<='9'){
		x=(x<<1)+(x<<3)+(c^48);
		c=getchar();
	}
	return x*y;
}
void write(ll x){
	if(x<0) putchar('-'),x=-x;
	if(x>=10) write(x/10);
	putchar('0'+x%10);
}
PLL a[4],b[4];

ll flag;
vector<ll> V;

PLL operator - (PLL x,PLL y){
	return make_pair(x.first-y.first,x.second-y.second);
}
PLL operator + (PLL x,PLL y){
	return make_pair(x.first+y.first,x.second+y.second);
}

void Mov(ll x){
	PLL tmp=make_pair(0,0);
	for(int i=1;i<=3;i++) tmp=tmp+a[i];
	tmp=tmp-a[x];
	tmp=tmp-a[x];
	a[x]=tmp;
}

void solve(){
	for(int i=1;i<=3;i++) a[i].first=read(),a[i].second=read();
	for(int i=1;i<=3;i++) b[i].first=read(),b[i].second=read();
	
	if(b[1]-b[2]!=a[1]-a[2]){
		if(a[2]-a[3]==b[1]-b[2]) Mov(2);
		else if(a[3]-a[1]==b[1]-b[2]) Mov(1);
		else{puts("No");return ;}
	}
//	for(int i=1;i<=3;i++) cout<<a[i].first<<" "<<a[i].second<<"   ";cout<<endl;
	
	
	if(b[2]-b[3]!=a[2]-a[3]){
		if(a[3]-a[1]==b[2]-b[3]) Mov(3);
		else{puts("No");return ;}
	}
	if(b[3]-b[1]!=a[3]-a[1]){puts("No");return ;}
	
	assert(a[1]-a[2]==b[1]-b[2]);
	assert(a[2]-a[3]==b[2]-b[3]);
	assert(a[3]-a[1]==b[3]-b[1]);
	
	ll A=(a[1]-a[2]).first,B=(a[1]-a[2]).second,C=(a[1]-a[3]).first,D=(a[1]-a[3]).second;

//	cout<<A<<" "<<B<<" "<<C<<" "<<D<<endl;
	
	ll x=(b[1]-a[1]).first,y=(b[1]-a[1]).second;
	ll X=D*x-C*y,Y=-(B*x-A*y),num=A*D-B*C;
	
	if(X%num!=0||Y%num!=0||(X/num)%3!=(Y/num)%3){puts("No");return ;}
	puts("Yes");
}

int main(){
	ll T=read();
	while(T--) solve();
	return 0;
}
/*
114
0 0 2 0 0 2
4 4 6 4 4 6
*/