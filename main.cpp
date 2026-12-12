#include <fstream>
#include <iostream>
#include <vector>
#include <limits>
#include <queue>
#include <utility>
#include <algorithm>
using namespace std;

#define INF 2147483647 //set to highest int value

class City{
    public:
    vector<pair<int, int>> neighbors;

    //defualt constructor
    City(){}

    void addNeighbor(int dest, int dist) {
        neighbors.push_back({dest, dist});
    }
};

void Dijkstra(int start, int target, const vector<City>& city_list){
    int list_size = city_list.size();

    vector<int> dist(list_size, INF); //keeps shortest distance initialized to max
    vector<int> parent(list_size, -1);

    //use min heap to always get best next value or shortest distance
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[start] = 0;
    pq.push({0, start}); //distance from start, city number

    while(!pq.empty())
    {
        int current_dist = pq.top().first; //gets first shortest destination from start
        int u = pq.top().second;
        pq.pop();

        if(current_dist > dist[u]){ //when emptying the queue after best path is found 
            continue;
        }

        if(u == target){ //found target
            break;
        }

        for(const auto& edge : city_list[u].neighbors){ //checks through neighbors and adds them to pq
            int v = edge.first;
            int weight = edge.second;

            if(dist[u] + weight < dist[v]){ //keeps track of path and weight along it
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    //print the best path we found if there is one
    if(dist[target] == INF)//not found
    {
        cout << "not path exists from start to target " << start <<  " - " << target << endl;
        return;
    }

    vector<int> path;
    for(int curr = target; curr != -1; curr = parent[curr]) //goes until it reaches the start
    {

        path.push_back(curr);
    }
    reverse(path.begin(), path.end()); //rebuild the path using the parent
    
    cout << "shortest path from " << start << " to " << target << endl;
    cout << "path: ";
    for(int i = 0 ; i < path.size(); i++)
    {
        cout << path[i] << (i + 1 < path.size() ? " -> ": "\n");    
    }
    int total_Distance = dist[target]; //holds the total shortest value need to reach this spot

    cout << "total distance: " << total_Distance << endl;
    return;
}

int main(int argc, char* argv[]){
    if(argc != 2){
        cout << "too many or too little arguments provided" << endl;
        return 1;
    }

    ifstream input(argv[1]);

    if(!input.is_open()){
        cout << "file did not open correctly" << endl;
        return 1;
    }

    int cities;
    input >> cities; //puts value into cities

    cout << cities << endl;

    int source, destination, dist;
    vector<City> city_list(cities);

    while(input >> source >> destination >> dist){ //set up paths
        // City place(destination, dist, cities);
        // city_list[source] = place;

        city_list[source].addNeighbor(destination, dist); //enter it both ways
        city_list[destination].addNeighbor(source, dist);
    }

    for(int i = 0; i < cities; i++) //goes through and prints all connections
    {
        for(const auto& edge : city_list[i].neighbors)
        {
            cout << i << " to " << edge.first << " takes " << edge.second << endl;
        }
    }

    int start, end;
    cout << "enter your start destination and then target" << endl; 
    cin >> start >> end;
    Dijkstra(start, end, city_list);
    return 0;
}