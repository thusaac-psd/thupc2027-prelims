#include<bits/stdc++.h>
#define N 2005
#define base 1000000007ull
#define ull unsigned long long
#define db long double
#define P(x) ((x) * (x))
using namespace std;
const ull pw[] = {1,base,base * base,base * base * base,base * base * base * base,base * base * base * base * base};
struct node{
	int ax,ay,bx,by,cx,cy;
	bool operator == (const node &opt) const {
		return ax == opt.ax and ay == opt.ay and bx == opt.bx and by == opt.by and cx == opt.cx and cy == opt.cy;
	}
} st,ed;
struct my_hash{
	ull operator()(const node &opt) const {
		return (1ull * opt.ax + base) * pw[5] + (1ull * opt.ay + base) * pw[4] + (1ull * opt.bx + base) * pw[3] + (1ull * opt.by + base) * pw[2] + (1ull * opt.cx + base) * pw[1] + (1ull * opt.cy + base) * pw[0];
	}
};
struct prnode{
	node now;
	ull step;
	bool operator < (const prnode &opt) const {
		return step > opt.step;
	}
};
int Q;
unordered_set<node,my_hash> vis;
priority_queue<prnode> q;
bool flag;
db opt,maxx;
ull calc(node opt){
	return 1ull * abs(opt.ax - ed.ax) + 1ull * abs(opt.ay - ed.ay) + 1ull * abs(opt.bx - ed.bx) + 1ull * abs(opt.by - ed.by) + 1ull * abs(opt.cx - ed.cx) + 1ull * abs(opt.cy - ed.cy);
}
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin >> Q;
	opt = 2.0l / (db)(Q);
	while(Q --){
		maxx += opt;
		while(!q.empty()){
			q.pop();
		}
		vis.clear();
		vis.max_load_factor(0.75);
		cin >> st.ax >> st.ay >> st.bx >> st.by >> st.cx >> st.cy;
		cin >> ed.ax >> ed.ay >> ed.bx >> ed.by >> ed.cx >> ed.cy;
		vis.insert(st);
		q.push({st,calc(st)});
		flag = false;
		while(!q.empty() and (db)(clock()) / (db)(CLOCKS_PER_SEC) < maxx){
			node now = q.top().now;
			q.pop();
			if(now == ed){
				flag = true;
				break;
			}
			node nxt = now;
			nxt.ax = now.bx + now.cx - now.ax;
			nxt.ay = now.by + now.cy - now.ay;
			if(vis.insert(nxt).second){
				q.push({nxt,calc(nxt)});
			}
			nxt = now;
			nxt.bx = now.ax + now.cx - now.bx;
			nxt.by = now.ay + now.cy - now.by;
			if(vis.insert(nxt).second){
				q.push({nxt,calc(nxt)});
			}
			nxt = now;
			nxt.ax = now.bx + now.ax - now.cx;
			nxt.ay = now.by + now.ay - now.cy;
			if(vis.insert(nxt).second){
				q.push({nxt,calc(nxt)});
			}
		}
		if(flag){
			cout << "yes\n";
		}else{
			cout << "no\n";
		}
	}
	return 0;
}