#include<bits/stdc++.h>
#define int long long
#define ys ios::sync_with_stdio(0);
#define mc cin.tie(0);
#define zmdNB cout.tie(0);
#define endl '\n'
using namespace std;
const int N=2e5+10;
int n,m,ans,t;
struct node{int x,y;};
node dis(node a,node b){return {a.x-b.x,a.y-b.y};}
int cc(node a,node b){return a.x*b.y-a.y*b.x;}
bool check(node a,node b){
	node c=dis(a,b);
	return (!c.x&&abs(c.y)==1)||(!c.y&&abs(c.x)==1)||(c.x==1&&c.y==-1)||(c.y==1&&c.x==-1);
}
node p[5],q[5],z[5];
signed main(){
	ys mc zmdNB
    cin>>t;
	while(t--){
		for(int i=1;i<=3;i++)cin>>p[i].x>>p[i].y;
		for(int i=1;i<=3;i++)cin>>q[i].x>>q[i].y;
		node a=dis(p[2],p[1]),b=dis(p[3],p[1]);
		int S=cc(a,b);
		bool f=1;
		for(int i=1;i<=3;i++){
			node d=dis(q[i],p[1]);
			int S1=cc(d,b),S2=cc(a,d);
			if(S1%S!=0||S2%S!=0){f=0;break;}
			z[i]={S1/S,S2/S};
			if((z[i].x+2*z[i].y-i+1)%3!=0){f=0;break;}
		}
		if(f){
			for(int i=1;i<=3;i++){
				if(!check(z[i],z[((i+1)-1)%3+1])){f=0;break;}
			}
		}
		if(f)cout<<"Yes\n";
		else cout<<"No\n";
	}
	return 0;
}