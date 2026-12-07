import { cap, need, parseArgs, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'int minSubArrayLen(int target, vector<int>& nums) {',
	'    int l = 0, sum = 0, best = INT_MAX;',
	'    for (int r = 0; r < nums.size(); r++) {',
	'        sum += nums[r];                        // expand',
	'        while (sum >= target) {                // valid: record, then shrink',
	'            best = min(best, r - l + 1);',
	'            sum -= nums[l];',
	'            l++;',
	'        }',
	'    }',
	'    return best == INT_MAX ? 0 : best;',
	'}',
];

export const minimumSizeSubarraySum: Trace = {
	title: 'Minimum Size Subarray Sum · variable sliding window',
	input: 'target = 7, nums = [2,3,1,2,4,3]',
	hint: 'Format: target = 11, nums = [1,2,3,4,5]. Positive numbers only, up to 16.',
	code,
	run(input) {
		const a = parseArgs(input);
		const nums = cap(parseIntArray(need(a, 'nums'), 'nums'), 16, 'nums');
		const target = Number(need(a, 'target'));
		if (!Number.isInteger(target) || target < 1) throw new Error('target must be a positive integer');
		if (nums.some((x) => x < 1)) throw new Error('nums must be positive: the window trick needs sums that only grow when r moves');
		const steps: Step[] = [];
		const show = (l: number, r: number, extra: Record<number, Tone> = {}) => {
			const t: Record<number, Tone> = {};
			for (let i = l; i <= r; i++) t[i] = 'window';
			return { values: nums, tone: { ...t, ...extra }, window: r >= l ? ([l, r] as [number, number]) : undefined, pointers: [{ name: 'l', at: l }, { name: 'r', at: Math.max(r, 0), color: '#f5a524' }] };
		};
		const fmt = (b: number) => (b === Infinity ? '∞' : String(b));
		let l = 0, sum = 0, best = Infinity, bl = -1;
		steps.push({ note: `Find the shortest window with sum ≥ ${target}. Grow on the right; while the sum is big enough, record and shrink from the left.`, line: 1, array: { values: nums }, vars: { target, l, sum, best: '∞' }, result: '0' });
		for (let r = 0; r < nums.length; r++) {
			sum += nums[r];
			steps.push({
				note: `r = ${r}: add ${nums[r]}. sum = ${sum}${sum >= target ? ` ≥ ${target}, the window is valid.` : ` < ${target}, keep growing.`}`,
				line: 3,
				array: show(l, r, { [r]: 'active' }),
				vars: { target, l, r, sum, best: fmt(best) },
				result: best === Infinity ? '0' : String(best),
			});
			while (sum >= target) {
				const len = r - l + 1;
				if (len < best) { best = len; bl = l; }
				const t: Record<number, Tone> = {};
				for (let i = l; i <= r; i++) t[i] = 'match';
				steps.push({
					note: `Valid window [${l}..${r}], length ${len}. best = ${best}. Now drop ${nums[l]} from the left to try a shorter one.`,
					line: 5,
					array: { values: nums, tone: t, window: [l, r], pointers: [{ name: 'l', at: l }, { name: 'r', at: r, color: '#f5a524' }] },
					vars: { target, l, r, sum, best },
					result: String(best),
				});
				sum -= nums[l];
				l++;
				steps.push({
					note: `sum = ${sum}, l = ${l}. ${sum >= target ? 'Still valid, keep shrinking.' : `Below ${target} now, stop shrinking.`}`,
					line: 7,
					array: show(l, r, { [l - 1]: 'dim' }),
					vars: { target, l, r, sum, best },
					result: String(best),
				});
			}
		}
		const t: Record<number, Tone> = {};
		if (bl >= 0) for (let i = bl; i < bl + best; i++) t[i] = 'match';
		steps.push({
			note: best === Infinity ? `No window reaches ${target}. Return 0.` : `Done. Shortest window is [${bl}..${bl + best - 1}], length ${best}.`,
			line: 10,
			array: { values: nums, tone: t },
			vars: { best: fmt(best) },
			result: best === Infinity ? '0' : String(best),
		});
		return steps;
	},
};
