# 20. Graphs

[Contents](README.md) · Previous: [Quad trees](19-quad-trees.md)

**Source:** `geometry/graph/` (`Graph`, `Traversal`, `ShortestPath`, `SpanningTree`, `MaximumFlow`)

A graph is a set of **vertices** joined by **edges**: cities and roads, rooms and doors, tasks and what they depend on. Positions do not matter any more, only what is connected to what.

## Words

| Word | Meaning |
|---|---|
| directed | edges are one-way streets |
| weight | a number on an edge: length, cost, capacity |
| path | a way along edges |
| cycle | a path that returns to its start |
| connected | every vertex can reach every other |

## Two ways to store a graph

| | Adjacency list | Adjacency matrix |
|---|---|---|
| Stores | for each vertex, the edges that leave it | a table, vertex × vertex |
| Memory | O(V + E) | O(V²) |
| Is there an edge a → b? | look through the list of a | look in one cell |
| Good for | most graphs, as they have few edges | small or very dense graphs |

`Graph` uses lists. `ToAdjacencyMatrix()` gives you the table.

```cpp
Graph roads(8);                          // undirected, vertices 0 to 7
roads.AddEdge(0, 1, 4);                  // from, to, weight
Graph tasks(5, GraphType::Directed);
```

## Visiting everything

![Breadth first and depth first](images/20-traversal.png)

**Breadth first** uses a queue. It visits everything one step away, then two steps, and so on, like a wave in water. It finds the path with the fewest *edges*.

**Depth first** uses a stack. It follows one way to its end, then goes back to the last branch, like someone exploring a maze.

```cpp
const auto wave = BreadthFirstSearch(roads, 0);
wave.steps[7];       // 4 edges away from the start
const auto maze = DepthFirstSearch(roads);
```

Depth-first search records when each vertex is entered and left. For a directed graph, these times divide the edges into four kinds:

| Kind | Leads to |
|---|---|
| Tree | a vertex that was new |
| Back | a vertex we are still inside of, so there is a **cycle** |
| Forward | a vertex further down, reached before by another way |
| Cross | a part that was already finished |

### Topological sort

Put on socks before shoes. For tasks that depend on each other, `TopologicalSort` finds an order in which every edge leads forward. A depth-first search leaves a task only after everything that depends on it, so the order of leaving, reversed, is the answer. If there is a back edge, no order exists and the result is empty.

### Strongly connected components

In a directed graph, these are the groups whose members can all reach *each other*. See the left picture under "Maximum flow". `StronglyConnectedComponents` uses Kosaraju's algorithm: search once, turn all edges around, and search again in the reversed order of leaving.

## Shortest paths

![Shortest path and spanning tree](images/20-path-and-tree.png)

The left picture shows the shortest way from 0 to 7. The red numbers are the distances from 0. Three algorithms find them, and all three repeat one small step, called **relaxing** an edge:

```cpp
if (distance[from] + weight < distance[to]) {
    distance[to] = distance[from] + weight;      // this way is shorter
    parent[to] = from;
}
```

They differ only in the order:

| Function | Order | Time | Use it when |
|---|---|---|---|
| `Dijkstra` | always from the nearest vertex | O((V + E) log V) | no weight is negative |
| `BellmanFord` | all edges, up to V rounds | O(V · E) | weights may be negative |
| `ShortestPathsInDag` | topological order | O(V + E) | directed, without cycles |

```cpp
const ShortestPaths paths = Dijkstra(roads, 0);
paths.distance[7];      // 17
paths.PathTo(7);        // 0 2 1 3 4 5 7
```

**Why no negative weights in Dijkstra?** It decides that the nearest vertex is final. A negative edge later on could still make it cheaper, and that decision would be wrong. So the function throws `std::invalid_argument`.

**Negative cycles.** If going around in a circle makes the path cheaper, there is no shortest one. `BellmanFord` notices this and returns an empty `optional`.

## Minimum spanning tree

The right-hand picture above: which roads must be built so that everything is connected as cheaply as possible? The answer never contains a cycle, because you could leave out one of its edges.

**Kruskal** takes the edges from light to heavy and skips those that would close a cycle. To know that, it keeps groups of vertices that are already connected (**union-find**). If both ends are in the same group, the edge is not needed.

**Prim** starts at one vertex and always adds the lightest edge that leaves the tree.

Both are "greedy": they always take the cheapest option at the moment. Often that is a bad plan, but here it can be proved correct. If several trees are equally cheap they may choose different ones, but the total is the same.

A spanning tree is *not* a shortest-path tree. Compare the two pictures: the road 4–6 lies on a shortest way from 0 to 6, but not in the spanning tree.

## Maximum flow

![Components and flow](images/20-components-and-flow.png)

The right-hand picture shows pipes. "5/9" would mean: 5 litres flow, 9 would fit. How much can get from 0 to 5?

`MaximumFlow` repeats one step: find a way with room left, and send as much as the narrowest pipe allows.

The clever part is that it may also send flow **back** through a pipe that is in use, which undoes an earlier choice. The Edmonds-Karp version finds each way with a breadth-first search.

```cpp
const FlowResult result = MaximumFlow(pipes, 0, 5);
result.value;           // 14
result.flow;            // for each edge, how much is used
result.sourceSide;      // on which side of the cut each vertex lies
```

**Max-flow min-cut theorem.** Cut pipes until nothing can get through, and add up their capacities. The cheapest such cut is exactly as large as the largest flow: here 5 + 9 = 14. The full pipes at the dotted line are the bottleneck, so to transport more you have to widen one of those.

## Exercises

1. Which algorithm finds the way with the fewest changes of train?
2. A graph with 6 vertices is connected. How many edges does its spanning tree have?
3. How do graphs and the DCEL fit together? Which graph would you build to walk from one face to another?

<details><summary>Answers</summary>

1. Breadth-first search. Every change counts the same, so there are no weights.
2. 5. A tree with V vertices always has V − 1 edges.
3. Make one vertex per face, and an edge between two faces that share a side, which means `edge->incidentFace` and `edge->twin->incidentFace`. A shortest path in that graph is a way through the polygon.

</details>

[Contents](README.md) · Previous: [Quad trees](19-quad-trees.md)
