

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
	_qr[++_cnt]={1,_n/2};
	for(int len = _n/4;len >= 1;len/=2){
		int l = 1+len;
		while(l<=_n){
			_qr[++_cnt]={l,min(l+len*2-1,_n)};
			l+=len*4;
		}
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