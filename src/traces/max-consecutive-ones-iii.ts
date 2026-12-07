import { cap, need, parseArgs, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'int longestOnes(vector<int>& nums, int k) {',
	'    int l = 0, zeros = 0, best = 0;',
	'    for (int r = 0; r < nums.size(); r++) {',
	'        if (nums[r] == 0) zeros++;             // expand',
	'        while (zeros > k) {                    // shrink until valid',
	'            if (nums[l] == 0) zeros--;',
	'            l++;',
	'        }',
	'        best = max(best, r - l + 1);',
	'    }',
	'    return best;',
	'}',
];

export const maxConsecutiveOnesIII: Trace = {
	title: 'Max Consecutive Ones III · window with at most k zeros',
	input: 'nums = [1,1,1,0,0,0,1,1,1,1,0], k = 2',
	hint: 'Format: nums = [0,0,1,1,0,1], k = 1. Only 0s and 1s, up to 16.',
	code,
	run(input) {
		const a = parseArgs(input);
		const nums = cap(parseIntArray(need(a, 'nums'), 'nums'), 16, 'nums');
		const k = Number(need(a, 'k'));
		if (nums.some((x) => x !== 0 && x !== 1)) throw new Error('nums may only contain 0 and 1');
		if (!Number.isInteger(k) || k < 0) throw new Error('k must be a whole number ≥ 0');
		const steps: Step[] = [];
		const show = (l: number, r: number, extra: Record<number, Tone> = {}) => {
			const t: Record<number, Tone> = {};
			for (let i = l; i <= r; i++) t[i] = nums[i] === 0 ? 'warn' : 'window';
			return { values: nums, tone: { ...t, ...extra }, window: r >= l ? ([l, r] as [number, number]) : undefined, pointers: [{ name: 'l', at: l }, { name: 'r', at: r, color: '#f5a524' }] };
		};
		let l = 0, zeros = 0, best = 0, bl = 0, br = -1;
		steps.push({ note: `Keep a window with at most k = ${k} zeros. Those zeros are the ones we would flip.`, line: 1, array: { values: nums }, vars: { k, l, zeros, best }, result: '0' });
		for (let r = 0; r < nums.length; r++) {
			if (nums[r] === 0) zeros++;
			const bad = zeros > k;
			steps.push({
				note: `r = ${r}: nums[r] = ${nums[r]}. ${nums[r] === 0 ? `zeros = ${zeros}` : 'a 1, zeros unchanged'}${bad ? ` > k = ${k}: too many flips, shrink.` : '.'}`,
				line: 3,
				array: show(l, r, bad && nums[r] === 0 ? { [r]: 'bad' } : {}),
				vars: { k, l, r, zeros, best },
				result: String(best),
			});
			if (bad) {
				const from = l;
				while (zeros > k) {
					if (nums[l] === 0) zeros--;
					l++;
				}
				const dim: Record<number, Tone> = {};
				for (let i = from; i < l; i++) dim[i] = 'dim';
				steps.push({
					note: `Move l from ${from} to ${l}, past the first zero in the window. zeros = ${zeros}, valid again.`,
					line: 6,
					array: show(l, r, dim),
					vars: { k, l, r, zeros, best },
					result: String(best),
				});
			}
			const len = r - l + 1;
			if (len > best) { best = len; bl = l; br = r; }
			steps.push({
				note: `Window [${l}..${r}] has length ${len} with ${zeros} zero${zeros === 1 ? '' : 's'} (orange). best = ${best}.`,
				line: 8,
				array: show(l, r),
				vars: { k, l, r, zeros, len, best },
				result: String(best),
			});
		}
		const t: Record<number, Tone> = {};
		for (let i = bl; i <= br; i++) t[i] = 'match';
		steps.push({ note: br >= 0 ? `Done. Flip the zeros in [${bl}..${br}] to get ${best} ones in a row.` : 'Empty array: answer 0.', line: 10, array: { values: nums, tone: t }, vars: { best }, result: String(best) });
		return steps;
	},
};
