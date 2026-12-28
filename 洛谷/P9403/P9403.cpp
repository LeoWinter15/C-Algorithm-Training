// Source: https://www.luogu.com.cn/article/sj64f5wj
#include <bits/stdc++.h>
using namespace std;
int a[500005],b[500005];
long long f[500005],len[500005];
vector <long long> v[500005];
int main()
{
	int n;
	long long d;
	scanf("%d%lld",&n,&d);
	for(int i=1;i<=n;i++)
	{
		scanf("%d",&a[i]);
		for(int j=1;j<=a[i];j++)
		{
			long long x;
			scanf("%lld",&x);
			v[i].push_back(x);
		}
	}
	for(int r=2;r<=n;r++)
	{
		int res=0,i=0,j=0,cnt=0,k;
		long long las=0;
		while(i<a[r-1]||j<a[r])
		{
			if(i==a[r-1]||j!=a[r]&&v[r][j]<v[r-1][i])
			{
				j++;
				if(v[r][j-1]!=las)
				{
					len[++cnt]=v[r][j-1]-las;
					b[cnt]=res;
				}
				res--;
				las=v[r][j-1];
			}
			else
			{
				i++;
				if(v[r-1][i-1]!=las)
				{
					len[++cnt]=v[r-1][i-1]-las;
					b[cnt]=res;
				}
				res++;
				las=v[r-1][i-1];
			}
		}
		len[++cnt]=d-las;
		b[cnt]=res;
		for(int i=1;i<=cnt+1;i++)
			f[b[i]+a[r]]+=len[i];
		long long sum=0,ans=0;
		for(int i=0;i<=a[r-1]+a[r];i++)
		{
			sum+=f[i];
			if(2*sum>=d)
			{
				k=i;
				break;
			}
		}
		for(int i=1;i<=cnt+1;i++)
			ans+=len[i]*abs(b[i]+a[r]-k);
		printf("%lld\n",ans);
		for(int i=1;i<=cnt+1;i++)
			b[i]=len[i]=0;
		for(int i=0;i<=a[r-1]+a[r];i++)
			f[i]=0;
	}
	return 0;
}
