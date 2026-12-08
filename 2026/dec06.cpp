#include"lib.h"
std::ifstream fin;
std::string path="date.in";
std::map<int,std::set<int>>graph;
std::set<int>nodes;
std::map<int,std::map<int,int>>dist;
void lvl1(void);
void lvl2(void);
signed main(int argc,char**argv){
    if(argc>1){
        path=argv[1];
    }
    fin.open(path);
    std::string s;
    while(fin>>s){
        std::stringstream sin(s);
        int x,y;
        sin>>x;
        // std::cerr<<x<<std::endl;
        while(sin>>y){
            y=abs(y);
            // if(graph.size()<std::max(x,y)+1)graph.resize(std::max(x,y)+1);
            graph[x].insert(y);
            graph[y].insert(x);
            nodes.insert(x);
            nodes.insert(y);
            char c;
            sin>>c;
        }
    }
    fin.close();
    std::cout<<"Level 1: ";lvl1();
    std::cout<<"Level 2: ";lvl2();
    return 0;
}
void bfs(int start){
    std::queue<int>q;
    q.push(start);
    auto&d=dist[start];
    d[start]=1;
    while(!q.empty()){
        int i=q.front();
        q.pop();
        for(const auto&j:graph[i]){
            if(d[j])continue;
            d[j]=d[i]+1;
            q.push(j);
        }
    }
}
void lvl1(void){
    std::vector<int>corners;
    // corners are the 4 nodes that are only with degree 2
    for(const auto&i:nodes){
        if(graph[i].size()==2){
            corners.push_back(i);
        }else{
            bfs(i);
        }
    }
    // find the node that is at eq distance from the corners
    for(const auto&i:nodes){
        bool allgood=true;
        // std::cerr<<graph.size()-2<<" -- "<<i<<" --- "<<std::sqrt(dist.size()-2)-1<<": ";
        for(const auto&k:corners){
            if(dist[i][k]==0)allgood=false;
            // std::cerr<<dist[i][k]<<" ";
            allgood&=bool(dist[i][k]==dist[i][corners[0]]);
        }
        // std::cerr<<std::endl;
        if(allgood){
            std::cout<<i<<"\n";
            return;
        }
    }
}
std::map<int,std::pair<int,int>>coords;
bool check(const std::vector<int>&corners,int t1x,int t1y,int t2x,int t2y,int t3x,int t3y){
    int c0=corners[0];
    std::map<int,int>d0;
    {
        std::queue<int>q;
        q.push(c0);
        d0[c0]=1;
        while(!q.empty()){
            int i=q.front();
            q.pop();
            for(const auto&j:graph[i]){
                if(d0[j])continue;
                d0[j]=d0[i]+1;
                q.push(j);
            }
        }
    }
    int opp=-1,mx=-1;
    for(const auto&c:corners){
        if(c==c0)continue;
        if(d0[c]>mx){mx=d0[c];opp=c;}
    }
    std::vector<int>adj;
    for(const auto&c:corners){
        if(c==c0||c==opp)continue;
        adj.push_back(c);
    }
    int Nm1=(mx-1)/2;
    for(const auto&c1:adj){
        std::map<int,int>d1;
        {
            std::queue<int>q;
            q.push(c1);
            d1[c1]=1;
            while(!q.empty()){
                int i=q.front();
                q.pop();
                for(const auto&j:graph[i]){
                    if(d1[j])continue;
                    d1[j]=d1[i]+1;
                    q.push(j);
                }
            }
        }
        std::map<int,std::pair<int,int>>rel;
        bool ok=true;
        for(const auto&v:nodes){
            int D0=d0[v]-1;
            int D1=d1[v]-1;
            int num=D0+D1-Nm1;
            if(num%2!=0){ok=false;break;}
            int i=num/2;
            int j=D0-i;
            if(i<0||j<0||i>Nm1||j>Nm1){ok=false;break;}
            rel[v]={i,j};
        }
        if(!ok)continue;
        if(!rel.count(1)||!rel.count(2)||!rel.count(3))continue;
        int tx=t1x-rel[1].first;
        int ty=t1y-rel[1].second;
        coords.clear();
        for(const auto&v:nodes){
            coords[v]={rel[v].first+tx,rel[v].second+ty};
        }
        if(coords[2]==std::make_pair(t2x,t2y)&&coords[3]==std::make_pair(t3x,t3y)){
            return true;
        }
    }
    return false;
}
void lvl2(void){
    int target=2026;
    std::vector<int>corners;
    for(const auto&i:nodes){
        if(graph[i].size()==2){
            corners.push_back(i);
        }
    }
    for(int ci=0;ci<4;++ci){
        std::vector<int>c;
        c.push_back(corners[ci]);
        for(int k=0;k<4;++k)if(k!=ci)c.push_back(corners[k]);
        // example targets:
        // if(check(c, 11,20, 10,22, 12,20)){
        if(check(c, 47,30, 29,59, 56,35)){
            std::cout<<coords[target].first<<" "<<coords[target].second<<std::endl;
        }
    }
}
// void lvl2(void){
//     std::map<int,std::pair<int,int>>init;    
//     init[1]={11,20}; // {47,30};
//     init[2]={10,22}; // {29,59};
//     init[3]={12,20}; // {56,35};
//     int target=7; // 2026

//     // permute the 4 corners and then try to brute force it and check if coords of 1, 2 and 3 end up in here
//     std::vector<int>corners;
//     // corners are the 4 nodes that are only with degree 2
//     for(const auto&i:nodes){
//         if(graph[i].size()==2){
//             corners.push_back(i);
//         }
//     }
//     bool b[4];
//     b[0]=false,b[1]=false,b[2]=false,b[3]=false;
//     std::vector<std::pair<int,int>>crs={{0,0},{0,1},{1,0},{1,1}};
//     for(int i1=0;i1<4;++i1){
//         for(int i2=0;i2<4;++i2){
//             if(i2==i1)continue;
//             for(int i3=0;i3<4;++i3){
//                 if(i3==i2||i3==i1)continue;
//                 for(int i4=0;i4<4;++i4){
//                     if(i4==i3||i4==i2||i4==i1)continue;
//                     // std::cerr<<i1<<" "<<i2<<" "<<i3<<" "<<i4<<"\n";
//                     init[corners[0]]=crs[i1];
//                     init[corners[1]]=crs[i2];
//                     init[corners[2]]=crs[i3];
//                     init[corners[3]]=crs[i4];
//                     coords.clear();
//                     coords=init;
//                     if(check(corners)){
//                         std::cout<<coords[target].first<<" "<<coords[target].second<<std::endl;
//                     }
//                 }
//             }
//         }
//     }
// }