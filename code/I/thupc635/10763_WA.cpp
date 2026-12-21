#include <bits/stdc++.h>
using namespace std;
#define int long long
int xt,x1t,x2t,yt,y1t,y2t,u1t,u2t,u3t,v1t,v2t,v3t,t[3];
bool check(){
	int x,x1,x2,y,y1,y2,u1,u2,u3,v1,v2,v3;
	if(t[0]==0){
		x=xt;y=yt;u1=u1t;v1=v1t;
	}if(t[0]==1){
		x=x1t;y=y1t;u1=u2t;v1=v2t;
	}if(t[0]==2){
		x=x2t;y=y2t;u1=u3t;v1=v3t;
	}if(t[1]==0){
		x1=xt;y1=yt;u2=u1t;v2=v1t;
	}if(t[1]==1){
		x1=x1t;y1=y1t;u2=u2t;v2=v2t;
	}if(t[1]==2){
		x1=x2t;y1=y2t;u2=u3t;v2=v3t;
	}if(t[2]==0){
		x2=xt;y2=yt;u3=u1t;v3=v1t;
	}if(t[2]==1){
		x2=x1t;y2=y1t;u3=u2t;v3=v2t;
	}if(t[2]==2){
		x2=x2t;y2=y2t;u3=u3t;v3=v3t;
	}
	x1-=x;x2-=x;u1-=x;u2-=x;u3-=x;
	y1-=y;y2-=y;v1-=y;v2-=y;v3-=y;
	int k11,k12,k21,k22,k31,k32;
	if((u1*y2-v1*x2)%(x1*y2-y1*x2)){
		return 0;
	}k11=(u1*y2-v1*x2)/(x1*y2-y1*x2);
	if((u1*y1-v1*x1)%(x2*y1-y2*x1)){
		return 0;
	}k12=(u1*y1-v1*x1)/(x2*y1-y2*x1);
	if((u2*y2-v2*x2)%(x1*y2-y1*x2)){
		return 0;
	}k21=(u2*y2-v2*x2)/(x1*y2-y1*x2);
	if((u2*y2-v2*x1)%(x2*y1-y2*x1)){
		return 0;
	}k22=(u2*y1-v2*x1)/(x2*y1-y2*x1);
	if((u3*y2-v3*x2)%(x1*y2-y1*x2)){
		return 0;
	}k31=(u3*y2-v3*x2)/(x1*y2-y1*x2);
	if((u3*y1-v3*x1)%(x2*y1-y2*x1)){
		return 0;
	}k32=(u3*y1-v3*x1)/(x2*y1-y2*x1);
	int k1=min({k11,k21,k31}),k2=min({k12,k22,k32});
	bool op1=((k11==k1+1 && k12==k2)||(k21==k1+1 && k22==k2)||(k31==k1+1 && k32==k2));
	bool op2=((k11==k1 && k12==k2+1)||(k21==k1 && k22==k2+1)||(k31==k1 && k32==k2+1));
	bool op3=((k11==k1 && k12==k2)||(k21==k1 && k22==k2)||(k31==k1 && k32==k2));
	if(op1 && op2 && op3){
		if(k11-k12==0 && k21-k22==1 && k31-k32==-1){
			return 1;
		}
	}
	k1=max({k11,k21,k31});k2=max({k12,k22,k32});
	op1=((k11==k1-1 && k12==k2)||(k21==k1-1 && k22==k2)||(k31==k1-1 && k32==k2));
	op2=((k11==k1 && k12==k2-1)||(k21==k1 && k22==k2-1)||(k31==k1 && k32==k2-1));
	op3=((k11==k1 && k12==k2)||(k21==k1 && k22==k2)||(k31==k1 && k32==k2));
	if(op1 && op2 && op3){
		if(k11-k12==0 && k21-k22==1 && k31-k32==-1){
			return 1;
		}
	}return 0;
}
void solve(){
	cin>>xt>>yt>>x1t>>y1t>>x2t>>y2t>>u1t>>v1t>>u2t>>v2t>>u3t>>v3t;
	bool ans=0;
	t[0]=0;t[1]=1;t[2]=2;ans=max(ans,check());
	t[0]=0;t[1]=2;t[2]=1;ans=max(ans,check());
	t[0]=1;t[1]=0;t[2]=2;ans=max(ans,check());
	t[0]=1;t[1]=2;t[2]=0;ans=max(ans,check());
	t[0]=2;t[1]=1;t[2]=0;ans=max(ans,check());
	t[0]=2;t[1]=0;t[2]=1;ans=max(ans,check());
	if(ans){
		cout<<"Yes\n";return;
	}cout<<"No\n";
	return;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int t;cin>>t;
	while(t--)solve();
	return 0;
}