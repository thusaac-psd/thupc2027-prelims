#include<bits/stdc++.h>
using namespace std;
int n,x,y,L,R,l,u[100009],v[100009];
string s;
inline bool chk(int x){
	for(int i=0;i<l;++i) if((s[i]=='1')!=(x>=u[i]&&x<=v[i])) return 0;
	return 1;
}
int main(){
//	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>n;
	if(n==2){
		cout<<"1\n2 2"<<endl,cin>>s;
		cout<<(s[0]=='1'?2:1)<<endl;
		return 0;
	}
	x=2,y=3,l=1,u[0]=2,v[0]=3;
	while(1){
		x=y,y=min(n,y+2),u[l]=x,v[l]=y,++l;
		if(x>2&&x>=n-1) break;
	}
	cout<<l<<"\n";
	for(int i=0;i<l;++i) cout<<u[i]<<" "<<v[i]<<"\n";
	cout.flush(),cin>>s;
	L=R=-1;
	for(int i=0;i<l;++i) if(s[i]=='1'){L=u[i],R=v[i];break;}
	if(L==-1) return cout<<1<<endl,0;
	for(int i=L;i<=R;++i) if(chk(i)) return cout<<i<<endl,0;
	return 0;
}