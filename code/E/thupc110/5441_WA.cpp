#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N(1e5+5);
int n,len;
string res;
struct BIT{
	int tr[N];
	#define lowbit(x) (x&(-x))
	inline void add(int x,int k){
		for(;x<=n;x+=lowbit(x)) tr[x]+=k;
		return ;
	}
	inline int query(int x){
		int res(0);
		for(;x;x-=lowbit(x)) res+=tr[x];
		return res;
	}
}t;
int cnt;
int main(){
//	ios::sync_with_stdio(0);
//	cin.tie(0); cout.tie(0);
	cin>>n;
	len=(n+1)/2;
	cout<<n-len+1<<"\n"; cout.flush();
	for(int i(1);i<=n-len+1;++i){
		cout<<i<<" "<<i+len-1<<"\n"; cout.flush();
	}cin>>res;
	res="#"+res;
	for(int i(1);i<=n-len+1;++i) if(res[i]=='1') t.add(i,1),t.add(i+len,-1),++cnt;
	for(int i(1);i<=n;++i)
		if(t.query(i)==cnt){
			cout<<i<<"\n"; cout.flush();
			break ;
		}
	return 0;
}