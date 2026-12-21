// Author: YE Minghan
#include<bits/stdc++.h>
using namespace std;
#ifdef DEBUG
#include "E:/templates/debug.h"
#else
#define dbg(...) (void)0
#define here (void)0
#endif
using ll=long long;
using VI=vector<int>;
using PII=pair<int,int>;
#define endl '\n'
#define PB emplace_back
#define PPB pop_back
#define MP make_pair
#define ALL(Name) Name.begin(),Name.end()
#define GI greater<int>
#define fi first
#define se second

struct P
{
	ll x,y;
	P operator+(const P &b)const{return {x+b.x,y+b.y};}
	P operator-(const P &b)const{return {x-b.x,y-b.y};}
	void in(){cin>>x>>y;}
	bool operator<(const P &b)const{return x<b.x||x==b.x&&y<b.y;}
	bool operator==(const P &b)const{return x==b.x&&y==b.y;}
};

int main()
{
	ios::sync_with_stdio(false),cin.tie(nullptr);
	int _;cin>>_;while(_--)
{
	P A,B,C;
	P D,E,F;
	A.in(),B.in(),C.in();
	D.in(),E.in(),F.in();

	P T1[3]={B-A,C-B,A-C},T2[3]={E-D,F-E,D-F};
	sort(T1,T1+3),sort(T2,T2+3);
	
	bool ok=1;
	for(int i=0;i<3;i++)
		if(!(T1[i]==T2[i])){ok=0;break;}
	if(ok)
	{
		P V1=(B-A)+(C-A),V2=(C-B)+(A-B),V=D-A;
		//xV1+yV2=V

		ll s1=V1.y*V.x-V1.x*V.y,s2=V2.y*V.x-V2.x*V.y,s=V1.x*V2.y-V2.x*V1.y;

		assert(s);
		ok&=!(s1%s)&&!(s2%s);
	}
	puts(ok?"Yes":"No");
}

	return 0;
}
