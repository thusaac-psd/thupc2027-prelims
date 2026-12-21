#include<bits/stdc++.h>

using namespace std;

#define LL long long

int T;
LL px[3],py[3],qx[3],qy[3];
set<vector<int>> st;
queue<vector<int>> qq;

void init(){
	vector<int> s={0,0,1,0,0,1};
	st.insert(s);
	qq.push(s);
	while(!qq.empty()){
		vector<int> cur=qq.front();
		qq.pop();
		for(int i=0;i<3;i++){
			vector<int> nxt=cur;
			int j=(i+1)%3;
			int k=(i+2)%3;
			nxt[2*i]=(cur[2*j]+cur[2*k]-cur[2*i])%3;
			if(nxt[2*i]<0){
				nxt[2*i]+=3;
			}
			nxt[2*i+1]=(cur[2*j+1]+cur[2*k+1]-cur[2*i+1])%3;
			if(nxt[2*i+1]<0){
				nxt[2*i+1]+=3;
			}
			if(!st.count(nxt)){
				st.insert(nxt);
				qq.push(nxt);
			}
		}
	}
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	init();
	cin>>T;
	while(T--){
		for(int i=0;i<3;i++){
			cin>>px[i]>>py[i];
		}
		for(int i=0;i<3;i++){
			cin>>qx[i]>>qy[i];
		}
		LL e1x=px[1]-px[0],e1y=py[1]-py[0];
		LL e2x=px[2]-px[0],e2y=py[2]-py[0];
		LL v=e1x*e2y-e1y*e2x;
		if(v==0){
			cout<<"No\n";
			continue;
		}
		vector<int> ss(6);
		bool ok=1;
		for(int i=0;i<3;i++){
			LL dx=qx[i]-px[0],dy=qy[i]-py[0];
			LL c1=dx*e2y-dy*e2x;
			LL c2=e1x*dy-e1y*dx;
			if(c1%v!=0||c2%v!=0){
				ok=0;
				break;
			}
			LL a=c1/v,b=c2/v;
			ss[2*i]=(a%3+3)%3;
			ss[2*i+1]=(b%3+3)%3;
		}
		if(ok&&st.count(ss)){
			cout<<"Yes\n";
		}else{
			cout<<"No\n";
		}
	}
	return 0;
}