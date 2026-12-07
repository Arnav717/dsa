import { cap, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'int maxArea(vector<int>& height) {',
	'    int l = 0, r = height.size() - 1, best = 0;',
	'    while (l < r) {',
	'        int area = min(height[l], height[r]) * (r - l);',
	'        best = max(best, area);',
	'        if (height[l] < height[r]) l++;   // shorter line limits the water: move it',
	'        else r--;',
	'    }',
	'    return best;',
	'}',
];

export const containerWithMostWater: Trace = {
	title: 'Container With Most Water · two pointers',
	input: '[1,8,6,2,5,4,8,3,7]',
	hint: 'Line heights, e.g. [4,3,2,1,4]. 2 to 16 lines, heights 0 to 12.',
	code,
	run(input) {
		const h = cap(parseIntArray(input, 'height'), 16, 'height');
		if (h.length < 2) throw new Error('need at least 2 lines');
		if (h.some((x) => x < 0 || x > 12)) throw new Error('keep heights between 0 and 12');
		const n = h.length;
		const steps: Step[] = [];
		let l = 0, r = n - 1, best = 0, bl = -1, br = -1;
		const water = (lo: number, hi: number, level: number) => h.map((x, i) => (i >= lo && i <= hi ? Math.max(0, level - x) : 0));
		const ptrs = () => [{ name: 'l', at: l }, { name: 'r', at: r, color: '#f5a524' }];
		steps.push({
			note: 'Start with the widest container: l at the first line, r at the last.',
			line: 1,
			bars: { heights: h, pointers: ptrs(), tone: { [l]: 'active', [r]: 'active' } },
			vars: { l, r, best },
			result: '0',
		});
		while (l < r) {
			const level = Math.min(h[l], h[r]);
			const area = level * (r - l);
			const tone: Record<number, Tone> = {};
			for (let k = 0; k < n; k++) if (k < l || k > r) tone[k] = 'dim';
			tone[l] = 'active';
			tone[r] = 'active';
			const improved = area > best;
			if (improved) { best = area; bl = l; br = r; }
			steps.push({
				note: `Water level = min(${h[l]}, ${h[r]}) = ${level}, width = ${r} − ${l} = ${r - l}, area = ${area}. ${improved ? `New best: ${best}.` : `Best stays ${best}.`}`,
				line: 4,
				bars: { heights: h, fill: water(l + 1, r - 1, level), pointers: ptrs(), tone },
				vars: { l, r, area, best },
				result: String(best),
			});
			if (h[l] < h[r]) {
				steps.push({
					note: `h[l] = ${h[l]} < h[r] = ${h[r]}. Line l is the bottleneck: any closer partner gives less width and no higher level. Move l right.`,
					line: 5,
					bars: { heights: h, fill: water(l + 1, r - 1, level), pointers: ptrs(), tone: { ...tone, [l]: 'warn' } },
					vars: { l, r, area, best },
					result: String(best),
				});
				l++;
			} else {
				steps.push({
					note: h[l] === h[r]
						? `Tie: h[l] = h[r] = ${h[r]}. Neither line can do better with a closer partner, so moving either is safe. Move r left.`
						: `h[r] = ${h[r]} < h[l] = ${h[l]}. Line r is the bottleneck: move r left.`,
					line: 6,
					bars: { heights: h, fill: water(l + 1, r - 1, level), pointers: ptrs(), tone: { ...tone, [r]: 'warn' } },
					vars: { l, r, area, best },
					result: String(best),
				});
				r--;
			}
		}
		const fin: Record<number, Tone> = {};
		if (bl >= 0) { fin[bl] = 'match'; fin[br] = 'match'; }
		steps.push({
			note: bl >= 0
				? `l met r. Best container uses lines ${bl} and ${br}: min(${h[bl]}, ${h[br]}) × ${br - bl} = ${best}.`
				: 'l met r. Every container held 0 water.',
			line: 8,
			bars: { heights: h, fill: bl >= 0 ? water(bl + 1, br - 1, Math.min(h[bl], h[br])) : undefined, tone: fin },
			vars: { best },
			result: String(best),
		});
		return steps;
	},
};
