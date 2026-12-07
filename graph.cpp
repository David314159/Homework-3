// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name:
// CruzID:
//
// Implement every function declared in graph.h. You may add your own helper
// functions, but mark them static. Do not use std::queue, std::deque, or
// std::priority_queue: use your own Queue from queue.h.
#include "graph.h"
#include "queue.h"

// ---------------------------------------------------------------------------
// Part 2: building the graph (Section 4)
// ---------------------------------------------------------------------------

int addActor(Graph& g, const std::string& name) {
    // check if the actor already exists

    auto itr = g.actorId.find(name);

    if (itr != g.actorId.end()){
        return itr->second;
    }

    // else assign the next free ID

    int id = g.actorName.size();

    g.actorName.push_back(name);

    g.actorId[name] = id;

    g.adj.push_back({});

    return id;
}

int findActor(const Graph& g, const std::string& name) {
    auto itr = g.actorId.find(name);

    if (itr == g.actorId.end()){
        return -1;
    }

    return itr->second;
}

void addMovie(Graph& g, const std::string& title, const std::vector<int>& cast) {
    // look next avaliable index

    int movie = g.movieTitle.size();

    g.movieTitle.push_back(title);

    for (int i = 0; i < cast.size(); i++){
        for (int j = 0; j < (int)cast.size(); j++){
            int a = cast[i];
            int b = cast[j];
            if (a == b) continue;
            g.adj[a].push_back({b, movie});
            g.adj[b].push_back({a, movie});
        }
    }
}

int costars(const Graph& g, int actor) {
    std::vector<bool> seen(g.actorName.size(), false);
    int count = 0;

    for (const Edge& e : g.adj[actor]){
        if(!seen[e.actor]){
            seen[e.actor] = true;
            count++;
        }
    }
    return count;
}

int common(const Graph& g, int a, int b) {
    std::vector<bool> isCostarOfA(g.actorName.size(), false);
    for (const Edge& e : g.adj[a]){
        isCostarOfA[e.actor] = true;
    }

    int count = 0;
    for (const Edge& e : g.adj[b]){
        if (isCostarOfA[e.actor]){
            count++;
            isCostarOfA[e.actor] = false;
        }
        
    }
    return count;
}

// ---------------------------------------------------------------------------
// Part 3: shortest paths (Section 5)
// ---------------------------------------------------------------------------

void bfs(const Graph& g, int source, int blocked, int maxDist,
         std::vector<int>& dist, std::vector<Edge>& parent) {
    int n = g.actorName.size();
    dist.assign(n, -1);
    parent.assign(n, Edge{-1, -1});
    // -1 not reached / no parent

    if (source == blocked) return; // cannot start from blocked actor

    Queue q;

    clearQueue(q);

    dist[source] = 0;
    enqueue(q, source);

    while (!isEmpty(q)){
        int u = dequeue(q);

        // reach limit
        if (maxDist != -1 && dist[u] == maxDist) continue;

        for (const Edge& e : g.adj[u]){
            int v = e.actor;
            if (v == blocked || dist[v] != -1) continue;

            dist[v] = dist[u] + 1;
            parent[v] = {u, e.movie};
            enqueue(q, v);
        }
    }
}

std::string formatPath(const Graph& g, int source, int target,
                       const std::vector<Edge>& parent) {
    if (source == target) {
        return g.actorName[source]; // base case
    }

    const Edge& p = parent[target];
    return formatPath(g, source, p.actor, parent)
         + " -(" + g.movieTitle[p.movie] + ")- "
         + g.actorName[target];
}

// ---------------------------------------------------------------------------
// Part 4: one BFS, different questions (Section 6)
// ---------------------------------------------------------------------------

int within(const Graph& g, int actor, int k) {
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, k, dist, parent);

    int count = 0;
    for (int d : dist){
        if (d >= 1){
            count++;
        }
    }
    return count;
}

int farthest(const Graph& g, int actor) {
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, k, dist, parent);
    
    int best = 0;
    for (int d : dist){
        if (d > best) {
            best = d;
        }
    }
}

int avoid(const Graph& g, int a, int b, int blocked) {
    if (a == blocked || b == blocked) return -1;

    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, blocked, -1, dist, parent);

    
    return dist[b];
}

// ---------------------------------------------------------------------------
// Part 5: new BFS techniques (Section 7)
// ---------------------------------------------------------------------------

int countShortestPaths(const Graph& g, int a, int b) {
    const long long MOD = 1000000007;
    int n = g.actorName.size();

    std::vector<int> dist(n, -1);
    std::vector<long long> ways(n, 0);
    std::vector<int> lastFrom(n, -1);

    Queue q;
    clearQueue(q);
    dist[a] = 0;
    ways[a] = 1;

    enqueue(q, a);

    while(!isEmpty(q)){
        int u = dequeue(q);
        for (const Edge& e : g.adj[u]){
                int v = e.actor;
                if (lastFrom[v] == u) continue;   // already handled this u→v pair
                lastFrom[v] = u;

                if (dist[v] == -1) {
                    // first time reaching v: shortest paths to v all go through u so far
                    dist[v] = dist[u] + 1;
                    ways[v] = ways[u];
                    enqueue(q, v);
                } else if (dist[v] == dist[u] + 1) {
                    // another shortest route into v: add u's paths
                    ways[v] = (ways[v] + ways[u]) % MOD;
                }
            }
        }
        return (int)ways[b];
    }

int meet(const Graph& g, int a, int b) {
    std::vector<int> distA, distB;
    std::vector<Edge> parentA, parentB;
    bfs(g, a, -1, -1, distA, parentA);
    bfs(g, b, -1, -1, distB, parentB);
    int shortest = distA[b];
    if (shortest == -1) return 0;   // no path at all

    int count = 0;
    for (int v = 0; v < (int)g.actorName.size(); v++) {
        if (distA[v] != -1 && distB[v] != -1 &&
            distA[v] + distB[v] == shortest) {
            count++;
        }
    }
    return count;

}
