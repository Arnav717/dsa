import { parseGrid, type GridState, type Step, type Trace } from './types';

const code = [
	'int orangesRotting(vector<vector<int>>& grid) {',
	'    int n = grid.size(), m = grid[0].size();',
	'    queue<pair<int,int>> q;',
	'    int fresh = 0;',
	'    for (int i = 0; i < n; i++)',
	'        for (int j = 0; j < m; j++) {',
	'            if (grid[i][j] == 2) q.push({i, j});',
	'            else if (grid[i][j] == 1) fresh++;',
	'        }',
	'    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};',
	'    int minutes = 0;',
	'    while (!q.empty() && fresh > 0) {',
	'        minutes++;',
	'        int size = q.size();          // one BFS level = one minute',
	'        while (size--) {',
	'            auto [r, c] = q.front(); q.pop();',
	'            for (int k = 0; k < 4; k++) {',
	'                int nr = r + dr[k], nc = c + dc[k];',
	'                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;',
	'                if (grid[nr][nc] != 1) continue;',
	'                grid[nr][nc] = 2;     // rot it now so nobody adds it twice',
	'                fresh--;',
	'                q.push({nr, nc});',
	'            }',
	'        }',
	'    }',
	'    return fresh == 0 ? minutes : -1;',
	'}',
];

// 3 = rotted during the current minute (shown differently, still "2" for the algorithm)
const palette: GridState['palette'] = {
	0: ['var(--sd-bg)', ''],
	1: ['#45c46b26', '🍊'],
	2: ['#7a4a1a55', '🟤'],
	3: ['#ff616633', '🟤'],
};
const legend = [
	{ color: '#45c46b26', label: 'fresh' },
	{ color: '#7a4a1a55', label: 'rotten' },
	{ color: '#ff616633', label: 'rotted this minute' },
	{ color: 'var(--sd-bg)', label: 'empty' },
];

export const rottenOranges: Trace = {
	title: 'Rotting Oranges · multi-source BFS',
	input: '[[2,1,1],[1,1,0],[0,1,1]]',
	hint: 'Grid of 0 (empty), 1 (fresh), 2 (rotten). Up to 8×8.',
	code,
	run(input) {
		const g = parseGrid(input);
		if (g.length > 8 || g[0].length > 8) throw new Error('keep the grid within 8×8');
		if (g.flat().some((v) => v < 0 || v > 2)) throw new Error('cells must be 0, 1 or 2');
		const n = g.length, m = g[0].length;
		const view = g.map((r) => [...r]);
		const q: [number, number][] = [];
		let fresh = 0;
		for (let i = 0; i < n; i++) for (let j = 0; j < m; j++) {
			if (g[i][j] === 2) q.push([i, j]);
			else if (g[i][j] === 1) fresh++;
		}
		const steps: Step[] = [];
		let minutes = 0;
		const snap = (note: string, line: number, tone: Record<string, 'active' | 'bad'> = {}) =>
			steps.push({
				note, line,
				grid: { cells: view.map((r) => [...r]), palette, tone, legend },
				queue: { label: 'queue', items: q.map(([r, c]) => `${r},${c}`) },
				vars: { minutes, fresh },
				result: fresh === 0 ? String(minutes) : undefined,
			});
		snap(`Put every rotten orange in the queue at once (${q.length} of them). They all start spreading at the same time. Fresh count = ${fresh}.`, 6);
		const D = [[-1, 0], [1, 0], [0, -1], [0, 1]];
		while (q.length && fresh > 0) {
			minutes++;
			let size = q.length;
			for (let i = 0; i < n; i++) for (let j = 0; j < m; j++) if (view[i][j] === 3) view[i][j] = 2;
			snap(`Minute ${minutes} starts. The ${size} orange(s) now in the queue each infect their 4 neighbours.`, 13);
			while (size--) {
				const [r, c] = q.shift()!;
				const got: string[] = [];
				for (const [dr, dc] of D) {
					const nr = r + dr, nc = c + dc;
					if (nr < 0 || nr >= n || nc < 0 || nc >= m || g[nr][nc] !== 1) continue;
					g[nr][nc] = 2;
					view[nr][nc] = 3;
					fresh--;
					q.push([nr, nc]);
					got.push(`(${nr},${nc})`);
				}
				snap(
					got.length
						? `Pop (${r},${c}). It rots ${got.join(', ')}. They join the queue for the next minute. fresh = ${fresh}.`
						: `Pop (${r},${c}). No fresh neighbours.`,
					got.length ? 20 : 15,
					{ [`${r},${c}`]: 'active' },
				);
			}
		}
		for (let i = 0; i < n; i++) for (let j = 0; j < m; j++) if (view[i][j] === 3) view[i][j] = 2;
		if (fresh === 0) snap(`No fresh oranges left. Answer = ${minutes} minute(s).`, 26);
		else {
			snap(`Queue is empty but ${fresh} fresh orange(s) can never be reached. Answer = -1.`, 26);
			steps[steps.length - 1].result = '-1';
		}
		return steps;
	},
};
