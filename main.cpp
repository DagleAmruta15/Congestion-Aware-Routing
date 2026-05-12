#include<iostream>
#include<vector>
#include<cmath>
#include<algorithm>
#include<climits>
#include<fstream>
#include<map>
#include<queue>
#include<random>
#include<ctime>
#include<set>
using namespace std;

class packet{
    public:
    int source,destination;
    int hops;
    int start_time,end_time;
    int packet_size;
    queue<int> routes;
    packet(int s,int d,int t,int p){
        this->source = s;
        this->destination = d;
        this->start_time = t;
        // this->packet_size = 50 + (rand()%100);
        this->packet_size = p;
    }
};

class edge{
    public:
    int source_router;
    int dest_router;
    double base_cost = 1;
    double cost=1;
    vector<packet> packets_in_flow;
    int bandwidth;
    queue<packet> q;
    int max_queue_size;
    int bandwidth_used = 0;
    int prev_queue_size=0;
    edge(){  
        source_router = -1;
        dest_router = -1;
        bandwidth = 0;
    }
    edge(int s,int d,int bandwidth,int max_queue_size){
        this->source_router = s;
        this->dest_router = d;
        this->bandwidth = bandwidth;
        this->max_queue_size = max_queue_size;
    }
};

class flow{
    public:
    int lambda;
    int number_of_packets;
    int packet_size;
    int source;
    int dst;
    flow(){
        this->source = -1;
        this->dst = -1;
    }
    flow(int src,int dst,int lambda){
        this->source = src;
        this->dst = dst;
        this->lambda = lambda;
    }
    bool operator<(const flow &other) const{
    if(source != other.source){
        return source < other.source;
    }
    return dst < other.dst;
}
};

vector<flow> uniform_poisson(set<pair<int,int>> &flows){
    // should be between 2 and 5
    vector<flow> ans;
    for(auto &flow_:flows){
        int u = flow_.first;
        int v = flow_.second;
        flow f = flow(u,v,2+(rand()%4));
        ans.push_back(f);
    }
    return ans;
}

vector<flow> real_poisson(set<pair<int,int>> &flows){
    // should be between 2 and 5
    vector<flow> ans;
    for(auto &flow_:flows){
        int u = flow_.first;
        int v = flow_.second;
        flow f;
        if(rand()%10 < 7) f=flow(u,v,2+(rand()%4));
        else f = flow(u,v,25+(rand()%15));
        ans.push_back(f);
    }
    return ans;
}

void dijkstra(int source,vector<vector<int>> &graph,vector<vector<edge>> &graph_edges,int n,vector<vector<int>> &next_hop) {
    vector<double> dist(n+1, INT_MAX);
    // vector<int> next_hop(n+1, -1);
    priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;
    dist[source] = 0;
    pq.push({0, source});
    next_hop[source][source] = source;
    while(!pq.empty()){
        auto a = pq.top();
        double currentdist = a.first;
        int node = a.second;
        pq.pop();
        if(currentdist > dist[node]) continue;
        for(int neigh : graph[node]){
            double weight = graph_edges[node][neigh].cost;
            if(dist[node] + weight < dist[neigh]){
                dist[neigh] = dist[node] + weight;
                pq.push({dist[neigh], neigh});
                if(node == source)
                    next_hop[source][neigh] = neigh;
                else
                    next_hop[source][neigh] = next_hop[source][node];
            }
        }
    } 
}

queue<int> path(int src,int dst,vector<vector<int>> &next_hop){
    queue<int> ans;
    while(src != dst){
        if(next_hop[src][dst] == 0){
            // no valid path
            while(!ans.empty()) ans.pop();
            return ans;
        }
        ans.push(next_hop[src][dst]);
        src = next_hop[src][dst];
    }
    return ans;
}

