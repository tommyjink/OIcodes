#include<bits/stdc++.h>
#define int long long
#define endl "\n"
#define pii pair<int,int>
using namespace std;
const int N=1e5+10;
int n,k,b;
int deg[N];
vector<pii> ans;
void add(int x,int y)
{
    ans.push_back({x,y});
    deg[x]++,deg[y]++;
}
void solve()
{
    cin>>n>>k>>b;
    ans.clear();
    for(int i=1;i<=n;i++)
        deg[i]=0;
    if((k&1)||(b==n-2)||(k==0&&b>0))
    {
        cout<<"No"<<endl;
        return;
    }
    for(int i=1;i<=n-b-1;i++)
        add(i,i+1);
    if(n-b!=1)add(n-b,1);
    if(n-b!=3)for(int i=1;i<=(n-b)/2;i++)
    {
        int j=i+(n-b)/2;
        if(k>0)k-=2,add(i,j);
    }
    stack<int> q0,q1;
    for(int i=1;i<=n-b;i++)
    {
        if(deg[i]&1)q1.push(i);
        else q0.push(i);
    }
    for(int i=n-b+1;i<=n;i++)
    {
        if(k==0&&q1.empty()){cout<<"No"<<endl;return;}
        if(k==0||q0.empty())
        {
            int t=q1.top();q1.pop();
            add(t,i);
            q0.push(t),q1.push(i);
        }
        else
        {
            int t=q0.top();q0.pop();
            add(t,i);
            q1.push(t),q1.push(i);
            k-=2;
        }
    }
    if(k){cout<<"No"<<endl;return;}
    cout<<"Yes"<<endl;
    cout<<ans.size()<<endl;
    for(auto [x,y]:ans)
        cout<<x<<" "<<y<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}