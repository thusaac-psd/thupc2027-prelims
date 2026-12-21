#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,m,cnt,ansl,ansr;
string s;
vector<pair<int,int> > vc;
void sct(int l,int r){
	if(r-l<=1)return;
	int mi=l+r>>1;
	int mil=l+mi>>1,mir=mi+1+r>>1;
	mil++;
	m++;
	sct(l,mi);
	sct(mi+1,r);
}
void sc(int l,int r){
	if(r-l<=1)return;
	int mi=l+r>>1;
	int mil=l+mi>>1,mir=mi+1+r>>1;
//	cout<<mi+1+r<<'\n';
	mil++;
	cout<<mil<<" "<<mir<<endl;
	sc(l,mi);
	sc(mi+1,r);
}
void fd(int l,int r){
	if(r-l<=1)return;
	int mi=l+r>>1;
	int mil=l+mi>>1,mir=mi+1+r>>1;
//	cout<<mi+1+r<<'\n';
	mil++;
	if(s[cnt]=='1'){
		ansl=std::max(ansl,mil);
		ansr=std::min(ansr,mir);
	}
	else{
		if(ansr<mil||ansl>mir);
		else{
			if(mil<=ansl&&ansl<=mir)ansl=mir+1;
			else ansr=mil-1;
		}
	}
	cnt++;
	fd(l,mi);
	fd(mi+1,r);
}
signed main(){
	cout.flush();
	cin>>n;
	m++;
	sct(1,n);
	cout<<m<<endl;
	cout<<1<<" "<<(n+1)/2<<endl;
	sc(1,n);
	cin>>s;
	ansl=1,ansr=n;
	int mil=1,mir=(n+1)/2;
	if(s[cnt]=='1'){
		ansl=std::max(ansl,mil);
		ansr=std::min(ansr,mir);
	}
	else{
		if(ansr<mil||ansl>mir);
		else{
			if(mil<=ansl&&ansl<=mir)ansl=mir+1;
			else ansr=mil-1;
		}
	}
	cnt++;
	fd(1,n);
	if(ansl==ansr)cout<<ansl<<endl;
	else{
		cout<<"ERROR"<<endl;
		cout<<ansl<<" "<<ansr<<endl;
	} 
	return 0;
}

