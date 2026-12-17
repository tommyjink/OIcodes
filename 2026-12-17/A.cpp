#include<bits/stdc++.h>
#define int long long
#define endl "\n"
using namespace std;
const int N=2e6+10;
int n,k,suf[N],tag[N];
int ans[N];
string s;
void solve()
{
    cin>>n>>k>>s;
    s=" "+s;
    int mn=0,mx=0,sum=0;
    for(int i=1;i<=2*n;i++)
    {
        sum+=(s[i]=='0'?1:-1);
        tag[i]=0;
        mx=max(mx,sum);
        mn=min(mn,sum);
    }
    if(k<mx||k>n+mn)return void(cout<<"no"<<endl);
    suf[2*n+1]=0;
    for(int i=2*n;i>=1;i--)
        suf[i]=max(0ll,suf[i+1]+(s[i]=='0'?1:-1));
    stack<int> stk;
    sum=0;
    for(int i=1;i<=2*n&&k>mx;i++)
    {
        sum+=(s[i]=='0'?1:-1);
        if(s[i]=='1'&&!stk.empty()&&s[stk.top()]=='0')
        {
            tag[stk.top()]=1;
            tag[i]=1;
            ans[stk.top()]=0;
            ans[i]=1;
            k--;
            mx=max(0ll,sum+suf[i+1]);
            stk.pop();
        }
        else stk.push(i);
    }
    while(!stk.empty())stk.pop();
    for(int i=1;i<=2*n;i++)
    {
        if(tag[i])continue;
        if(s[i]=='0'&&!stk.empty()&&s[stk.top()]=='1')
        {
            tag[stk.top()]=1;
            tag[i]=1;
            ans[stk.top()]=0;
            ans[i]=1;
            stk.pop();
        }
        else stk.push(i);
    }
    for(int i=1;i<=2*n;i++)
    {
        if(tag[i])continue;
        if(s[i]=='0')ans[i]=0;
        else ans[i]=1;
    }
    cout<<"yes"<<endl;
    for(int i=1;i<=2*n;i++)
        if(ans[i])cout<<")";
        else cout<<"(";
    cout<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin>>t;
    while(t--)solve();
    return 0;
}