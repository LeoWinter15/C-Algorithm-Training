// Source: https://www.luogu.com.cn/article/l8n3c0b3
#include<bits/stdc++.h>
using namespace std;
int main()
{
    int t;
    cin >> t;
    for(int Stupid_Fusu = 1;Stupid_Fusu <= t;Stupid_Fusu++)//希望扶苏不要审核到这篇题解……
    {
        int n,m;
        cin >> n >> m;
        pair<int,int>a[114514],b[114514];
        for(int i = 0;i < n;i++)
        {
            int inp1,inp2;
            cin >> inp1 >> inp2;
            b[i].first = inp1;
            b[i].second = i + 1;
            if(inp2 == 0)
            {
                a[i].first = inp1 + 1;
                a[i].second = 0;
            }
            else
            {
                a[i].first = m - inp1 + 1;
                a[i].second = 1;
            }
        }
        sort(a,a + n);
        sort(b,b + n);
        deque<int>c;
        for(int i = 0;i < n;i++)
        {
            c.push_back(b[i].second);
        }
        cout << "Case #" << Stupid_Fusu << ":";
        for(int i = 0;i < n;i++)
        {
            if(i < n - 1 && a[i].first == a[i + 1].first)//特判两只蚂蚁一起掉下去
            {
                int out1,out2;
                if(!a[i].second)
                {
                    out1 = c.front();
                    c.pop_front();
                }
                else
                {
                    out1 = c.back();
                    c.pop_back();
                }
                if(!a[i + 1].second)
                {
                    out2 = c.front();
                    c.pop_front();
                }
                else
                {
                    out2 = c.back();
                    c.pop_back();
                }
                cout << " " << min(out1,out2) << " " << max(out1,out2);
                i++;
            }
            else if(!a[i].second)
            {
                cout << " " << c.front();
                c.pop_front();
            }
            else
            {
                cout << " " << c.back();
                c.pop_back();
            }
        }
        cout << "\n";
    }
    return 0;
}
