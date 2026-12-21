#include <bits/stdc++.h>
using namespace std;

#define int long long

const int N=2e5+5;
const int M=65;

vector<int> vec[M][M];
vector<vector<int> > ans;
int a[N], b[N], cnt2[N], cnt3[N], cnt[M][M], seq[10];
bool need[M][M];

int pop_back(int i,int j,int k)
{
	for(int p=1;p<=k;p++)
	{
		seq[p]=vec[i][j].back();
		vec[i][j].pop_back();
	}

	sort(seq+1,seq+k+1);

	vector<int> vec;
	for(int i=1;i<=k;i++)
		vec.push_back(seq[i]);
	ans.push_back(vec);
	return vec[0];
}

void work(int test)
{
	memset(cnt,0,sizeof(cnt));
	memset(need,0,sizeof(need));
	ans.clear();
	for(int i=0;i<=60;i++)
		for(int j=0;j<=40;j++)
			vec[i][j].clear();

	int n;
	scanf("%lld",&n);
	for(int i=1;i<=n;i++)
	{
		scanf("%lld",&a[i]);
		b[i]=a[i], cnt2[i]=cnt3[i]=0;
		while(b[i] && b[i]%2==0)
			b[i] /= 2, cnt2[i]++;

		while(b[i] && b[i]%3==0)
			b[i] /= 3, cnt3[i]++;

		cnt[cnt2[i]][cnt3[i]]++;
		vec[cnt2[i]][cnt3[i]].push_back(i);
	}

	for(int i=1;i<=n;i++)
		if(b[i]!=b[1])
		{
			printf("No\n");
			return;
		}

	long long sum=0;
	for(int i=1;i<=n;i++)
		sum += a[i]/b[i];

	int Cnt2=0, Cnt3=0;
	while(sum%2==0)
		Cnt2++, sum /= 2;

	while(sum%3==0)
		Cnt3++, sum /= 3;

	if(sum!=1)
	{
		printf("No\n");
		return;
	}

	for(int i=1;i<=n;i++)
		if(cnt2[i]>Cnt2 || cnt3[i]>Cnt3)
		{
			printf("No\n");
			return;
		}

	for(int i=0;i<Cnt2;i++) //2
	{
		for(int j=39;j>=0;j--) //3
		{
			if(i==1)
				printf("%lld ",(int)vec[i][j].size());

			if(cnt[i][j]>0)
			{
				int k=cnt[i][j]/2;
				for(int p=1;p<=k;p++)
				{
					if(vec[i][j].size()<2)
						assert(0);
					vec[i+1][j].push_back(pop_back(i,j,2));
				}

				cnt[i+1][j] += cnt[i][j]/2, cnt[i][j] %= 2;
				if(cnt[i][j])
				{
					need[i][j]=true;
					if(j==0)
					{
						printf("No\n");
						return;
					}
					cnt[i][j-1] -= 3, cnt[i+1][j]++;
				}
			}
			else if(cnt[i][j]<0)
			{
				if(j==0)
				{
					printf("No\n");
					return;
				}
				cnt[i][j-1] += 3*cnt[i][j];
			}
		}

		for(int j=0;j<=39;j++)
		{
			if(need[i][j])
				vec[i+1][j].push_back(pop_back(i,j,2));

			while(vec[i][j].size())
				vec[i][j+1].push_back(pop_back(i,j,3));
		}
	}

	for(int j=0;j<Cnt3;j++)
	{
		while(vec[Cnt2][j].size())
		{
			if(vec[Cnt2][j].size()<3)
			{
				printf("No\n");
				return;
			}
			vec[Cnt2][j+1].push_back(pop_back(Cnt2,j,3));
		}
	}

	if(!vec[Cnt2][Cnt3].size())
	{
		printf("No\n");
		return;
	}

	printf("Yes\n");
	printf("%lld\n",(int)ans.size());
	for(auto x:ans)
	{
		printf("%lld",(int)x.size());
		for(auto y:x)
			printf(" %lld",y);
		printf("\n");
	}
}

signed main()
{
	int T;
	cin >> T;
	for(int i=1;i<=T;i++)
		work(i);
	return 0;
}