void solve(int t,vector<vector<int>> &graph,vector<vector<edge>> &graph_edges,map<pair<int,int>,pair<vector<int>,int>> &delay_packets_flow,vector<vector<int>> &next_hop,set<pair<int,int>> &edges,vector<flow> &topo_flows){
    for(auto &each_edge:edges){
        int u = each_edge.first;
        int v = each_edge.second;
        graph_edges[u][v].prev_queue_size = graph_edges[u][v].q.size();
        graph_edges[v][u].prev_queue_size = graph_edges[v][u].q.size();
    }
    for(int i=0;i<topo_flows.size();i++){
        int u = topo_flows[i].source;
        int v = topo_flows[i].dst;
        int num = topo_flows[i].number_of_packets;
        while(num){
            queue<int> complete_path = path(u,v,next_hop);
            packet pp = packet(u,v,t,topo_flows[i].packet_size);
            pp.routes = complete_path;
            pp.hops = 0;
            if(pp.routes.empty()){
                num--;
                continue;
            }
            int next_d = pp.routes.front();
            pp.routes.pop();
            if(graph_edges[u][next_d].q.size()<graph_edges[u][next_d].max_queue_size) graph_edges[u][next_d].q.push(pp);
            else delay_packets_flow[{u,v}].second++;
            num--;
        }
    }
    // for each time t collect all the packets which were there in flow in each edge and send random number of packets in each flow
    for(auto &each_edge : edges){
        int u = each_edge.first;
        int v = each_edge.second;
        // we have to do for both u->v and v->u
        // first for u->v
        for(auto &packet : graph_edges[u][v].packets_in_flow){
            if(packet.routes.empty()){
                delay_packets_flow[{packet.source,packet.destination}].first.push_back(t-packet.start_time);
                // we also have to delete the packet
                // cout << "\n";
                continue;
            } 
            int next_d = packet.routes.front();
            packet.routes.pop();
            packet.hops++;
            if(graph_edges[v][next_d].q.size()+1<=graph_edges[v][next_d].max_queue_size){
                graph_edges[v][next_d].q.push(packet);
            }
            else{
                delay_packets_flow[{packet.source,packet.destination}].second++;
            }
        }
        // now for v->u
        for(auto &packet : graph_edges[v][u].packets_in_flow){
            if(packet.routes.empty()){
                delay_packets_flow[{packet.source,packet.destination}].first.push_back(t-packet.start_time);
                continue;
            } 
            int next_d = packet.routes.front();
            packet.routes.pop();
            packet.hops++;
            if(graph_edges[u][next_d].q.size()+1<=graph_edges[u][next_d].max_queue_size){
                graph_edges[u][next_d].q.push(packet);
            }
            else{
                delay_packets_flow[{packet.source,packet.destination}].second++;
            }
        }
        // now clear the vector of packets_in_flow from both the edges
        graph_edges[u][v].packets_in_flow.clear();
        graph_edges[v][u].packets_in_flow.clear();
    }
    for(auto &each_edge : edges){
        int u = each_edge.first;
        int v = each_edge.second;
        // we have to do for both u->v and v->u
        // first for u->v
        int bandwidth_ = graph_edges[u][v].bandwidth;
        while(true){
            if(graph_edges[u][v].q.size()==0) break;
            packet p = graph_edges[u][v].q.front();
            if(p.packet_size <= bandwidth_){
                graph_edges[u][v].q.pop();
                graph_edges[u][v].packets_in_flow.push_back(p);
                bandwidth_ -= p.packet_size;
                // cout << "packet in flow in edge " << u << " " << v << "\n";
            }
            else break;
        }
        graph_edges[u][v].bandwidth_used = graph_edges[u][v].bandwidth - bandwidth_;
        // now for v->u
        bandwidth_ = graph_edges[v][u].bandwidth;
        while(true){
            if(graph_edges[v][u].q.size()==0) break;
            packet p = graph_edges[v][u].q.front();
            if(p.packet_size <= bandwidth_){
                graph_edges[v][u].q.pop();
                graph_edges[v][u].packets_in_flow.push_back(p);
                bandwidth_ -= p.packet_size;
                // cout << "packet in flow in edge " << v << " " << u << "\n";
            }
            else break;
        }
        graph_edges[v][u].bandwidth_used = graph_edges[v][u].bandwidth - bandwidth_;
    }
}


