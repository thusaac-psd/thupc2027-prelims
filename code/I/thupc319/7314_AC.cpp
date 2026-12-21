#include<bits/stdc++.h>
using namespace std;
#define int long long
int T,g[4];
struct A{int x,y;}a[4],b[4];
bool pd(int p,int q,int r){
    int x=b[p].x-a[1].x,y=b[p].y-a[1].y;
    if(b[q].x-a[2].x!=x||b[q].y-a[2].y!=y)return 0;
    if(b[r].x-a[3].x!=x||b[r].y-a[3].y!=y)return 0;
    return 1;
}
bool ch(){
	for(int i=1;i<=3;i++)g[i]=i;
	do{
		int p=g[1],q=g[2],r=g[3];
        if(!pd(p,q,r))continue;
        int dx=b[p].x-a[1].x,dy=b[p].y-a[1].y;
        int x1=a[2].x-a[1].x,y1=a[2].y-a[1].y;
        int x2=a[3].x-a[1].x,y2=a[3].y-a[1].y;
        int d=x1*y2-x2*y1,s1=dx*y2-dy*x2,s2=x1*dy-y1*dx;
        if(s1%d||s2%d)continue;
        s1/=d,s2/=d;
        int k=((s1%3-s2%3)%3+3)%3;
        if(p==k+1&&q==(k+1)%3+1&&r==(k+2)%3+1)return 1;
	}while(next_permutation(g+1,g+4));
	return 0;
}
signed main(){
	ios::sync_with_stdio(0);
	cin>>T;
	while(T--){
		for(int i=1;i<=3;i++)cin>>a[i].x>>a[i].y;
		for(int i=1;i<=3;i++)cin>>b[i].x>>b[i].y;
		if(ch()){cout<<"Yes\n";continue;}
		a[2].x=a[1].x+a[3].x-a[2].x;
		a[2].y=a[1].y+a[3].y-a[2].y;
//		cout<<a[1].x<<' '<<a[1].y<<'\n';
//		cout<<a[2].x<<' '<<a[2].y<<'\n';
//		cout<<a[3].x<<' '<<a[3].y<<'\n';
		cout<<(ch()?"Yes\n":"No\n"); 
	} 
	return 0;
} 