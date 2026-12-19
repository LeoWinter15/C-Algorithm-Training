// Source: https://www.luogu.com.cn/article/sr4ajdfb
#include<cstdio>
#include<algorithm>
#include<vector>
#include<utility>
int n,m,fa[1000005],d[1000005],p[1000005],cnt,t[1000005],w,u,v,p2[1000005][22];
bool used[1000005];
std::pair<int,std::pair<int,int>>edge[1000005];
std::vector<int>G[1000005],CH[1000005];
int qup(int x){//if(x>1&&x<9)printf(":%d,%d\n",x,p[x]);
    if(p[x]-x)p[x]=qup(p[x]);
    return p[x];
}
void dfs1(int now=1,int fa=0){//printf("->%d %d\n",now,fa);
    ::fa[now]=fa,d[now]=d[fa]+1;
    for(int i:G[now])if(i-fa)dfs1(i,now);
}
void LINK(int x,int y,int w){//printf("(%d %d)",x,y);fflush(stdout);
    x=qup(x),y=qup(y);//printf("(%d %d)",x,y);fflush(stdout);
    if(x==y)return;
    cnt++,p[x]=p[y]=p[cnt]=cnt,p2[x][0]=p2[y][0]=cnt,t[cnt]=w,CH[cnt].push_back(x),CH[cnt].push_back(y);
}
void link(int a,int b,int vv,int ww){//printf("%d %d\n",a,b);
    if(d[a]<d[b])a^=b^=a^=b;
    while(d[a]>d[b])LINK(a,vv,ww),a=fa[a];
    while(a-b)LINK(a,vv,ww),LINK(b,vv,ww),a=fa[a],b=fa[b];
    LINK(a,vv,ww);//printf("%d %d\n",a,b);
}
void dfs2(int now){//printf("%d %d\n",now,p2[now][0]);
    d[now]=d[p2[now][0]]+1;
    for(int i=1;i<22;i++)p2[now][i]=p2[p2[now][i-1]][i-1];
    for(int i:CH[now])dfs2(i);
}
int lca(int x,int y){
    if(d[x]<d[y])x^=y^=x^=y;
    for(int i=21;~i;i--)if(d[p2[x][i]]>=d[y])x=p2[x][i];
    if(x==y)return x;
    for(int i=21;~i;i--)if(p2[x][i]-p2[y][i])x=p2[x][i],y=p2[y][i];
    return p2[x][0];
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=m;i++){
        scanf("%d%d%d",&u,&v,&w);
        edge[i]={w,{u,v}};
    }
    std::sort(edge+1,edge+m+1);
    for(int i=1;i<=n;i++)p[i]=i;
    for(int i=1;i<=m;i++){
        int u=edge[i].second.first,v=edge[i].second.second;
        int uu=qup(u),vv=qup(v);
        if(uu-vv)p[uu]=vv,G[u].push_back(v),G[v].push_back(u),used[i]=1;//,printf("-<%d\n",i);
    }
    dfs1();
    for(int i=1;i<=n;i++)p[i]=i;cnt=n;
    for(int i=1;i<=m;i++)if(!used[i]){
        int u=edge[i].second.first,v=edge[i].second.second;
        int uu=qup(u),vv=qup(v);
        if(uu-vv)link(u,v,vv,edge[i].first);
    }//return 0;
    scanf("%d",&m);
    for(int i=1;i<=cnt;i++)if(!p2[i][0])dfs2(i);
    while(m--){
        scanf("%d%d",&u,&v);
        if(qup(u)-qup(v)){puts("-1");continue;}
        printf("%d\n",t[lca(u,v)]);
    }
}
