#if 0
g++ -std=c++14 -pipe -Wall -Wextra $0 $* -o ${0%.*} && ./${0%.*}
exit
#endif
#include<bits/stdc++.h>
#define i64 int64_t
#define int __int128
using namespace std;
#define deb(a...) [](auto...b){char s[]=" , ,"#a;strtok(s,",");((cerr<<strtok(0,",")<<"="<<b<<"; "),...)<<endl;}(__LINE__,a)

struct vec{
	int x,y,d;
};
vec a,b;

vec operator*(int a,vec b){return{a*b.x,a*b.y,a*b.d%3};}
vec operator+(vec a,vec b){return{a.x+b.x,a.y+b.y,(a.d+b.d)%3};}

int dwd(int x,int y){
	if(y<0)x=-x,y=-y;
	return x/y;
}

void psh(vec c){
	while(c.x){
		int d=dwd(a.x,c.x);
		a=a+(-d)*c;
		if(b.y)a=a+(-dwd(a.y,b.y))*b;
		swap(a,c);
	}
	while(c.y){
		int d=dwd(b.y,c.y);
		b=b+(-d)*c;
		swap(b,c);
	}
	assert(!c.d);
}

void red(vec&c){
	if(c.x){
		if(!a.x||c.x%a.x)return;
		c=c+(-dwd(c.x,a.x))*a;
	}
	if(c.y){
		if(!b.y||c.y%b.y)return;
		c=c+(-dwd(c.y,b.y))*b;
	}
}

struct pnt{
	int64_t x,y;
}a0,a1,a2,b0,b1,b2;

int dis(pnt a,pnt b){
	int dx=a.x-b.x;
	int dy=a.y-b.y;
	return dx*dx+dy*dy;
}

void sol(){
	cin>>a0.x>>a0.y>>a1.x>>a1.y>>a2.x>>a2.y;
	cin>>b0.x>>b0.y>>b1.x>>b1.y>>b2.x>>b2.y;
	
	basic_string<int> disa={dis(a0,a1),dis(a0,a2),dis(a1,a2)};
	basic_string<int> disb={dis(b0,b1),dis(b0,b2),dis(b1,b2)};

	sort(disa.begin(),disa.end());
	sort(disb.begin(),disb.end());

	// deb(disa[0],disa[1],disa[2]);

	if(disa!=disb){cout<<"No\n";return;}

	// deb("?");

	a={},b={};
	psh({a1.x-a0.x,a1.y-a0.y,1});
	psh({a2.x-a0.x,a2.y-a0.y,2});



	vec wnt0{b0.x-a0.x,b0.y-a0.y,0};
	vec wnt1{b1.x-b0.x,b1.y-b0.y,1};
	vec wnt2{b2.x-b0.x,b2.y-b0.y,2};
	red(wnt0),red(wnt1),red(wnt2);

	// if((b0-b1)!=)

	if(wnt0.x||wnt0.y||wnt0.d||
		wnt1.x||wnt1.y||wnt1.d||
		wnt2.x||wnt2.y||wnt2.d)cout<<"No\n";
	else cout<<"Yes\n";
}

signed main(){
	ios::sync_with_stdio(0),cin.tie(0);
	int32_t T;cin>>T;while(T--)sol();
}
