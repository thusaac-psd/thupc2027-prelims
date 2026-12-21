#include<bits/stdc++.h>
using namespace std;
int t,n,z,l,r;
string s;
queue<int> q;
stack<int> Q;
queue<int> u,v;
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		cin>>n>>s,z=-1;
		for(int i=0;i<n;++i) s[i]^='0';
		for(int i=1;i+1<n;++i) if(s[i-1]&&s[i]&&s[i+1]) Q.push(i),s[i-1]=s[i]=s[i+1]=0;
		for(int i=1;i<n;++i){bool flag=1;for(int j=i-1;j<=i+1;++j) if(j>=0&&j<n&&s[j]!=s[i]){flag=0;break;}if(flag){z=i;break;}}
		if(z==-1&&s[0]==s[1]) z=0;
		if(z==-1){cout<<"-1\n";continue;}
		l=r=0;
		for(int i=0;i<z-1;++i) if(s[i]) ++l,u.push(i);
		for(int i=n-1;i>z+1;--i) if(s[i]) ++r,v.push(i);
		int A=min(r*2,r+(3-r*2%3)%3),B=min(l*2,l+(3-l*2%3)%3);
		while(l>A){
			int x=u.front();
			u.pop();
			if(l-A>1&&u.front()==x+1){
				int y=u.front();
				u.pop();
				if(y==n-3) q.push(n-1),q.push(n-3),q.push(n-1);
				else q.push(y),q.push(n-1),q.push(n-2);
				l-=2;
			}
			else q.push(x+1),q.push(x+2),--l;
		}
		while(r>B){
			int x=v.front();
			v.pop();
			if(r-B>1&&v.front()==x-1){
				int y=v.front();
				v.pop();
				if(y==2) q.push(0),q.push(2),q.push(0);
				else q.push(y),q.push(0),q.push(1);
				r-=2;
			}
			else q.push(x-1),q.push(x-2),--r;
		}
		while(l){
			if(l>=r){
				int x=u.front();
				u.pop();
				int y=u.front(),z=v.front();
				u.pop(),v.pop();
				if(y==x+1) q.push(y),q.push(z-1),q.push(z-2);
				else q.push(x+1),q.push(z-1),q.push(x+2),q.push(y+1),q.push(y+2);
				l-=2,--r;
			}
			else{
				int x=v.front();
				v.pop();
				int y=v.front(),z=u.front();
				u.pop(),v.pop();
				if(y==x-1) q.push(y),q.push(z+1),q.push(z+2);
				else q.push(x-1),q.push(z+1),q.push(x-2),q.push(y-1),q.push(y-2);
				r-=2,--l;
			}
		}
		cout<<q.size()+Q.size()<<"\n";
		while(!q.empty()) cout<<q.front()+1<<" ",q.pop();
		while(!Q.empty()) cout<<Q.top()+1<<" ",Q.pop();
		cout<<"\n";
	}
	return 0;
}