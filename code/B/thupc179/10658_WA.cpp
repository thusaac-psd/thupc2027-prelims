#include<bits/stdc++.h>
#define N 2000005
#define ll long long
using namespace std;
const int V=1e6+5,p=999997;
struct node{
	int head[V];
	int nxt[V];
	int val[V];
	int to[V];
	int cnt;
	inline int ask(int x){
		int z=x%p;
		for(int i=head[z];i;i=nxt[i]){
			if(to[i]==x) return i;
		}
		return 0;
	}
	inline int add(int x){
		int pp=ask(x);
		if(pp) return pp;
		int z=x%p;
		++cnt;
		nxt[cnt]=head[z];
		head[z]=cnt;
		to[cnt]=x;
		return cnt;
	}
	inline bool check(int x){
		int pp=ask(x);
		if(pp==0) return 0;
		else return 1;
	}
}T;
int main(){
	
	return 0;
}
