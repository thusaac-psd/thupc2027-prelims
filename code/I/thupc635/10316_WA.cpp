#include <bits/stdc++.h>
using namespace std;
#define int long long
void solve(){
	int x,x1,x2,y,y1,y2;cin>>x>>y>>x1>>y1>>x2>>y2;
	int u1,u2,u3,v1,v2,v3;cin>>u1>>v1>>u2>>v2>>u3>>v3;
	if(abs(x1-y1)<abs(x-y)){
		swap(x,x1);swap(y,y1);swap(u1,u2);swap(v1,v2);
	}if(abs(x2-y2)<abs(x-y)){
		swap(x,x2);swap(y,y2);swap(u1,u3);swap(v1,v3);
	}
	x1-=x;x2-=x;u1-=x;u2-=x;u3-=x;
	y1-=y;y2-=y;v1-=y;v2-=y;v3-=y;
	int k11,k12,k21,k22,k31,k32;
	if((u1*y2-v1*x2)%(x1*y2-y1*x2)){
		cout<<"No\n";return;
	}k11=(u1*y2-v1*x2)/(x1*y2-y1*x2);
	if((u1*y1-v1*x1)%(x2*y1-y2*x1)){
		cout<<"No\n";return;
	}k12=(u1*y1-v1*x1)/(x2*y1-y2*x1);
	if((u2*y2-v2*x2)%(x1*y2-y1*x2)){
		cout<<"No\n";return;
	}k21=(u2*y2-v2*x2)/(x1*y2-y1*x2);
	if((u2*y2-v2*x1)%(x2*y1-y2*x1)){
		cout<<"No\n";return;
	}k22=(u2*y1-v2*x1)/(x2*y1-y2*x1);
	if((u3*y2-v3*x2)%(x1*y2-y1*x2)){
		cout<<"No\n";return;
	}k31=(u3*y2-v3*x2)/(x1*y2-y1*x2);
	if((u3*y1-v3*x1)%(x2*y1-y2*x1)){
		cout<<"No\n";return;
	}k32=(u3*y1-v3*x1)/(x2*y1-y2*x1);
	int k1=min({k11,k21,k31}),k2=min({k12,k22,k32});
	bool op1=((k11==k1+1 && k12==k2)||(k21==k1+1 && k22==k2)||(k31==k1+1 && k32==k2));
	bool op2=((k11==k1 && k12==k2+1)||(k21==k1 && k22==k2+1)||(k31==k1 && k32==k2+1));
	bool op3=((k11==k1 && k12==k2)||(k21==k1 && k22==k2)||(k31==k1 && k32==k2));
	if(op1 && op2 && op3){
		if(k11-k12==0 && k21-k22==1 && k31-k32==-1){
			cout<<"Yes\n";return;
		}
	}
	k1=max({k11,k21,k31});k2=max({k12,k22,k32});
	op1=((k11==k1-1 && k12==k2)||(k21==k1-1 && k22==k2)||(k31==k1-1 && k32==k2));
	op2=((k11==k1 && k12==k2-1)||(k21==k1 && k22==k2-1)||(k31==k1 && k32==k2-1));
	op3=((k11==k1 && k12==k2)||(k21==k1 && k22==k2)||(k31==k1 && k32==k2));
	if(op1 && op2 && op3){
		if(k11-k12==0 && k21-k22==1 && k31-k32==-1){
			cout<<"Yes\n";return;
		}
	}cout<<"No\n";
	return;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int t;cin>>t;
	while(t--)solve();
	return 0;
}