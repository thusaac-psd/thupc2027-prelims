#include<bits/stdc++.h>

using namespace std;

class fastIO{private:char ibuf[50007],*p1=ibuf,*p2=ibuf,obuf[50007],*p3=obuf,sta[50];bool file_end=false;char get(){return p1==p2&&(p2=(p1=ibuf)+fread(ibuf,1,50007,stdin),p1==p2)?(file_end=true),char(EOF):*p1++;}void put(const char x){p3-obuf<50007?*p3++=x:(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x);}public:explicit operator bool(){return!file_end;}size_t flush(){size_t f=fwrite(obuf,p3-obuf,1,stdout);p3=obuf;*p3=0;return f;}fastIO&operator>>(char&t){for(t=get();!isgraph(t);t=get());return*this;}template<typename any>typename std::enable_if<std::is_same<any,char>::value,any>::type tpval(){char t;for(t=get();!isgraph(t);t=get());return t;}fastIO&operator>>(char*t){char c;for(c=get();!isgraph(c);c=get());for(;isgraph(c);c=get())*t=c,t++;*t=0;return*this;}fastIO&operator>>(std::string&t){t.clear();char c;for(c=get();!isgraph(c);c=get());for(;isgraph(c);c=get())t+=c;return*this;}template<typename any>typename std::enable_if<std::is_same<any,std::string>::value,any>::type tpval(){std::string t;char c;for(c=get();!isgraph(c);c=get());for(;isgraph(c);c=get())t+=c;return t;}template<typename any>typename std::enable_if<(std::is_signed<any>::value&&std::is_integral<any>::value&&!std::is_same<any,char>::value)||std::is_same<any,__int128_t>::value,fastIO>::type&operator>>(any&t){t=0;bool i=0;char c=get();for(;!isdigit(c);c=get())if(c==45)i=true;for(;isdigit(c);c=get())t=t*10+c-48;if(i==1)t=-t;return*this;}template<typename any>typename std::enable_if<(std::is_signed<any>::value&&std::is_integral<any>::value&&!std::is_same<any,char>::value)||std::is_same<any,__int128_t>::value,any>::type tpval(){any t=0;bool i=0;char c=get();for(;!isdigit(c);c=get())if(c==45)i=true;for(;isdigit(c);c=get())t=t*10+c-48;if(i==1)t=-t;return t;}template<typename any>typename std::enable_if<(std::is_unsigned<any>::value&&std::is_integral<any>::value&&!std::is_same<any,char>::value)||std::is_same<any,__uint128_t>::value,fastIO>::type&operator>>(any&t){t=0;char c=get();for(;!isdigit(c);c=get());for(;isdigit(c);c=get())t=t*10+c-48;return*this;}template<typename any>typename std::enable_if<(std::is_unsigned<any>::value&&std::is_integral<any>::value&&!std::is_same<any,char>::value)||std::is_same<any,__uint128_t>::value,any>::type tpval(){any t=0;char c=get();for(;!isdigit(c);c=get());for(;isdigit(c);c=get())t=t*10+c-48;return t;}template<typename any1,typename any2>fastIO&operator>>(std::pair<any1,any2>&t){return*this>>t.first>>t.second;}template<typename any1,typename any2>std::pair<any1,any2>tpval(){return std::pair<any1,any2>(tpval<any1>(),tpval<any2>());}template<typename any>fastIO&read(any&t){return*this>>t;}fastIO&read(char*t){char c;for(c=get();!isgraph(c);c=get());for(;isgraph(c);c=get())*t=c,t++;*t=0;return*this;}template<typename any,typename...args>fastIO&read(any&t1,args&...t2){return(*this>>t1).read(t2...);}fastIO&operator<<(const char t){put(t);return*this;}fastIO&operator<<(const char*t){for(;*t;t++)put(*t);return*this;}fastIO&operator<<(const std::string&t){for(const char it:t)put(it);return*this;}template<typename any>typename std::enable_if<(std::is_signed<any>::value&&std::is_integral<any>::value&&!std::is_same<any,char>::value)||std::is_same<any,__int128_t>::value,fastIO>::type&operator<<(any t){if(!t){put(48);return*this;}int top=0;if(t<0)t=-t,put(45);while(t)sta[top++]=char(t%10+48),t/=10;while(top--)put(sta[top]);return*this;}template<typename any>typename std::enable_if<(std::is_unsigned<any>::value&&std::is_integral<any>::value&&!std::is_same<any,char>::value)||std::is_same<any,__uint128_t>::value,fastIO>::type&operator<<(any t){if(!t){put(48);return*this;}int top=0;while(t)sta[top++]=char(t%10+48),t/=10;while(top--)put(sta[top]);return*this;}template<typename any1,typename any2>fastIO&operator<<(const std::pair<any1,any2>&t){return*this<<t.first<<' '<<t.second;}template<typename any>fastIO&write(const any&t){return*this<<t;}template<typename any,typename...args>fastIO&write(const any&t1,const args&...t2){return(*this<<t1).write(t2...);}~fastIO(){fwrite(obuf,p3-obuf,1,stdout);}}fio;
long long T,n,N,M,flag,minn,A[200005],sum,Sum[65][45],cnt[65][45],val[65][45];
map<long long,pair<int,int> >Map;
priority_queue<int>E[65][45];
vector<pair<pair<int,int>,pair<int,int> > >ans; 
void dfs(int x,int y) { 
	if(!flag) return;
	if(x==0||y==0) {
		flag=0;
		return;
	}
	if(Sum[x][y]<val[x][y]) {
		flag=0;
		return;
	}
	if(cnt[x][y]) {
		cnt[x][y]--;
		return;
	}
	if(Sum[x-1][y]-Sum[x-1][y-1]>0) {
		dfs(x-1,y),dfs(x-1,y);
		if(flag==0) return;
		for(int i=y;i<=M;i++) Sum[x-1][i]-=val[x][y];
		if(E[x-1][y].empty()) {
			flag=0;
			return; 
		} 
		int t1=E[x-1][y].top(),t2;
		E[x-1][y].pop();
		if(E[x-1][y].empty()) {
			flag=0;
			return; 
		} 
		t2=E[x-1][y].top(),E[x-1][y].pop(),E[x][y].push(t2);
		ans.push_back({{2,t2},{t1,0}}); 
	}
	else if(Sum[x][y-1]-Sum[x-1][y-1]>0) {
		dfs(x,y-1),dfs(x,y-1),dfs(x,y-1);
		if(flag==0) return;
		for(int i=x;i<=N;i++) Sum[i][y-1]-=val[x][y];
		if(E[x][y-1].empty()) {
			flag=0;
			return; 
		} 
		int t1=E[x][y-1].top(),t2,t3;
		E[x][y-1].pop();
		if(E[x][y-1].empty()) {
			flag=0;
			return; 
		} 
		t2=E[x][y-1].top(),E[x][y-1].pop();
		if(E[x][y-1].empty()) {
			flag=0;
			return; 
		} 
		t3=E[x][y-1].top(),E[x][y-1].pop(),E[x][y].push(t3);
		ans.push_back({{3,t3},{t2,t1}}); 
	}
	else {
		dfs(x-1,y),dfs(x-1,y);
		if(flag==0) return;
		for(int i=y;i<=M;i++) Sum[x-1][i]-=val[x][y];
		if(E[x-1][y].empty()) {
			flag=0;
			return; 
		} 
		int t1=E[x-1][y].top(),t2;
		E[x-1][y].pop();
		if(E[x-1][y].empty()) {
			flag=0;
			return; 
		} 
		t2=E[x-1][y].top(),E[x-1][y].pop(),E[x][y].push(t2);
		ans.push_back({{2,t2},{t1,0}}); 
	}
}
int main() {
	fio>>T;
	XJX:while(T--) {
		fio>>n,minn=1e18,sum=0,Map.clear(),ans.clear();
		for(int i=1;i<=n;i++) fio>>A[i],minn=min(minn,A[i]),sum+=A[i];
		__int128 now=minn;
		for(int i=1;now<=sum;now*=2,i++) {
			__int128 Now=now;
			for(int j=1;Now<=sum;Now*=3,j++) Map[Now]={i,j},val[i][j]=Now;
		}
		if(!Map.count(sum)) {
			fio<<"No\n";
			goto XJX; 
		}
		N=Map[sum].first,M=Map[sum].second;
		for(int i=1;i<=n;i++) if(!Map.count(A[i])||Map[A[i]].first>N||Map[A[i]].second>M) {
			fio<<"No\n";
			goto XJX;
		}
		for(int i=0;i<=N;i++) for(int j=0;j<=M;j++) {
			cnt[i][j]=Sum[i][j]=0;
			while(!E[i][j].empty()) E[i][j].pop();
		}
		for(int i=1;i<=n;i++) Sum[Map[A[i]].first][Map[A[i]].second]+=A[i],cnt[Map[A[i]].first][Map[A[i]].second]++,E[Map[A[i]].first][Map[A[i]].second].push(i);
		for(int i=1;i<=N;i++) for(int j=1;j<=M;j++) Sum[i][j]+=Sum[i-1][j]+Sum[i][j-1]-Sum[i-1][j-1];
		flag=1,dfs(N,M);
		if(flag) {
			fio<<"Yes\n"<<ans.size()<<"\n";
			for(auto i:ans) {
				fio<<i.first.first<<" "<<i.first.second<<" "<<i.second.first<<" ";
				if(i.first.first==3) fio<<i.second.second<<" ";
				fio<<"\n";
			}
		}
		else fio<<"No\n";
	} 
	return 0;
}