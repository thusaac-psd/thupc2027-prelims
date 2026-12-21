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

PI p[3],q[3];

bool ck(){

	int i,j,k,a,b;
	LL ci,cj,d,cq,D;

	fo(_,0,3){
		i=_,j=(_+1)%3,k=(_+2)%3;
		a=p[k].sec-p[i].sec;
		b=p[i].fir-p[k].fir;
		ci=1ll*a*p[i].fir+1ll*b*p[i].sec;
		cj=1ll*a*p[j].fir+1ll*b*p[j].sec;
		d=ci-cj;
		cq=1ll*a*q[i].fir+1ll*b*q[i].sec;
		D=ci-cq;
		if(D%d!=0)return 0;
		LL k1=D/d;
		swap(j,k);
		a=p[k].sec-p[i].sec;
		b=p[i].fir-p[k].fir;
		ci=1ll*a*p[i].fir+1ll*b*p[i].sec;
		cj=1ll*a*p[j].fir+1ll*b*p[j].sec;
		d=ci-cj;
		cq=1ll*a*q[i].fir+1ll*b*q[i].sec;
		D=ci-cq;
		if(D%d!=0)return 0;
		LL k2=D/d;
		if(k1<0)k1=-k1,k2=-k2;
		if(k1==0||k2>=0){
			if((k1^k2)&1)return 0;
		}
		else{
			if((k1^k2)&1);
			else return 0;
		}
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

	if(ck())cout<<"Yes\n";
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