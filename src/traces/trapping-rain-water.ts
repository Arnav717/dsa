import { cap, parseIntArray, type Step, type Trace } from './types';

const code = [
	'int trap(vector<int>& height) {',
	'    int l = 0, r = height.size() - 1;',
	'    int lMax = 0, rMax = 0, total = 0;',
	'    while (l < r) {',
	'        if (height[l] <= height[r]) {      // left side is the limit',
	'            if (height[l] >= lMax) lMax = height[l];',
	'            else total += lMax - height[l];',
	'            l++;',
	'        } else {                           // right side is the limit',
	'            if (height[r] >= rMax) rMax = height[r];',
	'            else total += rMax - height[r];',
	'            r--;',
	'        }',
	'    }',
	'    return total;',
	'}',
];

export const trappingRainWater: Trace = {
	title: 'Trapping Rain Water · two pointers',
	input: '[0,1,0,2,1,0,1,3,2,1,2,1]',
	hint: 'Bar heights, e.g. [4,2,0,3,2,5]. Up to 16 bars.',
	code,
	run(input) {
		const h = cap(parseIntArray(input, 'height'), 16, 'height');
		if (h.some((x) => x < 0 || x > 12)) throw new Error('keep heights between 0 and 12');
		const n = h.length;
		const fill = new Array(n).fill(0);
		const steps: Step[] = [];
		let l = 0, r = n - 1, lMax = 0, rMax = 0, total = 0;
		const snap = (note: string, line: number, tone: Record<number, 'active' | 'match' | 'warn'> = {}) =>
			steps.push({
				note, line,
				bars: { heights: h, fill: [...fill], pointers: [{ name: 'l', at: l }, { name: 'r', at: r, color: '#f5a524' }], tone },
				vars: { l, r, lMax, rMax, total },
				result: String(total),
			});
		snap('Start with l at the left end, r at the right end. Both running maxima are 0.', 1);
		while (l < r) {
			if (h[l] <= h[r]) {
				snap(`height[l] = ${h[l]} ≤ height[r] = ${h[r]}. There is a wall at least ${h[r]} on the right, so the water at l depends only on lMax.`, 4, { [l]: 'active' });
				if (h[l] >= lMax) {
					lMax = h[l];
					snap(`height[l] = ${h[l]} is a new tallest-on-the-left. No water here; lMax = ${lMax}.`, 5, { [l]: 'warn' });
				} else {
					fill[l] = lMax - h[l];
					total += fill[l];
					snap(`Water above l = lMax − height[l] = ${lMax} − ${h[l]} = ${fill[l]}. total = ${total}.`, 6, { [l]: 'match' });
				}
				l++;
			} else {
				snap(`height[r] = ${h[r]} < height[l] = ${h[l]}. The left wall is taller, so the water at r depends only on rMax.`, 8, { [r]: 'active' });
				if (h[r] >= rMax) {
					rMax = h[r];
					snap(`height[r] = ${h[r]} is a new tallest-on-the-right. No water here; rMax = ${rMax}.`, 9, { [r]: 'warn' });
				} else {
					fill[r] = rMax - h[r];
					total += fill[r];
					snap(`Water above r = rMax − height[r] = ${rMax} − ${h[r]} = ${fill[r]}. total = ${total}.`, 10, { [r]: 'match' });
				}
				r--;
			}
		}
		snap(`l and r met. Every bar has been settled. Total trapped water = ${total}.`, 14);
		return steps;
	},
};
