#include<bits/stdc++.h>

#define fr(i,l,r) for(int i=(l);i<=(r);i++)
#define fo(i,l,r) for(int i=(l);i<(r);i++)
#define fd(i,r,l) for(int i=(r);i>=(l);i--)

#define LL long long

#define VI vector<int>
#define pub push_back
#define pob pop_back

#define PI pair<int,int>
#define fir first
#define sec second

using namespace std;

PI p[3],q[3],s[3],t[3];

int a[3];

bool ck2(){
	fo(i,0,3){
		s[i].fir=p[i].fir-p[(i+1)%3].fir;
		s[i].sec=p[i].sec-p[(i+1)%3].sec;
	}
	fo(i,0,3){
		t[i].fir=q[i].fir-q[(i+1)%3].fir;
		t[i].sec=q[i].sec-q[(i+1)%3].sec;
	}

	fo(i,0,3)a[i]=i;
	do{
		bool pd=1;
		fo(i,0,3){
			if(s[i].fir==t[a[i]].fir && s[i].sec==t[a[i]].sec)continue;
			pd=0;break;
		}
		if(pd){
			return 1;
		}
	}while(next_permutation(a,a+3));

	return 0;
}

bool ck(){

	int i,j,k,a,b;
	LL ci,cj,d,cq,D;

	fo(_,0,3){
		i=_,j=(_+1)%3,k=(_+2)%3;
		a=p[k].sec-p[i].sec;
		b=p[i].fir-p[k].fir;
		ci=1ll*a*p[i].fir+1ll*b*p[i].sec;
		cj=1ll*a*p[j].fir+1ll*b*p[j].sec;
		d=abs(ci-cj);
		cq=1ll*a*q[i].fir+1ll*b*q[i].sec;
		D=ci-cq;
		if(D%d!=0)return 0;
		LL k1=D/d;
		swap(j,k);
		a=p[k].sec-p[i].sec;
		b=p[i].fir-p[k].fir;
		ci=1ll*a*p[i].fir+1ll*b*p[i].sec;
		cj=1ll*a*p[j].fir+1ll*b*p[j].sec;
		d=abs(ci-cj);
		cq=1ll*a*q[i].fir+1ll*b*q[i].sec;
		D=ci-cq;
		if(D%d!=0)return 0;
		LL k2=D/d;
		if((k1+k2)%3!=0)return 0;
	}

	return 1;
}

void Main(){

	fo(i,0,3){
		cin>>p[i].fir>>p[i].sec;
	}
	fo(i,0,3){
		cin>>q[i].fir>>q[i].sec;
	}

	if(ck2()&&ck())cout<<"Yes\n";
	else cout<<"No\n";

	return;
}

int main(){

	ios::sync_with_stdio(false),cin.tie(nullptr);

	int Test=1;
	cin>>Test;
	while(Test--)Main();

	return 0;
}