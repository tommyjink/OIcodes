#include<bits/stdc++.h>
#define int long long
#define endl "\n"
#define pii pair<int,int>
using namespace std;
const int N=2e5+10;
int n,m,w[N],now;
int deg[N],ans;
map<int,int> f[N];
set<int> s[N];
void add(int x,int y)
{
    s[x].insert(y);
    s[y].insert(x);
    deg[x]++,deg[y]++;
    now++;
}
void del(int x,int y)
{
    s[x].erase(y);
    s[y].erase(x);
    deg[x]--,deg[y]--;
    now--;
}
void solve()
{
    cin>>n>>m;
    now=ans=0;
    for(int i=1;i<=n;i++)
        deg[i]=0,s[i].clear(),f[i].clear();
    for(int i=1;i<=n;i++)
        cin>>w[i];
    for(int i=1;i<=m;i++)
    {
        int x,y;
        cin>>x>>y;
        add(x,y);
    }
    queue<int> q;
    for(int i=2;i<=n-1;i++)
        if(deg[i]==2)q.push(i);
    while(!q.empty())
    {
        int u=q.front();q.pop();
        if(u==1||u==n||deg[u]!=2)continue;
        int x=*s[u].begin();del(u,x);
        int y=*s[u].begin();del(u,y);
        int A=f[x][u],B=f[u][y];
        ans+=A*w[y]+w[x]*B+A*B+(1-s[x].count(y))*w[x]*w[y];
        if(s[x].count(y)){f[x][y]=f[y][x]=0;}
        else add(x,y),f[x][y]=f[y][x]=A+B+w[u];
        if(deg[x]==2)q.push(x);
        if(deg[y]==2)q.push(y);
    }
    if(now==1)cout<<ans<<endl;
    else cout<<"bad"<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}