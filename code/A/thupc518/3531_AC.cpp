#include<iostream>
#include<queue>
using namespace std;
struct bit{
	int sz,mo;
	vector<int> sn,tr[3];
	bit(): sz(0),mo(1e9+7) {
		cr(false);
	}
	bit(int sz): sz(sz),mo(1e9+7) {
		cr(false);
		tr[1].resize(sz+1);
		tr[2].resize(sz+1);
	}
	bit(int sz,int mo): sz(sz),mo(mo) {
		cr(false);
		tr[1].resize(sz+1);
		tr[2].resize(sz+1);
	}
	bit(int sz,int mo,vector<int> ns): sz(sz),mo(mo),sn(ns) {
		cr(false);
		tr[1].resize(sz+1);
		tr[2].resize(sz+1);
		bd(sn);
	}
	void cr(bool zs) {
		if(zs) sz=0;
		tr[1].clear();
		tr[2].clear();
	}
	int lb(int nm) {
		return (nm&(-nm));
	}
	void ut(int id,int dl,int dn) {
		for(;id<=sz;id+=lb(id)) tr[dn][id]=((tr[dn][id]+dl)%mo+mo)%mo;
	}
	int st(int id,int dn) {
		int rs=0;
		for(;id;id-=lb(id)) rs=((rs+tr[dn][id])%mo+mo)%mo;
		return rs;
	}
	void ud(int lt,int rt,int dl) {
		ut(lt,dl,1);
		ut(rt+1,-dl,1);
		ut(lt,dl*(lt-1),2);
		ut(rt+1,-dl*rt,2);
	}
	int sm(int lt,int rt) {
		return ((rt*st(rt,1)-st(rt,2)-(lt-1)*st(lt-1,1)+st(lt-1,2))%mo+mo)%mo;
	}
	void bd(vector<int> ns) {
		for(int i=1;i<=sz;i++) ud(i,i,ns[i-1]);
	}
};
struct sgt{
	struct node{
		int mn,mx,as,tg1,tg2;
	};
	int sz,mo;
	vector<int> sn;
	vector<node> tr;
	sgt(): sz(0),mo(1e9+7) {
		cr(false);
	}
	sgt(int sz): sz(sz),mo(1e9+7) {
		cr(false);
		tr.resize(4*sz+1);
	}
	sgt(int sz,int mo): sz(sz),mo(mo) {
		cr(false);
		tr.resize(4*sz+1);
	}
	sgt(int sz,int mo,vector<int> ns): sz(sz),mo(mo),sn(ns) {
		cr(false);
		tr.resize(4*sz+1);
		bd(1,1,sz);
	}
	void cr(bool zs) {
		if(zs) sz=0;
		tr.clear();
	}
	void pu(int id) {
		tr[id].mn=(min(tr[2*id].mn,tr[2*id+1].mn)%mo+mo)%mo;
		tr[id].mx=(max(tr[2*id].mx,tr[2*id+1].mx)%mo+mo)%mo;
		tr[id].as=((tr[2*id].as+tr[2*id+1].as)%mo+mo)%mo;
	}
	void bd(int id,int lt,int rt) {
		tr[id].tg1=0;
		tr[id].tg2=1;
		if(lt==rt) {
			tr[id].mn=tr[id].mx=tr[id].as=sn[lt-1];
			return;
		}
		int md=(lt+rt)/2;
		bd(2*id,lt,md);
		bd(2*id+1,md+1,rt);
		pu(id);
	}
	void bl() {
		bd(1,1,sz);
	}
	void at1(int id,int lt,int rt,int dl) {
		tr[id].tg1=((tr[id].tg1+dl)%mo+mo)%mo;
		tr[id].mn=((tr[id].mn+dl)%mo+mo)%mo;
		tr[id].mx=((tr[id].mx+dl)%mo+mo)%mo;
		tr[id].as=((tr[id].as+dl*(rt-lt+1))%mo+mo)%mo;
	}
	void at2(int id,int lt,int rt,int dl) {
		tr[id].tg1=((tr[id].tg1*dl)%mo+mo)%mo;
		tr[id].tg2=((tr[id].tg2*dl)%mo+mo)%mo;
		tr[id].mn=((tr[id].mn*dl)%mo+mo)%mo;
		tr[id].mx=((tr[id].mx*dl)%mo+mo)%mo;
		tr[id].as=((tr[id].as*dl)%mo+mo)%mo;
	}
	void pd(int id,int lt,int rt) {
		if(tr[id].tg1 || tr[id].tg2!=1) {
			int md=(lt+rt)/2;
			at2(2*id,lt,md,tr[id].tg2);
			at1(2*id,lt,md,tr[id].tg1);
			at2(2*id+1,md+1,rt,tr[id].tg2);
			at1(2*id+1,md+1,rt,tr[id].tg1);
			tr[id].tg1=0;
			tr[id].tg2=1;
		}
	}
	void ud(int po,int ul,int ur,int id,int lt,int rt,int dl) {
		if(ul<=lt && rt<=ur) {
			if(po==1) at1(id,lt,rt,dl);
			else at2(id,lt,rt,dl);
			return;
		}
		pd(id,lt,rt);
		int md=(lt+rt)/2;
		if(ul<=md) ud(po,ul,ur,2*id,lt,md,dl);
		if(ur>md) ud(po,ul,ur,2*id+1,md+1,rt,dl);
		pu(id);
	}
	void ut(int po,int ul,int ur,int dl) {
		ud(po,ul,ur,1,1,sz,dl);
	}
	pair<pair<int,int>,int> qr(int ul,int ur,int id,int lt,int rt) {
		if(ul<=lt && rt<=ur) return make_pair(make_pair(tr[id].mn,tr[id].mx),tr[id].as);
		pd(id,lt,rt);
		int md=(lt+rt)/2;
		pair<pair<int,int>,int> rs=make_pair(make_pair(0x3f3f3f3f,-0x3f3f3f3f),0);
		if(ul<=md) {
			pair<pair<int,int>,int> rl=qr(ul,ur,2*id,lt,md);
			rs.first.first=(min(rs.first.first,rl.first.first)%mo+mo)%mo;
			rs.first.second=(max(rs.first.second,rl.first.second)%mo+mo)%mo;
			rs.second=((rs.second+rl.second)%mo+mo)%mo;
		}
		if(ur>md) {
			pair<pair<int,int>,int> rl=qr(ul,ur,2*id+1,md+1,rt);
			rs.first.first=(min(rs.first.first,rl.first.first)%mo+mo)%mo;
			rs.first.second=(max(rs.first.second,rl.first.second)%mo+mo)%mo;
			rs.second=((rs.second+rl.second)%mo+mo)%mo;
		}
		return rs;
	}
	pair<pair<int,int>,int> qu(int ul,int ur) {
		return qr(ul,ur,1,1,sz);
	}
};
int t,sm[27];
string sr;
bool ok;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>t;
	while(t--) {
		ok=false;
		for(int i=1;i<=26;i++) sm[i]=0;
		cin>>sr;
		for(char i:sr) sm[i-'a'+1]++;
		cin>>sr;
		for(char i:sr) sm[i-'a'+1]--;
		for(int i=1;i<=26;i++)
			if(sm[i]%2!=0)
				ok=true;
		if(!ok) cout<<1;
		else cout<<0;
	}
	cout<<"\n";
	return 0;
}