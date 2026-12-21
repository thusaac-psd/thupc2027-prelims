#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N=3e5+5;


vector<int> build(const string &s,int n)
{
	vector<int> ans;

	for(int i=1;i<n;)
	{
		int len=n-i+1;
		if(s[i]=='0')
			i++;
		else if(len==2)
		{
			ans.push_back(n);
			break;
		}
		else if(s[i+1]=='0')	//10
		{
			ans.push_back(i+1);
			ans.push_back(i+2);
			i+=2;
		}
		else if(len==4)			//1100 and 1111 tepan
		{
			ans.push_back(n);
			ans.push_back(i+1);
			if(s[n]=='0')
				ans.push_back(n);
			break;
		}
		else if(s[i+2]=='1')	//111
		{
			ans.push_back(i+1);
			i+=3;
		}
		else					//110
		{
			ans.push_back(i+1);
			ans.push_back(n);
			ans.push_back(n-1);
			i+=3;
		}
	}
	return ans;
}

void solve()
{
	int n;
	string s;
	cin>>n>>s;
	s=" "+s;

	vector<int> back;

	if(s[1]!=s[2]&&s[n-1]!=s[n])
	{
		int l=1;
		while(l+1<=n&&!(s[l]==s[l+1]&&s[l]==s[l+2]))
		{
			l++;
		}
		if(l+2>n)
		{
			cout<<-1<<"\n";
			return ;
		}

		int r=l+2;

		if(s[l]=='1')				//111 change to 000
			back.push_back(l+1);

		while(true)
		{
			while(l>1&&s[l-1]=='0')
				l--;
			while(r<n&&s[r+1]=='0')
				r++;

			if(l==1||r==n)
				break;
			
			if(l==2||s[l-2]=='1')		//left two 1 or only first
			{
				back.push_back(r-1);
				back.push_back(r);
				back.push_back(l-1);

				l=max(1LL,l-2);
				r++;
			}

			else if(r==n-1||s[r+2]=='1')	//right two 1 or only last
			{
				back.push_back(l+1);
				back.push_back(l);
				back.push_back(r+1);

				l--;
				r=min(r+2,n);
			}

			else							//l and r lonely 1
			{
				back.push_back(r-1);
				back.push_back(r);

				s[l]=='1';
				l++;
				r++;
			}
		}
		fill(s.begin()+l,s.begin()+r+1,'0');
	}

	bool motong=(s[n-1]!=s[n]);
	if(motong)
		reverse(s.begin()+1,s.end());
	
	vector<int> ans=build(s,n);

	if(motong)
	{
		for(int &x:ans)
			x=n-x+1;
	}

	for(int i=back.size()-1;i>=0;i--)
		ans.push_back(back[i]);


	cout<<ans.size()<<"\n";
	for(int x:ans)
		cout<<x<<" ";
	cout<<"\n";
}


signed main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int T;
	cin>>T;
	while(T--)
	{
		solve();
	}



	return 0;
}