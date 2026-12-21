#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1000010;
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
string s1,s2;
ll c[28];
vector<ll> V;

void solve(){
	s1=s2="";
	cin>>s1>>s2;
	for(int i=0;i<=25;i++) c[i]=0;
	for(int i=0;i<s1.size();i++) c[s1[i]-'a']^=1;
	for(int i=0;i<s2.size();i++) c[s2[i]-'a']^=1;
	
	ll flag=0;
	for(int i=0;i<=25;i++) flag|=c[i];
	if(!flag) V.push_back(1);
	else V.push_back(0);
}

int main(){
	ll T=read();
	while(T--) solve();
	for(int i=0;i<V.size();i++) write(V[i]);
	return 0;
}