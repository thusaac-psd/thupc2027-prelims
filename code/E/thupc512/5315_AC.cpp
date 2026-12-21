

#include <bits/stdc++.h>

using namespace std;

#define int long long
#define maxn 500005

int _n,_cnt,_ans;
string s;
int _bj[maxn];
struct pp{
	int l,r;
}_qr[maxn];

int _tree[maxn];
void add(int x,int v){
	for(;x<=_n;x+=(x&-x)){
		_tree[x]+=v;
	}
}
void radd(int l,int r,int v){
	add(l,v);
	add(r+1,-v);
}
int qrr(int x){
	int res=0;
	for(;x>0;x-=(x&-x)){
		res+=_tree[x];
	}
	return res;
}

void js(int l,int r,int k){
	if(l==r){
		return;
	}
	if(l==r-1){
		_qr[++_cnt]={l,l};
		return;
	}
	int mid = (l+r)/2;
	_qr[++_cnt]={l,mid};
}


signed main(){
	cin >> _n;
	int m = (_n+1)/2;
	for(int i = 1;i <= m;i++){
		_qr[++_cnt]={max(1ll,2*i-2),min(_n-1,2*i)};
	}
	cout << _cnt <<endl;
	for(int i = 1;i <= _cnt;i++){
		cout << _qr[i].l <<' '<<_qr[i].r<<endl;
	}
	cin >> s;
	s = " "+s;
	for(int i = 1;i <= _cnt;i++){
		if(s[i]=='0'){
			radd(_qr[i].l,_qr[i].r,1);
		}else{
			radd(1,_qr[i].l-1,1);
			radd(_qr[i].r+1,_n,1);
		}
	}
	for(int i = 1;i <= _n;i++){
		if(qrr(i)==0){
			_ans = i;
		}
	}
	cout << _ans<<endl;
	return 0;
}