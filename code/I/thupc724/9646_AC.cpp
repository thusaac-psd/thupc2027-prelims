#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

struct node{
	ll x,y;
	node operator +(node b){return {x+b.x,y+b.y};}
	node operator -(node b){return {x-b.x,y-b.y};}
	bool operator ==(node b){return x==b.x &&y==b.y;}
};

ll cross(node a,node b){
	return a.x*b.y-a.y*b.x;
}

struct State{
	node a,b;
};

State work(State cur,int op){
	node a=cur.a,b=cur.b;
	if(op == 0)return {{-b.x,-b.y},{-a.x,-a.y}};
	if(op == 1)return {b-a,b};
	return {a,a-b};
}

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin>>T;
	while(T--){
		node p[4],q[4];
		for(int i = 1;i <= 3;i++)cin>>p[i].x>>p[i].y;
		for(int i = 1;i <= 3;i++)cin>>q[i].x>>q[i].y;
		node a = p[2]-p[1];
		node b = p[3]-p[1];
		node delta = q[1]-p[1];
		ll det = cross(a,b);
		ll u=cross(delta,b),v=cross(a,delta);
		if(u % det || v % det || (u/det%3-v/det%3)%3){
			cout << "nO\n";
			continue;
		}
		State state[10];
		int cnt = 1;
		state[0] = {a,b};
		for(int i = 0;i < cnt;i++){
			for(int j = 0;j < 3;j++){
				State nxt = work(state[i],j);
				bool flag = 0;
				for(int k = 0;k < cnt;k++){
					if(nxt.a == state[k].a && nxt.b == state[k].b){
						flag = 1;
						break;
					}
				}
				if(!flag) state[cnt++] = nxt;
			}
		}
		bool ans = 0;
		node targetA = q[2]-q[1];
		node targetB = q[3]-q[1];
		for(int i = 0;i < cnt;i++){
			if(state[i].a == targetA && state[i].b == targetB){
				ans = 1;
				break;
			}
		}
		cout<<(ans?"YeS":"nO")<<"\n";
	}
	return 0;
}