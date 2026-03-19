/**
 * SANDPILE - Self-Organized Criticality Simulator
 * 
 * 一粒沙子的蝴蝶效应
 * 
 * The Bak-Tang-Wiesenfeld sandpile model demonstrates how
 * a single grain can trigger avalanches of any size.
 * This is self-organized criticality - the edge of chaos.
 * 
 * Philosophy:
 * - Order and chaos coexist at the critical point
 * - One grain → infinite possibilities
 * - Power law: small events common, large events rare but inevitable
 * 
 * Build: g++ -O2 -std=c++17 sandpile.cpp -o sandpile
 * Run: ./sandpile [grains] [size]
 */

#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <map>
#include <algorithm>

class Sandpile {
    int size;
    std::vector<std::vector<int>> grid;
    std::mt19937 rng;
    
public:
    std::map<int, int> avalanche_sizes;  // size -> count
    
    Sandpile(int n) : size(n), grid(n, std::vector<int>(n, 0)) {
        std::random_device rd;
        rng.seed(rd());
    }
    
    // Drop a grain at random position
    void dropGrain() {
        std::uniform_int_distribution<int> dist(0, size - 1);
        grid[dist(rng)][dist(rng)]++;
    }
    
    // Drop grain at center
    void dropAtCenter() {
        grid[size/2][size/2]++;
    }
    
    // Topple and return avalanche size
    int topple() {
        int avalanche = 0;
        bool changed = true;
        
        while (changed) {
            changed = false;
            for (int i = 0; i < size; i++) {
                for (int j = 0; j < size; j++) {
                    if (grid[i][j] >= 4) {
                        avalanche++;
                        grid[i][j] -= 4;
                        if (i > 0) grid[i-1][j]++;
                        if (i < size-1) grid[i+1][j]++;
                        if (j > 0) grid[i][j-1]++;
                        if (j < size-1) grid[i][j+1]++;
                        changed = true;
                    }
                }
            }
        }
        
        if (avalanche > 0) {
            avalanche_sizes[avalanche]++;
        }
        return avalanche;
    }
    
    // Add grain and topple
    int addGrain(bool center = false) {
        if (center) dropAtCenter();
        else dropGrain();
        return topple();
    }
    
    // Print grid
    void print() const {
        std::cout << "\033[H\033[J";  // Clear screen
        std::cout << "╔";
        for (int j = 0; j < size; j++) std::cout << "══";
        std::cout << "╗\n";
        
        for (const auto& row : grid) {
            std::cout << "║";
            for (int val : row) {
                const char* colors[] = {
                    "\033[90m",  // 0: dark gray
                    "\033[93m",  // 1: yellow
                    "\033[91m",  // 2: red
                    "\033[95m",  // 3: magenta
                };
                std::cout << colors[std::min(val, 3)] << "██\033[0m";
            }
            std::cout << "║\n";
        }
        
        std::cout << "╚";
        for (int j = 0; j < size; j++) std::cout << "══";
        std::cout << "╝\n";
    }
    
    // Get statistics
    void stats() const {
        int total = 0;
        int max_size = 0;
        for (const auto& [size, count] : avalanche_sizes) {
            total += size * count;
            max_size = std::max(max_size, size);
        }
        
        std::cout << "\n📊 Avalanche Statistics:\n";
        std::cout << "   Total grains toppled: " << total << "\n";
        std::cout << "   Largest avalanche: " << max_size << "\n";
        std::cout << "   Unique sizes: " << avalanche_sizes.size() << "\n\n";
        
        // Power law check - log-log slope
        std::cout << "   Avalanche size distribution:\n";
        std::cout << "   Size      Count\n";
        for (const auto& [size, count] : avalanche_sizes) {
            if (count >= 1) {
                std::cout << "   " << std::setw(6) << size 
                          << "  " << std::string(std::min(count/2, 30), '█') 
                          << " (" << count << ")\n";
            }
        }
    }
};

void printBanner() {
    std::cout << R"(
    ╔═══════════════════════════════════════════════════════╗
    ║           🏜️  SANDPILE - Self-Organized              ║
    ║              Criticality Simulator                    ║
    ╠═══════════════════════════════════════════════════════╣
    ║  "一粒沙子，无限可能"                                  ║
    ║                                                       ║
    ║  The butterfly effect in sand:                        ║
    ║  One grain can trigger avalanches of any size         ║
    ║                                                       ║
    ║  This is the edge of chaos -                          ║
    ║  where order and disorder dance eternally             ║
    ╚═══════════════════════════════════════════════════════╝
)" << '\n';
}

int main(int argc, char* argv[]) {
    int grains = (argc > 1) ? std::atoi(argv[1]) : 1000;
    int size = (argc > 2) ? std::atoi(argv[2]) : 20;
    
    printBanner();
    
    Sandpile pile(size);
    
    std::cout << "Adding " << grains << " grains to " << size << "x" << size << " grid...\n\n";
    
    int huge_avalanches = 0;
    int max_avalanche = 0;
    
    for (int i = 0; i < grains; i++) {
        int avalanche = pile.addGrain(true);  // Drop at center for beauty
        
        if (avalanche > 100) huge_avalanches++;
        max_avalanche = std::max(max_avalanche, avalanche);
        
        // Progress indicator
        if ((i + 1) % 100 == 0) {
            std::cout << "\r   Progress: " << std::setw(5) << (i + 1) 
                      << "/" << grains << " grains"
                      << " | Max avalanche: " << std::setw(5) << max_avalanche
                      << " | Huge (>100): " << huge_avalanches
                      << std::flush;
        }
    }
    
    std::cout << "\n\n";
    pile.print();
    pile.stats();
    
    std::cout << "\n🦋 Butterfly Effect Insight:\n";
    std::cout << "   " << huge_avalanches << " huge avalanches from single grains\n";
    std::cout << "   That's " << std::fixed << std::setprecision(2) 
              << (100.0 * huge_avalanches / grains) << "% triggering massive change\n";
    std::cout << "   The largest cascade toppled " << max_avalanche << " grains!\n\n";
    
    std::cout << "💡 Power Law: Small avalanches are common,\n";
    std::cout << "   but rare giant events are inevitable.\n";
    std::cout << "   This is self-organized criticality.\n";
    
    return 0;
}
