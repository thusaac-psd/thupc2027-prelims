#include<bits/stdc++.h>
#define int long long 
using namespace std;
const int N = 2e5+5; 
int n,a[N],sum=0,g=0,P,Q;
bool flag=1;
map<pair<int,int>,vector<int>> cnt;
map<pair<int,int>,pair<int,int>> choice;
struct node{
	int s;
	vector<int> id;
};
vector<node> ans;
int gcd(int x,int y){
	if(y==0) return x;
	return gcd(y,x%y);
}
int count_pow(int x,int p){
	int res=0;
	while(x%p==0){
		res++;
		x/=p;
	}
	return res;
}
int quick_power(int a,int b){
	int res=1;
	while(b){	
		if(b%2==1) res=res*a;
		a=a*a;		
		b/=2;
	}
	return res;
}
void build(){
	for(int i=1;i<=n;i++){
		int p=count_pow(a[i]/g,2),q=count_pow(a[i]/g,3);
		if(p>P||q>Q||quick_power(2,p)*quick_power(3,q)!=a[i]/g) flag=0;
		cnt[{p,q}].push_back(i);
	}
}
bool dfs(int p, int q) {
	if (p==P&&q==Q){
		return cnt[{p,q}].size()==1;
	}
	long long c=cnt[{p,q}].size();
	if (c==1) return false;
	
	if (c==0) {
		if (p+1<=P && dfs(p+1,q)) return true;
		if (q+1<=Q && dfs(p,q+1)) return true;
		return false;
	}
	long long an=c/2;
	while(an>=0&&(c-2*an)%3!=0) an--;
	for (long long a=an; a>=0; a-=3){
		long long b=(c-2 * a)/3;
		if (p+1>P&&a!=0) continue;
		if (q+1>Q&&b!=0) continue;
		for(int i=1;i<=a;i++) cnt[{p+1,q}].push_back(-1);
		for(int i=1;i<=b;i++) cnt[{p,q+1}].push_back(-1);
		bool flag2=false;
		if (p+1<=P) flag2|=dfs(p+1,q);
		if (!flag2&&q+1<=Q) flag2|=dfs(p,q+1);
		if (flag2) {
			choice[{p,q}] = {a, b};
			return true;
		}
		for(int i=1; i<=a; i++) cnt[{p+1,q}].pop_back();
		for(int i=1; i<=b; i++) cnt[{p,q+1}].pop_back();
	}
	return false;
}
signed main(){
	int T;
	cin.tie(0);
	ios::sync_with_stdio(0); 
	cin>>T;
	while(T--){
		sum=0,g=0;
		ans.clear();
		cnt.clear();
		choice.clear();
		flag=1;
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			g=gcd(a[i],g);
			sum+=a[i];
		}
		P=count_pow(sum/g,2),Q=count_pow(sum/g,3);
		if(quick_power(2,P)*quick_power(3,Q)!=sum/g) 
			flag=0;
		else build();
		
		if(flag) {
			if(!dfs(0, 0)) flag = 0;
			else {
				cnt.clear();
				build();
			}
		}
		for(int s=0;s<=P+Q&&flag;s++){
			for(int p=min(s,P);p>=0;p--){
				int q=s-p;
				if(q>Q) continue;
				long long c=cnt[{p,q}].size();
				if(c==0) continue;
				if(p==P&&q==Q){
					if(c!=1) 
						flag=0;
					continue;
				}
				if(c==1){
					flag=0;
					break;
				}	 
				if(!flag) break;
				
				int ansa=choice[{p, q}].first;
				int ansb=choice[{p, q}].second;
				for(int i=1;i<=ansa;i++){
					int i1=cnt[{p,q}].back();
					cnt[{p,q}].pop_back();
					int i2=cnt[{p,q}].back();
					cnt[{p,q}].pop_back();
					ans.push_back({2,{min(i1,i2),max(i1,i2)}});
					cnt[{p+1,q}].push_back(min(i1,i2));
				}
				for(int i=1;i<=ansb;i++){
					int i1=cnt[{p,q}].back();
					cnt[{p,q}].pop_back();
					int i2=cnt[{p,q}].back();
					cnt[{p,q}].pop_back();
					int i3=cnt[{p,q}].back();
					cnt[{p,q}].pop_back();
					ans.push_back({3,{min(i1,min(i2,i3)),i1+i2+i3-min(i1,min(i2,i3))-max(i1,max(i2,i3)),max(i1,max(i2,i3))}});
					cnt[{p,q+1}].push_back(min(i1,min(i2,i3)));
				}
			} 
		}
		if(!flag) 
			cout<<"No"<<endl;
		else{
			cout<<"Yes"<<endl;
			cout<<ans.size()<<endl;
			for(auto v:ans){
				cout<<v.s;
				for(auto i:v.id)
					cout<<" "<<i;
				cout<<endl;
			} 
		} 
	} 
	return 0;
}