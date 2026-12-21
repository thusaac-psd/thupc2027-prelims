// Author: YE Minghan
#include<bits/stdc++.h>
using namespace std;
#ifdef DEBUG
#include "E:/templates/debug.h"
#else
#define dbg(...) (void)0
#define here (void)0
#endif
using ll=long long;
using VI=vector<int>;
using PII=pair<int,int>;
#define endl '\n'
#define PB emplace_back
#define PPB pop_back
#define MP make_pair
#define ALL(Name) Name.begin(),Name.end()
#define GI greater<int>
#define fi first
#define se second

const int N=300003;
int n;
string S;

int main()
{
	ios::sync_with_stdio(false),cin.tie(nullptr);
	// freopen("1.in","r",stdin);
	// freopen("1.out","w",stdout);
	int _;cin>>_;while(_--)
{
	cin>>n>>S;
	// string T=S;
	// cerr<<S<<endl;

	int L,R;
	
	VI ops;
	
	if(S[0]==S[1])
	{
		if(S[0]=='1')
		{
			if(S[2]=='1')ops.PB(1),S[0]=S[1]=S[2]='0';
			else ops.PB(0),S[0]=S[1]='0';
		}
		L=0,R=1;
	}
	else if(S[n-2]==S[n-1])
	{
		if(S[n-1]=='1')
		{
			if(S[n-3]=='1')ops.PB(n-2),S[n-1]=S[n-2]=S[n-3]='0';
			else ops.PB(n-1),S[n-1]=S[n-2]='0';
		}
		L=n-2,R=n-1;
	}
	else
	{
		bool ok=0;
		for(int i=0;i<n-2;i++)
			if(S[i]==S[i+1]&&S[i+1]==S[i+2])
			{
				ok=1;
				if(S[i]=='1')ops.PB(i+1),S[i]=S[i+1]=S[i+2]='0';
				L=i,R=i+2;
				break;
			}
		if(!ok){cout<<"-1\n";continue;}
	}

	while(1)
	{
		while(L&&S[L-1]=='0')L--;
		while(R<n-1&&S[R+1]=='0')R++;
		if(!L&&R==n-1)break;

		int ls=L==0?0:L==1||S[L-2]=='0'?1:L==2||S[L-3]=='0'?2:3,
			rs=R==n-1?0:R==n-2||S[R+2]=='0'?1:R==n-3||S[R+3]=='0'?2:3;
		if(ls==3)ops.PB(L-2),S[L-1]=S[L-2]=S[L-3]='0';
		else if(rs==3)ops.PB(R+2),S[R+1]=S[R+2]=S[R+3]='0';
		else if(ls==0)
		{
			if(rs==1)ops.PB(R-1),ops.PB(R),S[R+1]='0';
			else if(R==1)ops.PB(0),ops.PB(2),ops.PB(0),S[2]=S[3]='0';
			else ops.PB(1),ops.PB(0),ops.PB(R+1),S[R+1]=S[R+2]='0';
		}
		else if(rs==0)
		{
			if(ls==1)ops.PB(L+1),ops.PB(L),S[L-1]='0';
			else if(L==n-2)ops.PB(n-1),ops.PB(n-3),ops.PB(n-1),S[n-3]=S[n-4]='0';
			else ops.PB(n-2),ops.PB(n-1),ops.PB(L-1),S[L-1]=S[L-2]='0';
		}
		else if(ls==1&&rs==1)
		{
			if(L>1)ops.PB(L+1),ops.PB(L),S[L-1]='0',S[R]='1',R--;
			else ops.PB(R-1),ops.PB(0),ops.PB(R),S[0]=S[R+1]='0';
		}
		else if(ls==2&&rs==1)ops.PB(R-1),ops.PB(L-1),ops.PB(R),S[L-1]=S[L-2]=S[R+1]='0';
		else if(ls==1&&rs==2)ops.PB(L+1),ops.PB(R+1),ops.PB(L),S[L-1]=S[R+2]=S[R+1]='0';
		else ops.PB(L+1),ops.PB(R+1),ops.PB(L),S[L-1]=S[R+1]=S[R+2]='0';
	}
	// assert(ops.size()<n);
	// if(ops.size()>=n)cerr<<T<<" "<<ops.size()<<endl;
	reverse(ALL(ops));
	cout<<ops.size()<<endl;
	for(int i:ops)cout<<i+1<<" "; cout<<endl;
}

	return 0;
}
