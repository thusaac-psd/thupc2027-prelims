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
	if(n%2==0){
		len=n/2;
		cout<<(n-1)-len+1<<"\n"; cout.flush();
		for(int i(1);i<=(n-1)-len+1;++i){
			cout<<i<<" "<<i+len-1<<"\n";
			cout.flush(); 
		}cin>>res;
		res="#"+res;
		int st(1),flag(0);
		for(int i(1);i<=(n-1)-len+1;++i){
			if(res[i]=='1'){
				++cnt;
				flag=1;
				t.add(i,1),t.add(i+len,-1);
			}else if(!flag) st=i+len;
		}
		if(!cnt) cout<<n<<"\n",cout.flush();
		else{
			for(int i(st);i<n;++i){
				if(t.query(i)==cnt){
					cout<<i<<"\n"; cout.flush();
					break ;
				}
			}
		}
	}else{
		len=(n+1)/2;
		cout<<n-len+1<<"\n"; cout.flush();
		for(int i(1);i<=n-len+1;++i){
			cout<<i<<" "<<i+len-1<<"\n";
			cout.flush();
		}cin>>res;
		res="#"+res;
		int st(1),flag(0);
		for(int i(1);i<=n-len+1;++i){
			if(res[i]=='1'){
				flag=1;
				++cnt;
				t.add(i,1),t.add(i+len,-1);
			}else if(!flag) st=i+len;
		}
		for(int i(st);i<=n;++i){
			if(t.query(i)==cnt){
				cout<<i<<"\n";
				cout.flush();
				break ;
			}
		}
	}
	return 0;
}