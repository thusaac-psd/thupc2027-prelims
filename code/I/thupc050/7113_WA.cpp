#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
int X[5],Y[5],P[5],Q[5];
int gcd(int a,int b){
	if(b==0)return a;
	return gcd(b,a%b);
}
bool mo(int a,int b){
	if(b==0)return a==0;
	return a%b==0;
}
bool check(int p,int q){
//	cout<<p<<" "<<q<<endl;
	int ax=X[1]-X[0],ay=Y[1]-Y[0],bx=X[2]-X[1],by=Y[2]-Y[1];
	int hx=p-X[0],hy=q-Y[0];
//	cout<<ax<<" "<<bx<<" "<<hx<<endl;
//	cout<<ay<<" "<<by<<" "<<hy<<endl;
	if(!mo(hx*by-hy*bx,ax*by-bx*ay) || !mo(hx*ay-hy*ax,ax*by-bx*ay))return false;
	int a=(hx*by-hy*bx)/(ax*by-bx*ay),b=(hx*ay-hy*ax)/(bx*ay-ax*by);
//	cout<<a<<" "<<b<<endl;
	if((a+b)%3==0)return true;
	return false;
}
void solve(){
	for(int i=0;i<3;i++)cin>>X[i]>>Y[i];
	for(int i=0;i<3;i++)cin>>P[i]>>Q[i];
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