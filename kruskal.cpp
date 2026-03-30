#include <raylib.h>
#include <vector>
#include <random>
#include <algorithm>
#include <numeric>
#include <memory>
#include <iostream>

// ─── Structs ────────────────────────────────────────────────

struct Location {
    bool leftWall = true;
    bool topWall  = true;
};

struct UnionFind {
    std::vector<int> parent;
    std::vector<int> rank;

    UnionFind(int n) : parent(n), rank(n, 0) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool connected(int a, int b) { return find(a) == find(b); }

    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return;
        if (rank[ra] < rank[rb]) std::swap(ra, rb);
        parent[rb] = ra;
        if (rank[ra] == rank[rb]) rank[ra]++;
    }
};

// ─── Maze ───────────────────────────────────────────────────

struct Maze {
    int width  = 0;
    int height = 0;
    std::vector<std::vector<Location>> grid;

   
    std::vector<std::tuple<int,int,int,int>> walls;
    std::unique_ptr<UnionFind> uf;
    std::mt19937 rng;

    Maze(int w = 0, int h = 0) : width(w), height(h),
        grid(h, std::vector<Location>(w)) {}

    Location& at(int x, int y) { return grid[y][x]; }
    const Location& at(int x, int y) const { return grid[y][x]; }

    bool hasLeftWall  (int x, int y) const { return grid[y][x].leftWall; }
    bool hasTopWall   (int x, int y) const { return grid[y][x].topWall; }
    bool hasRightWall (int x, int y) const { return x+1 < width  ? grid[y][x+1].leftWall : true; }
    bool hasBottomWall(int x, int y) const { return y+1 < height ? grid[y+1][x].topWall  : true; }

    void resize(int w, int h) {
        width = w; height = h;
        grid.assign(h, std::vector<Location>(w));
    }

    int cellIndex(int x, int y) const { return y * width + x; }

    void removeWall(int x1, int y1, int x2, int y2) {
        int dx = x2-x1, dy = y2-y1;
        if      (dx ==  1) at(x2,y2).leftWall = false;
        else if (dx == -1) at(x1,y1).leftWall = false;
        else if (dy ==  1) at(x2,y2).topWall  = false;
        else if (dy == -1) at(x1,y1).topWall  = false;
    }

    // ── Kruskal's ───────────────────────────────────────────

    void kruskal(unsigned int seed = std::random_device{}())
    {
        grid.assign(height, std::vector<Location>(width));
        walls.clear();
        rng = std::mt19937(seed);

        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (x+1 < width)  walls.push_back({x, y, x+1, y});
                if (y+1 < height) walls.push_back({x, y, x, y+1});
            }
        }

        // shuffle walls (pass rng as the last parameter for the algorithm)
    
        //create UnionFind

        // while there are still walls
        
            // get the 4 walls

            // if cells are not connected
                // remove the wall
                // unite locations in the UnionFind
       
        
        // Free memory
    }
};


// ─── Drawing ─────────────────────────────────────────────────

void drawWall(float x1, float y1, float x2, float y2, float thickness, Color color) {
    float w = (x2 == x1) ? thickness : x2 - x1;
    float h = (y2 == y1) ? thickness : y2 - y1;
    DrawRectangle((int)x1, (int)(y1 - (y2 == y1 ? thickness / 2.f : 0.f)), (int)w, (int)h, color);
}

void drawMaze(const Maze& maze, float cellSize, float thickness) {
    for (int y = 0; y < maze.height; y++) {
        for (int x = 0; x < maze.width; x++) {
            float left   = x * cellSize;
            float top    = y * cellSize;
            float right  = left + cellSize;
            float bottom = top  + cellSize;

            if (maze.hasTopWall(x, y))
                drawWall(left, top, right, top, thickness, WHITE);
            if (maze.hasLeftWall(x, y))
                drawWall(left, top, left, bottom, thickness, WHITE);
            if (maze.hasRightWall(x, y))
                drawWall(right, top, right, bottom, thickness, WHITE);
            if (maze.hasBottomWall(x, y))
                drawWall(left, bottom, right, bottom, thickness, WHITE);
        }
    }
}

// ─── Main ────────────────────────────────────────────────────

int main() {
    const int mazeW = 20, mazeH = 20;
    const float cellSize = 30.f;
    const float thickness = 2.f;
    const int screenW = mazeW * cellSize;
    const int screenH = mazeH * cellSize;

    InitWindow(screenW, screenH, "Maze");
    SetTargetFPS(60);

    Maze maze(mazeW, mazeH);
    maze.kruskal();
    while (!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(BLACK);
            drawMaze(maze, cellSize, thickness);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}