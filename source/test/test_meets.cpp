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
struct Cfg { float worldDropM = 2.5f; float worldLevelM = 3.5f; } g_cfg;  // (the ini defaults)
inline double WTileM() { return 8.0; }
#include "extracted_fns.inc"
WTile mk(int i, int j, float lv, float slope = 0.02f) {
	WTile t; t.i = i; t.j = j; t.n = 17; t.state = 2; t.z.resize(17 * 17); t.ps.assign(17 * 17, 2); t.src.assign(17 * 17, 0); t.mat.assign(17 * 17, 7);
	t.lv = lv; t.rz = lv; t.rcx = 0; t.rcy = 0; t.rx = t.ry = 0; 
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
	// v2.86.6 JoinGaps: a 1.5 m joint across a flat deck right at the edge of tiles (0,5) and (1,5): rays fell 20 m through it
	g_world.tiles.clear();
	WTile A = mk(0, 5, 50, 0), B = mk(1, 5, 50, 0);
	for (int b = 0; b < 17; ++b) {
		for (int a = 15; a < 17; ++a) { A.z[b * 17 + a] = 30; }  // A's last 2 columns (x 7.5, 8.0): far below (the slot)
		B.z[b * 17 + 0] = NAN; B.ps[b * 17 + 0] = 5;               // B's first column (x 8.0, the same points): left out
		B.z[b * 17 + 1] = NAN; B.ps[b * 17 + 1] = 3;               // and x 8.5: no ground
	}
	g_world.tiles[WKey(1, 5)] = B;
	int jn = JoinGaps(A);
	check(jn == 2 * 17, "joint on the tile edge: A's slot points joined from B's far side");
	check(fabsf(A.z[8 * 17 + 16] - 50) < 0.01f, "joined at the deck's height");
	g_world.tiles[WKey(0, 5)] = A;
	jn = JoinGaps(g_world.tiles[WKey(1, 5)]);
	check(jn == 2 * 17 && std::isfinite(g_world.tiles[WKey(1, 5)].z[3 * 17 + 1]), "and B's from A's side (the neighbour pass)");
	// a deck's real edge (water beside it): nothing joined
	g_world.tiles.clear();
	WTile E = mk(0, 0, 50, 0);
	for (int b = 0; b < 17; ++b) for (int a = 9; a < 17; ++a) { E.z[b * 17 + a] = NAN; E.ps[b * 17 + a] = 3; }
	check(JoinGaps(E) == 0, "a deck edge with nothing beyond it: left out");
	// a 6 m gap (more than 2 m reach each side): left out
	WTile G = mk(0, 0, 50, 0);
	for (int b = 0; b < 17; ++b) for (int a = 2; a < 15; ++a) { G.z[b * 17 + a] = NAN; G.ps[b * 17 + a] = 3; }
	check(JoinGaps(G) == 0, "a 6 m gap: not a joint, left out");
	return fails ? 1 : 0;
}
