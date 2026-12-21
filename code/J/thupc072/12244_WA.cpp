#include<bits/stdc++.h>
using namespace std;

const int MAX=3e5;

int t;
int n;
int a[MAX+5],b[MAX+5];
char ch;

int ln;
int sq[MAX*2+5];

void output(){
	cout<<ln<<'\n';
	for(int i=1;i<=ln;++i){
		cout<<sq[i]<<' ';
	}
	cout<<'\n';
	if(ln>n-1){
		for(int i=1;i<=n;++i){
			cout<<a[i];
		}
		cout<<'\n';
		exit(1);
		return;
	}
	return;
}

namespace tt1{
	int ty;
	
	void add(int x){
		if(ty==0){
			sq[++ln]=x;
		}
		else{
			sq[++ln]=n-x+1;
		}
		return;
	}
	
	void work(int o){
		ty=o;
		for(int i=n;i>=5;--i){
			if(a[i]==0){
				continue;
			}
			if(a[i-1]==0){
				add(i-1);
				add(i-2);
				a[i]=0;
				continue;
			}
			if(a[i-1]==1 && a[i-2]==0){
				add(i-1);
				add(1);
				add(2);
				a[i]=0;
				a[i-1]=0;
				continue;
			}
			if(a[i-1]==1 && a[i-2]==1){
				add(i-1);
				a[i]=0;
				a[i-1]=0;
				a[i-2]=0;
			}
		}
		if(a[1]==0 && a[2]==0 && a[3]==1 && a[4]==1){
			add(1);
			add(3);
			add(1);
			return;
		}
		if(a[4]==1){
			add(3);
			add(2);
		}
		if(a[3]==1){
			add(2);
			if(a[1]==0){
				add(1);
			}
		}
		return;
	}
}

namespace tt2{
	int stk1[MAX+5],ln1[MAX+5],tp1;
	int stk2[MAX+5],ln2[MAX+5],tp2;
	
	void work(int p){
		int o=a[p];
		a[p-1]=0;
		a[p]=0;
		a[p+1]=0;
		tp1=0;
		tp2=0;
		for(int i=1;i<p-1;++i){
			if(a[i]==0){
				continue;
			}
			stk1[++tp1]=i+1;
			if(a[i]==a[i+1]){
				if(a[i+1]==a[i+2]){
					ln1[tp1]=0;
					a[i]^=1;
					a[i+1]^=1;
					a[i+2]^=1;
				}
				else{
					ln1[tp1]=1;
					a[i]^=1;
					a[i+1]^=1;
				}
			}
			else{
				ln1[tp1]=2;
				a[i]^=1;
			}
		}
		for(int i=n;i>p+1;--i){
			if(a[i]==0){
				continue;
			}
			stk2[++tp2]=i-1;
			if(a[i]==a[i-1]){
				if(a[i-1]==a[i-2]){
					ln2[tp2]=0;
					a[i]^=1;
					a[i-1]^=1;
					a[i-2]^=1;
				}
				else{
					ln2[tp2]=1;
					a[i]^=1;
					a[i-1]^=1;
				}
			}
			else{
				ln2[tp2]=2;
				a[i]^=1;
			}
		}
		
		return;
	}
}

void solve(){
	ln=0;
	if(n==1){
		if(a[1]==1){
			sq[++ln]=1;
		}
		output();
		return;
	}
	int fg=0;
	for(int i=2;i<n;++i){
		if(a[i-1]==a[i] && a[i]==a[i+1]){
			fg=1;
		}
	}
	if(a[1]==a[2]){
		fg=1;
	}
	if(a[n-1]==a[n]){
		fg=1;
	}
	if(fg==0){
		cout<<"-1\n";
		return;
	}
	if(a[1]==a[2]){
		tt1::work(0);
		output();
		return;
	}
	if(a[n-1]==a[n]){
		reverse(a+1,a+n+1);
		tt1::work(1);
		output();
		return;
	}
	cout<<"-1\n";
	return;
	for(int i=2;i<n;++i){
		if(a[i-1]==a[i] && a[i]==a[i+1]){
			tt2::work(i);
			return;
		}
	}
	output();
	return;
}

int main(){
	//freopen("1.in","r",stdin);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;++i){
			cin>>ch;
			a[i]=ch-'0';
			b[i]=a[i];
		}
		solve();
	}
	return 0;
}