int main(){
    int time_ = 100;
    int n,m;
    cout << "Enter the number of routers that you want in the network : " << "\n";
    cin >> n;
    cout << "Enter the number of edges that you want in the network : " << "\n";
    cin >> m;
    set<pair<int,int>> edges;
    for(int i=2;i<=n;i++){
        int u = rand()%i;
        if(u==0) u=1;
        edges.insert({u,i});
    }
    // the above makes a tree
    while(edges.size()!=m){
        int u = (rand()%n)+1;
        int v = (rand()%n)+1;
        if(u<v) edges.insert({u,v});
    }
    vector<vector<int>> graph(n+1);
    vector<vector<edge>> static_graph_edges(n+1,vector<edge>(n+1));
    vector<vector<edge>> dynamic_graph_edges(n+1,vector<edge>(n+1));
    vector<vector<edge>> spike_graph_edges(n+1,vector<edge>(n+1));
    for(auto &edge_:edges){
        int u = edge_.first;
        int v = edge_.second;
        graph[u].push_back(v);
        graph[v].push_back(u);
        int b1 = 1000 + rand()%500;
        int b2 = 1000 + rand()%500;
        int q1 = 50 + rand()%25;
        int q2 = 50 + rand()%25;
        static_graph_edges[u][v] = edge(u,v,b1,q1);
        static_graph_edges[v][u] = edge(v,u,b2,q2);
        dynamic_graph_edges[u][v] = edge(u,v,b1,q1);
        dynamic_graph_edges[v][u] = edge(v,u,b2,q2);
        spike_graph_edges[u][v] = edge(u,v,b1,q1);
        spike_graph_edges[v][u] = edge(v,u,b2,q2);
    }
    cout << "Enter the number of flows that you want in the network : " << "\n";
    int f;
    cin >> f;
    set<pair<int,int>> flows;
    while(flows.size()!=f){
        int u = (rand()%n)+1;
        int v = (rand()%n)+1;
        if(u!=v) flows.insert({u,v});
    }
    cout << "Enter 1 for uniform poisson traffic or 2 for the real poisson traffic in the network" << "\n";
    int traffic;
    cin >> traffic;
    vector<flow> topo_flows;
    if(traffic==1) topo_flows = uniform_poisson(flows);
    else topo_flows = real_poisson(flows);
    default_random_engine generator(time(0));
    vector<poisson_distribution<int>> poisson_flows;
    for(int i=0;i<f;i++){
        poisson_flows.push_back(poisson_distribution<int>(topo_flows[i].lambda));
    }
    map<pair<int,int>,pair<vector<int>,int>> static_delay_packets_flow;
    map<pair<int,int>,pair<vector<int>,int>> dynamic_delay_packets_flow;
    map<pair<int,int>,pair<vector<int>,int>> spike_delay_packets_flow;
    vector<vector<int>> static_next_hop(n+1,vector<int>(n+1,0));
    vector<vector<int>> dynamic_next_hop(n+1,vector<int>(n+1,0));
    vector<vector<int>> spike_next_hop(n+1,vector<int>(n+1,0));
    for(int src = 1;src<=n;src++){
        dijkstra(src,graph,static_graph_edges,n,static_next_hop);
    }
    for(int src = 1;src<=n;src++){
        dijkstra(src,graph,dynamic_graph_edges,n,dynamic_next_hop);
    }
    for(int src = 1;src<=n;src++){
        dijkstra(src,graph,spike_graph_edges,n,spike_next_hop);
    }
    cout << "Enter 1 if you want the burst traffic otherwise enter 0" << "\n";
    int burst;
    cin >> burst;
    bool burst_traffic = false;
    if(burst==1) burst_traffic=true;
    int burst_time = time_/2;
    int end_burst_time = burst_time + 20;
    set<flow> burst_flows;
    while(burst_flows.size()!=4){
        burst_flows.insert(topo_flows[rand()%f]);
    }
    for(int t=1;t<=time_;t++){
        for(int i=0;i<f;i++){
            if(burst_traffic && t>=burst_time && t<=end_burst_time && burst_flows.find(topo_flows[i])!=burst_flows.end()){
                int packets = 5*topo_flows[i].lambda;
                topo_flows[i].number_of_packets = packets;
            }
            else{
                int packets = poisson_flows[i](generator);
                topo_flows[i].number_of_packets = packets;
            }
            topo_flows[i].packet_size = 50 + rand()%100;
        }
        // int packet_size = 50 + (rand()%100);
        // int number_of_packets = 10 + rand()%10;
        bool compute_dijkstra=false;
        // first recompute cost
        for(int u=1;u<=n;u++){
            for(int v:graph[u]){
                edge e = dynamic_graph_edges[u][v];
                double new_cost = e.base_cost + (double)e.q.size()/e.max_queue_size + (double)e.bandwidth_used/e.bandwidth;
                if(new_cost >= 1.5*e.cost) compute_dijkstra=true;
                dynamic_graph_edges[u][v].cost = new_cost;
                e = dynamic_graph_edges[v][u];
                new_cost = e.base_cost + (double)e.q.size()/e.max_queue_size + (double)e.bandwidth_used/e.bandwidth;
                if(new_cost>=1.5*e.cost)  compute_dijkstra=true;
                dynamic_graph_edges[v][u].cost = new_cost;
            }
        }
        // first recompute the dijkstra
        if(compute_dijkstra){
            for(int i=1;i<=n;i++){
                for(int j=1;j<=n;j++) dynamic_next_hop[i][j]=0;
            }
            for(int src = 1;src<=n;src++){
            dijkstra(src,graph,dynamic_graph_edges,n,dynamic_next_hop);
            }
        }
        compute_dijkstra = false;
        for(int u=1;u<=n;u++){
            for(int v:graph[u]){
                edge e = spike_graph_edges[u][v];
                double new_cost = e.base_cost + (double)e.q.size()/e.max_queue_size +(double)e.bandwidth_used/e.bandwidth;
                bool spike = false;
                double queue_jump = abs((int)e.q.size()-e.prev_queue_size)/(double)e.max_queue_size;
                if(queue_jump > 0.5) spike=true;
                if(spike) new_cost*=10;
                if(new_cost >= 2*e.cost){
                    compute_dijkstra=true;
                }
                spike_graph_edges[u][v].cost = 0.7*new_cost + 0.3*e.cost;
                e = spike_graph_edges[v][u];
                new_cost =  e.base_cost + (double)e.q.size()/e.max_queue_size + (double)e.bandwidth_used/e.bandwidth;
                spike = false;
                queue_jump = abs((int)e.q.size()-e.prev_queue_size)/(double)e.max_queue_size;
                if(queue_jump > 0.5) spike=true;
                // if(spike) new_cost*=10;
                if(new_cost >= 2*e.cost){
                    compute_dijkstra=true;
                }
                spike_graph_edges[v][u].cost = 0.7*new_cost + 0.3*e.cost;
            }
        }
        if(compute_dijkstra){
            for(int i=1;i<=n;i++){
                for(int j=1;j<=n;j++) spike_next_hop[i][j]=0;
            }
            for(int src = 1;src<=n;src++){
            dijkstra(src,graph,spike_graph_edges,n,spike_next_hop);
            }
        }
        solve(t,graph,static_graph_edges,static_delay_packets_flow,static_next_hop,edges,topo_flows);
        solve(t,graph,dynamic_graph_edges,dynamic_delay_packets_flow,dynamic_next_hop,edges,topo_flows);
        solve(t,graph,spike_graph_edges,spike_delay_packets_flow,spike_next_hop,edges,topo_flows);
    }
    ofstream file1("data1.txt");
    ofstream file2("data2.txt");
    auto it1 = static_delay_packets_flow.begin();
    auto it2 = dynamic_delay_packets_flow.begin();
    auto it3 = spike_delay_packets_flow.begin();
    vector<double> first;
    vector<double> second;
    vector<double> third;
    vector<double> fourth;
    vector<double> fifth;
    vector<double> sixth;
    while(it1 != static_delay_packets_flow.end() &&
        it2 != dynamic_delay_packets_flow.end() && it3!=spike_delay_packets_flow.end()){
        auto &p = *it1;
        auto &q = *it2;
        auto &r = *it3;
        // cout << p.first.first << "=>" << p.first.second << " ";
        int sum_delay = 0;
        for(int val : p.second.first) sum_delay += val;
        double d = (double)sum_delay / p.second.first.size();
        first.push_back(d);
        // cout << p.second.second;
        // cout << " ";
        sum_delay = 0;
        for(int val:q.second.first) sum_delay+=val;
        d= (double)sum_delay/q.second.first.size();
        second.push_back(d);
        // cout << q.second.second ;
        // cout << " ";
        sum_delay = 0;
        for(int val:r.second.first) sum_delay+=val;
        d =  (double)sum_delay/r.second.first.size();
        third.push_back(d);
        fourth.push_back(p.second.second);
        fifth.push_back(q.second.second);
        sixth.push_back(r.second.second);
        // cout << p.second.second << " ";
        // cout << q.second.second << " ";
        // cout << r.second.second ;
        // cout << "\n";
        it1++;
        it2++;
        it3++;
    } 
    for(auto &p:first) file1 << p << " ";
    file1 << "\n";
    for(auto &p:second) file1 << p << " ";
    file1 << "\n";
    for(auto &p:third) file1 << p << " ";
    file1 << "\n";
    file1.close();
    for(auto &p:fourth) file2 << p << " ";
    file2 << "\n";
    for(auto &p:fifth) file2 << p << " ";
    file2 << "\n";
    for(auto &p:sixth) file2 << p << " ";
    file2 << "\n";
    file2.close();
    cout << "Run delay.py to know the average delay of packets for each flow and run pkt_drop.py to know the number of packets dropped in each flow" << "\n";
    return 0;
}