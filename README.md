# 🏜️ Sandpile - Self-Organized Criticality Simulator

> 一粒沙子，无限可能

The Bak-Tang-Wiesenfeld sandpile model demonstrates **self-organized criticality** - a state where a system naturally evolves to the edge of chaos.

## 🦋 Butterfly Effect

Drop a single grain of sand. Most times, nothing dramatic happens. But occasionally, that one grain triggers a massive avalanche that cascades across the entire grid.

**This is the butterfly effect in sand.**

## 🔬 The Science

- **Self-Organized Criticality**: Systems naturally tune themselves to a critical state
- **Power Law Distribution**: Small avalanches are common, large ones are rare but inevitable
- **Edge of Chaos**: The boundary between order and disorder is where complexity emerges

## Build & Run

```bash
g++ -O2 -std=c++17 sandpile.cpp -o sandpile
./sandpile [grains] [grid_size]

# Examples:
./sandpile 1000 20    # 1000 grains on 20x20 grid
./sandpile 10000 30   # 10000 grains on 30x30 grid
```

## Output

The program shows:
- Color-coded grid visualization (dark→bright = low→high sand)
- Avalanche size distribution
- Statistics on "huge" avalanches (>100 topples)
- Power law insights

## Philosophy

```
One grain → Infinite possibilities

Order and chaos dance at the critical point.
Small causes can have enormous effects.
The system self-organizes to the edge of chaos.

This is how the universe works:
Earthquakes, stock markets, neural cascades, 
forest fires, and consciousness itself.
```

## Related Projects

- [lorenz](https://github.com/kuuila/lorenz) - Butterfly effect attractor
- [cascade](https://github.com/kuuila/cascade) - Cascade failure simulator
- [entropy](https://github.com/kuuila/entropy) - Entropy increase visualizer

---

*Part of the daily project series: Chaos Theory · Butterfly Effect*
