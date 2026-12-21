#include<bits/stdc++.h>
using namespace std;
long long x[6],y[6];
bool check(int i,int j){
	return ((x[i]<x[j])==(x[i+3]<x[j+3]))
		&&((y[i]<y[j])==(y[i+3]<y[j+3]));
}
void change(int i){
	x[i+3]=x[3]+x[4]+x[5]-2*x[i+3];
	y[i+3]=y[3]+y[4]+y[5]-2*y[i+3];
}
void solve(){
	for(int i=0;i<6;i++)
		scanf("%lld%lld",&x[i],&y[i]);
	if(!check(0,1)&&!check(0,2)) change(0);
	if(!check(1,0)&&!check(1,2)) change(1);
	if(!check(2,0)&&!check(2,1)) change(2);
	long long a=x[1]-x[0];
	if(a!=x[4]-x[3]){
		puts("No");
		return;
	}
	long long d=y[1]-y[0];
	if(d!=y[4]-y[3]){
		puts("No");
		return;
	}
	long long b=x[2]-x[0];
	if(b!=x[5]-x[3]){
		puts("No");
		return;
	}
	long long e=y[2]-y[0];
	if(y[2]-y[0]!=y[5]-y[3]){
		puts("No");
		return;
	}
	long long c=x[3]-x[0];
	long long f=y[3]-y[0];
	if(a==0){
		swap(a,d);
		swap(b,e);
		swap(c,f);
	}
	long long C=1ll*c*d-1ll*f*a;
	long long B=1ll*b*d-1ll*e*a;
//	cout<<a<<" "<<b<<" "<<c<<endl;
//	cout<<d<<" "<<e<<" "<<f<<endl;
	if(C%llabs(B)==0){
		long long Y=C/B;
		if((c-b*Y)%llabs(a)==0){
			long long X=(c-b*Y)/a;
			if((X+2*Y)%3==0){
				puts("Yes");
				return;
			}
		}
	}
	puts("No");
}
int main(){
	int t;
	scanf("%d",&t);
	while(t--) solve();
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
*/