// v2.86.5 self-check: MeetsFromEdge with a corner neighbour towards the car (real code, extracted from GtaBeamD1.cpp)
#include <vector>
#include <array>
#include <map>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <algorithm>
using std::abs;
inline int64_t WKey(int i, int j) { return (int64_t(i) << 32) | int64_t(uint32_t(j)); }
struct WTile;
#include "extracted_struct.inc"
struct WorldState { std::map<int64_t, WTile> tiles; uint32_t swapKeptSide = 0; } g_world;
#include "extracted_fns.inc"
WTile mk(int i, int j, float lv, float slope = 0.02f) {
	WTile t; t.i = i; t.j = j; t.n = 17; t.state = 2; t.z.resize(17 * 17);
	for (int b = 0; b < 17; ++b) for (int a = 0; a < 17; ++a) t.z[b * 17 + a] = lv + slope * ((i * 8 + a * 0.5f) + (j * 8 + b * 0.5f));
	return t;
}
int fails = 0;
void check(bool c, const char* m) { printf("%s %s\n", c ? "PASS" : "FAIL", m); fails += !c; }
int main() {
	// a sloped road; t (1,1), from = corner (0,0), side tiles (0,1) and (1,0)
	WTile from = mk(0, 0, 20), t = mk(1, 1, 20);
	check(!MeetsFromEdge(t, &from), "corner neighbour, no side tile finished: not kept (as before)");
	g_world.tiles[WKey(1, 0)] = mk(1, 0, 20);
	check(MeetsFromEdge(t, &from), "corner neighbour with a finished side tile on the same ground: kept");
	check(g_world.swapKeptSide == 1, "counted as a side-tile keep");
	WTile low = mk(1, 1, 14);  // the road under a deck: 6 m lower
	check(!MeetsFromEdge(low, &from), "another level (6 m under): not kept");
	g_world.tiles[WKey(1, 0)] = mk(1, 0, 14);  // side tile at the lower level too: it doesn't meet `from`
	check(!MeetsFromEdge(low, &from), "side tile at the other level doesn't meet `from`: not kept");
	g_world.tiles[WKey(1, 0)].state = 1;
	g_world.tiles[WKey(0, 1)] = mk(0, 1, 20);
	check(MeetsFromEdge(t, &from), "the other side tile works too; a measuring one is ignored");
	WTile sideFrom = mk(0, 1, 20);
	check(MeetsFromEdge(t, &sideFrom), "side neighbour `from`: as v2.74");
	return fails ? 1 : 0;
}
