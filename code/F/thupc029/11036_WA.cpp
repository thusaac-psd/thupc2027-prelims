#include<bits/stdc++.h>
using namespace std;
#define int long long
map<__int128,pair<int,int> >mp;
long long gcd(long long x,long long y){return y?gcd(y,x%y):x;}
__int128 M=(__int128)LONG_LONG_MAX*200000;
__int128 x[50][80],val[50][80];
long long a[200005];
vector<int>vec[50][80];
struct jgt{int x,y,to;__int128 num;};
struct jgt2{int x,y,z,op;};
/*void print(__int128 x)
{
	if(x==0) return;
	print(x/10);
	printf("%d",(int)(x%10));
}*/
signed main()
{
	int tim;cin>>tim;x[0][0]=1;
	for(int i=0;i<50;i++)
	{
		for(int j=0;j<80;j++)
		if(i!=0) x[i][j]=(x[i-1][j]*3>=M?M:x[i-1][j]*3);
		else if(j!=0) x[i][j]=(x[i][j-1]*2>=M?M:x[i][j-1]*2);
	}
	// print(x[49][79]);puts("");
	for(int i=0;i<50;i++) for(int j=0;j<80;j++)
	if(x[i][j]!=M) mp[x[i][j]]=make_pair(i,j);
	while(tim--)
	{
		int n,flg=1;scanf("%lld",&n);
		long long g=0;__int128 sum=0;
		for(int i=1;i<=n;i++)
		scanf("%lld",&a[i]),g=gcd(a[i],g),sum+=a[i];
		for(int i=0;i<50;i++)
		for(int j=0;j<80;j++)
		val[i][j]=0,vec[i][j].clear();
		sum/=g;vector<jgt>ans;
		if(!mp.count(sum)) {puts("No");continue;}
		int xx=mp[sum].first,yy=mp[sum].second;
		for(int i=1;i<=n;i++)
		{
			a[i]/=g;
			if(!mp.count(a[i])) {flg=0;break;}
			int x=mp[a[i]].first,y=mp[a[i]].second;
			if(x>xx||y>yy) flg=0;
			vec[x][y].push_back(i);
			val[x][y]++;
		}
		if(!flg) {puts("No");continue;}
		val[xx][yy]--;
		// cout<<xx<<" "<<yy<<endl;
		// puts("SSLSL");
		for(int i=xx;i>=0;i--)
		{
			__int128 sum=0;
			for(int j=0;j<yy;j++)
			sum+=val[i][j]*x[i][j];
			for(int k=yy;k>=0;k--)
			{
				__int128 num=sum/x[i][k]+(sum%x[i][k]!=0);
				if(sum<=0) num=0;
				if(k) sum-=val[i][k-1]*x[i][k-1];
				// cout<<i<<" "<<k<<"has"<<(int)val[i][k]<<"want"<<(int)num<<endl;
				if(num>-val[i][k]) {flg=0;break;}
				val[i][k]+=num;
				if(i==0&&val[i][k]!=0) {flg=0;break;}
				if(val[i][k]) ans.push_back((jgt){i-1,k,1,-val[i][k]}),val[i-1][k]+=val[i][k]*3;
				if(num) ans.push_back((jgt){i,k-1,0,num}),val[i][k-1]-=num*2;
				// if(num) cout<<i<<" "<<k-1<<":"<<(int)num*2<<endl;
				val[i][k]=0;
			}
			if(flg==0) break;
		}
		if(!flg){puts("No");continue;}
		vector<jgt2>fans;puts("Yes");
		for(int i=ans.size()-1;i>=0;i--)
		{
			int x=ans[i].x,y=ans[i].y;
			// cout<<x<<" "<<y<<endl;
			if(ans[i].to==0)
			{
				while(ans[i].num--){
				int aa=vec[x][y].back();vec[x][y].pop_back();
				int bb=vec[x][y].back();vec[x][y].pop_back();
				fans.push_back((jgt2){aa,bb,0,2});
				vec[x][y+1].push_back(min(aa,bb));}
			}
			else
			{
				while(ans[i].num--){
				int aa=vec[x][y].back();vec[x][y].pop_back();
				int bb=vec[x][y].back();vec[x][y].pop_back();
				int cc=vec[x][y].back();vec[x][y].pop_back();
				fans.push_back((jgt2){aa,bb,cc,3});
				vec[x+1][y].push_back(min(min(aa,bb),cc));}
			}
		}
		printf("%lld\n",fans.size());
		for(int i=0;i<fans.size();i++)
		if(fans[i].op==2) printf("2 %lld %lld\n",fans[i].x,fans[i].y);
		else printf("3 %lld %lld %lld\n",fans[i].x,fans[i].y,fans[i].z);
	}
	return 0;
}