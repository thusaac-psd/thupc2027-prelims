#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
int X[5],Y[5],P[5],Q[5];
double a[5][5];
int gcd(int a,int b){
	if(b==0)return a;
	return gcd(b,a%b);
}
bool mo(int a,int b){
	if(b==0)return a==0;
	return a%b==0;
}
bool check(int p,int q){
	int ax=X[1]-X[0],ay=Y[1]-Y[0],bx=X[2]-X[1],by=Y[2]-Y[1];
	int hx=p-X[0],hy=q-Y[0];
	if(!mo(hx*by-hy*bx,ax*by-bx*ay) || !mo(hx*ay-hy*ax,bx*ay-ax*by))return false;
	int a=(hx*by-hy*bx)/(ax*by-bx*ay),b=(hx*ay-hy*ax)/(bx*ay-ax*by);
	if((a+b)%3==0)return true;
	return false;
}
pair<int,int> p[5],q[5];
void solve(){
	for(int i=0;i<3;i++)cin>>X[i]>>Y[i];
	for(int i=0;i<3;i++)cin>>P[i]>>Q[i];
	for(int i=0;i<3;i++){
		int x=i,y=(i+1)%3;
		p[i]=make_pair(X[x]-X[y],Y[x]-Y[y]),q[i]=make_pair(P[x]-P[y],Q[x]-Q[y]);
	}
	sort(p,p+3),sort(q,q+3);
	for(int i=0;i<3;i++)if(p[i]!=q[i]){
		cout<<"No"<<endl;
		return;
	}
	for(int i=0;i<3;i++){
		if(!check(P[i],Q[i])){
			cout<<"No"<<endl;
			return;
		}
		int tmpx=X[0],tmpy=Y[0];
		X[0]=X[1],X[1]=X[2],X[2]=tmpx;
		Y[0]=Y[1],Y[1]=Y[2],Y[2]=tmpy;
	}
	cout<<"Yes"<<endl;
}
signed main(){
	cin.tie(0);cout.tie(0);
	ios::sync_with_stdio(false);
	int T;
	cin>>T;
	while(T--)solve();
}