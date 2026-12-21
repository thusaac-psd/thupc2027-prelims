#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define i8 __int128
int t;
ll X[5],Y[5],U[5],V[5];
i8 p[5],q[5];
bool check(i8 a,i8 b,i8 c,i8 d){
    if(a==1&&b==0&&c==0&&d==1) return 1;
    if(a==1&&b==1&&c==0&&d==-1) return 1;
    if(a==-1&&b==0&&c==1&&d==1) return 1;
    if(a==0&&b==1&&c==-1&&d==-1) return 1;
    if(a==0&&b==-1&&c==-1&&d==0) return 1;
    if(a==-1&&b==-1&&c==1&&d==0) return 1;
    return 0;
}
void solve(){
    for(int i=1;i<=3;i++) cin>>X[i]>>Y[i];
    for(int i=1;i<=3;i++) cin>>U[i]>>V[i];
	i8 ax=X[2]-X[1],ay=Y[2]-Y[1],bx=X[3]-X[1],by=Y[3]-Y[1];
	for(int i=1;i<=3;i++){
		i8 tmp=(U[i]-X[1])*ay-(V[i]-Y[1])*ax;
		i8 cnt=bx*ay-ax*by;
		if(tmp%cnt!=0){
			cout<<"No\n";
			return ;
		}
		q[i]=tmp/cnt;
		tmp=U[i]-X[1]-q[i]*bx;
		if(ax!=0){
		    if(tmp%ax!=0){
		        cout<<"No\n";
		        return ;
		    }
		    p[i]=tmp/ax;
		}
		else{
		    tmp=V[i]-Y[1]-q[i]*by;
		    if(tmp%ay!=0){
		        cout<<"No\n";
		        return ;
		    }
		    p[i]=tmp/ay;
		}
	}
	if((p[1]-q[1])%3!=0){
		cout<<"No\n";
		return ;
	}
	i8 a=p[2]-p[1],b=p[3]-p[1],c=q[2]-q[1],d=q[3]-q[1];
	if(check(a,b,c,d)) cout<<"Yes\n";
	else cout<<"No\n";
}
int main(){
    ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>t;
    while(t--) solve();
    return 0;
}