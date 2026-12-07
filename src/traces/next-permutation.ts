import { cap, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'void nextPermutation(vector<int>& nums) {',
	'    int n = nums.size(), ind = -1;',
	'    for (int i = n - 2; i >= 0; i--) {       // 1. break point from the right',
	'        if (nums[i] < nums[i + 1]) { ind = i; break; }',
	'    }',
	'    if (ind == -1) {                         // fully descending: last permutation',
	'        reverse(nums.begin(), nums.end());',
	'        return;',
	'    }',
	'    for (int i = n - 1; i > ind; i--) {      // 2. smallest bigger value on the right',
	'        if (nums[i] > nums[ind]) { swap(nums[i], nums[ind]); break; }',
	'    }',
	'    reverse(nums.begin() + ind + 1, nums.end());   // 3. make the suffix smallest',
	'}',
];

export const nextPermutation: Trace = {
	title: 'Next Permutation · break point, swap, reverse',
	input: 'nums = [2,1,5,4,3,0,0]',
	hint: 'Up to 12 numbers, e.g. nums = [1,2,4,5,3] or [3,2,1]',
	code,
	run(input) {
		const a = [...cap(parseIntArray(input, 'nums'), 12, 'nums')];
		if (!a.length) throw new Error('nums needs at least one number');
		const n = a.length;
		const steps: Step[] = [];
		const range = (lo: number, hi: number, t: Tone) => {
			const r: Record<number, Tone> = {};
			for (let k = lo; k <= hi; k++) r[k] = t;
			return r;
		};
		steps.push({
			note: 'Goal: the next arrangement in dictionary order. Keep the longest possible prefix and change as little as possible at the right end.',
			line: 1,
			array: { values: [...a] },
			vars: { n },
		});
		let ind = -1;
		for (let i = n - 2; i >= 0; i--) {
			if (a[i] < a[i + 1]) {
				ind = i;
				steps.push({
					note: `nums[${i}] = ${a[i]} < nums[${i + 1}] = ${a[i + 1]}. Break point found at index ${i}. Everything to its right (purple) is in descending order: it is already the largest arrangement of those values.`,
					line: 3,
					array: { values: [...a], tone: { ...range(i + 1, n - 1, 'window'), [i]: 'warn' }, pointers: [{ name: 'ind', at: i }] },
					vars: { ind: i, 'nums[ind]': a[i] },
				});
				break;
			}
			steps.push({
				note: `nums[${i}] = ${a[i]} ≥ nums[${i + 1}] = ${a[i + 1]}. Still descending from the right; keep moving left.`,
				line: 3,
				array: { values: [...a], tone: { ...range(i + 1, n - 1, 'window'), [i]: 'active' }, pointers: [{ name: 'i', at: i }] },
				vars: { i },
			});
		}
		if (ind === -1) {
			a.reverse();
			steps.push({
				note: 'No break point: the whole array is descending, the last permutation. Wrap around: reverse it into the smallest (sorted) order.',
				line: 6,
				array: { values: [...a], tone: range(0, n - 1, 'match') },
				vars: { ind: -1 },
				result: `[${a.join(', ')}]`,
			});
			return steps;
		}
		for (let i = n - 1; i > ind; i--) {
			if (a[i] > a[ind]) {
				steps.push({
					note: `From the right, the first value bigger than ${a[ind]} is ${a[i]} at index ${i}. Because the suffix is descending, it is also the smallest bigger value. Swap them.`,
					line: 10,
					array: { values: [...a], tone: { ...range(ind + 1, n - 1, 'window'), [ind]: 'warn', [i]: 'active' }, pointers: [{ name: 'ind', at: ind }, { name: 'i', at: i, color: '#f5a524' }] },
					vars: { ind, i, 'nums[ind]': a[ind], 'nums[i]': a[i] },
				});
				[a[i], a[ind]] = [a[ind], a[i]];
				steps.push({
					note: `After the swap the prefix ends with ${a[ind]}. The suffix is still descending, so it is the largest order: too big.`,
					line: 10,
					array: { values: [...a], tone: { ...range(ind + 1, n - 1, 'window'), [ind]: 'match' }, pointers: [{ name: 'ind', at: ind }] },
					vars: { ind },
				});
				break;
			}
		}
		const lo = ind + 1;
		const suffix = a.slice(lo).reverse();
		for (let k = 0; k < suffix.length; k++) a[lo + k] = suffix[k];
		steps.push({
			note: `Reverse the suffix after index ${ind}. Descending becomes ascending: the smallest arrangement of those values. Done.`,
			line: 12,
			array: { values: [...a], tone: { ...range(lo, n - 1, 'match'), [ind]: 'match' } },
			vars: { ind },
			result: `[${a.join(', ')}]`,
		});
		return steps;
	},
};
