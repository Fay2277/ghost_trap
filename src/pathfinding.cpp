// ============================================================
// PATHFINDING.CPP : Breadth-first search
// BFS visits neighbouring cells one step at a time and finds the shortest route through unblocked edges.
// Comments explain what the code does without changing gameplay.
// ============================================================

#include "pathfinding.hpp"
#include <queue>
#include <algorithm>

// Use a queue to explore cells in distance order, then rebuild the route from the portal back to the ghost.
std::vector<Cell> Pathfinding::shortest_path(const Grid& grid,Cell start,Cell finish) {
 const int width=Parameters::columns;
 const int height=Parameters::rows;
 bool visited[Parameters::rows][Parameters::columns]={};
 Cell previous[Parameters::rows][Parameters::columns]={};
 std::queue<Cell> waiting;
 waiting.push(start);
 visited[start.y][start.x]=true;
 const int dx[4]={0,1,0,-1};
 const int dy[4]={-1,0,1,0};
 while(!waiting.empty()) {
  Cell current=waiting.front();waiting.pop();
  if(current.x==finish.x && current.y==finish.y) break;
  for(int direction=0;direction<4;direction++) {
   Cell next={current.x+dx[direction],current.y+dy[direction]};
   if(!grid.inside(next) || grid.blocked(current,next) || visited[next.y][next.x]) continue;
   visited[next.y][next.x]=true;
   previous[next.y][next.x]=current;
   waiting.push(next);
  }
 }
 if(!visited[finish.y][finish.x]) return {};
 std::vector<Cell> path;
 Cell current=finish;
 while(current.x!=start.x || current.y!=start.y) {
  path.push_back(current);
  current=previous[current.y][current.x];
 }
 path.push_back(start);
 std::reverse(path.begin(),path.end());
 return path;
}
