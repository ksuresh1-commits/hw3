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
    auto it = g.actorId.find(name);
    if (it != g.actorId.end()) {
        return it->second;              // already present
    }
    int id = (int)g.actorName.size();   // next id: 0, 1, 2, ...
    g.actorName.push_back(name);
    g.actorId[name] = id;
    g.adj.push_back(std::vector<Edge>());
    return id;
}

int findActor(const Graph& g, const std::string& name) {
    auto it = g.actorId.find(name);
    return (it == g.actorId.end()) ? -1 : it->second;
}

void addMovie(Graph& g, const std::string& title, const std::vector<int>& cast) {
    int movie = (int)g.movieTitle.size();
    g.movieTitle.push_back(title);

    // Connect every pair of different actors in the cast
    for (size_t i = 0; i < cast.size(); i++) {
        for (size_t j = i + 1; j < cast.size(); j++) {
            int a = cast[i];
            int b = cast[j];
            if (a == b) continue;       // no edge from an actor to themselves
            g.adj[a].push_back(Edge{b, movie});
            g.adj[b].push_back(Edge{a, movie});
        }
    }
}

int costars(const Graph& g, int actor) {
    // Two actors who share several movies have several edges; count them once.
    // Small casts make each list short, so checking earlier entries would also
    // work, but a "seen" array keeps this O(degree) no matter what.
    std::vector<char> seen(g.adj.size(), 0);
    int count = 0;
    for (const Edge& e : g.adj[actor]) {
        if (!seen[e.actor]) {
            seen[e.actor] = 1;
            count++;
        }
    }
    return count;
}

int common(const Graph& g, int a, int b) {
    // Mark a's neighbors, then count b's different neighbors that are marked.
    std::vector<char> mark(g.adj.size(), 0);
    for (const Edge& e : g.adj[a]) {
        mark[e.actor] = 1;
    }

    int count = 0;
    for (const Edge& e : g.adj[b]) {
        int v = e.actor;
        if (mark[v] == 1 && v != a && v != b) {
            count++;
            mark[v] = 2;                // counted: don't count it again
        }
    }
    return count;
}

// ---------------------------------------------------------------------------
// Part 3: shortest paths (Section 5)
// ---------------------------------------------------------------------------

void bfs(const Graph& g, int source, int blocked, int maxDist,
         std::vector<int>& dist, std::vector<Edge>& parent) {
    int n = (int)g.adj.size();
    dist.assign(n, -1);                 // reset on every call
    parent.assign(n, Edge{-1, -1});

    Queue q;
    dist[source] = 0;
    enqueue(q, source);

    while (!isEmpty(q)) {
        int u = dequeue(q);
        if (maxDist != -1 && dist[u] >= maxDist) {
            continue;                   // don't expand actors at the limit
        }
        for (const Edge& e : g.adj[u]) {
            int v = e.actor;
            if (v == blocked || dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            parent[v] = Edge{u, e.movie};
            enqueue(q, v);
        }
    }
}

std::string formatPath(const Graph& g, int source, int target,
                       const std::vector<Edge>& parent) {
    if (target == source) {
        return g.actorName[source];
    }
    // Path to target's parent, then the last hop
    const Edge& p = parent[target];
    return formatPath(g, source, p.actor, parent) +
           " -(" + g.movieTitle[p.movie] + ")- " + g.actorName[target];
}

// ---------------------------------------------------------------------------
// Part 4: one BFS, different questions (Section 6)
// ---------------------------------------------------------------------------

int within(const Graph& g, int actor, int k) {
    if (k < 1) return 0;                // nobody is 1 to k hops away
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, k, dist, parent);

    int count = 0;
    for (int d : dist) {
        if (d >= 1 && d <= k) count++;
    }
    return count;
}

int farthest(const Graph& g, int actor) {
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, actor, -1, -1, dist, parent);

    int best = 0;
    for (int d : dist) {
        if (d > best) best = d;
    }
    return best;
}

int avoid(const Graph& g, int a, int b, int blocked) {
    if (blocked != -1 && (blocked == a || blocked == b)) return -1;
    std::vector<int> dist;
    std::vector<Edge> parent;
    bfs(g, a, blocked, -1, dist, parent);
    return dist[b];                     // -1 if not reached
}

// ---------------------------------------------------------------------------
// Part 5: new BFS techniques (Section 7)
// ---------------------------------------------------------------------------

static const long long MOD = 1000000007LL;

int countShortestPaths(const Graph& g, int a, int b) {
    if (a == b) return 1;

    int n = (int)g.adj.size();
    std::vector<int> dist(n, -1);
    std::vector<long long> ways(n, 0);
    std::vector<int> lastSeenFrom(n, -1);   // skips repeat edges u-v (several movies)

    Queue q;
    dist[a] = 0;
    ways[a] = 1;
    enqueue(q, a);

    while (!isEmpty(q)) {
        int u = dequeue(q);
        if (dist[b] != -1 && dist[u] >= dist[b]) {
            break;                          // everything left is too far to matter
        }
        for (const Edge& e : g.adj[u]) {
            int v = e.actor;
            if (lastSeenFrom[v] == u) continue;  // same neighbor again: count once
            lastSeenFrom[v] = u;

            if (dist[v] == -1) {            // first time v is discovered
                dist[v] = dist[u] + 1;
                enqueue(q, v);
            }
            if (dist[v] == dist[u] + 1) {   // u is on a shortest path to v
                ways[v] = (ways[v] + ways[u]) % MOD;
            }
        }
    }
    return (dist[b] == -1) ? 0 : (int)ways[b];
}

int meet(const Graph& g, int a, int b) {
    if (a == b) return 1;

    std::vector<int> distA, distB;
    std::vector<Edge> parent;
    bfs(g, a, -1, -1, distA, parent);
    if (distA[b] == -1) return 0;           // no path at all
    bfs(g, b, -1, -1, distB, parent);

    int total = distA[b];
    int count = 0;
    for (size_t v = 0; v < distA.size(); v++) {
        if (distA[v] != -1 && distB[v] != -1 && distA[v] + distB[v] == total) {
            count++;
        }
    }
    return count;
}