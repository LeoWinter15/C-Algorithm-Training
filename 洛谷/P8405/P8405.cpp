// Source: https://www.luogu.com.cn/article/1431f28h
#include <bits/stdc++.h>
using namespace std;
#define int long long

int cnt=0,n,m;
int d[200005],ans[200005];
vector<int>e[200005];
queue<int>q;

void topsort()
{
    for(int i=1;i<=n;i++)
    {
        if(d[i]==0)
        {
            q.push(i);
        }
    }
    while(q.size()!=0)
    {
        int t=q.front();
        q.pop();
        cnt++;
        ans[cnt]=t;
        for(int i=0;i<e[t].size();i++)
        {
            d[e[t][i]]--;
            if(d[e[t][i]]==0)
            {
                q.push(e[t][i]);
            }
        }
    }
}

signed main()
{
    cin>>n>>m;
    for(int i=1;i<=m;i++)
    {
        int u,v;
        cin>>u>>v;
        e[v].push_back(u);//注意此处存边是反图
        d[u]++;
    }
    topsort();
    if(cnt!=n)//构成环
    {
        cout<<-1;
        return 0;
    }
    cout<<n<<endl;
    for(int i=1;i<=cnt;i++)
    {
        cout<<ans[i]<<" "<<1<<endl;//所有都充正电荷
    }
	return 0;
}
