import { cap, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'int removeDuplicates(vector<int>& nums) {',
	'    int i = 0;                               // last unique value is at i',
	'    for (int j = 1; j < nums.size(); j++) {',
	'        if (nums[j] != nums[i]) {            // found a new value',
	'            i++;',
	'            nums[i] = nums[j];               // place it right after the last unique',
	'        }',
	'    }',
	'    return i + 1;',
	'}',
];

export const removeDuplicates: Trace = {
	title: 'Remove Duplicates from Sorted Array · two pointers',
	input: 'nums = [0,0,1,1,1,2,2,3,3,4]',
	hint: 'A sorted list, up to 14 numbers, e.g. nums = [1,1,2]',
	code,
	run(input) {
		const nums = cap(parseIntArray(input, 'nums'), 14, 'nums');
		if (!nums.length) throw new Error('nums needs at least one number');
		for (let k = 1; k < nums.length; k++)
			if (nums[k] < nums[k - 1]) throw new Error('nums must be sorted (non-decreasing)');
		const a = [...nums];
		const steps: Step[] = [];
		const tones = (i: number, j: number, extra: Record<number, Tone> = {}) => {
			const t: Record<number, Tone> = {};
			for (let k = 0; k <= i; k++) t[k] = 'done';
			if (j < a.length) t[j] = 'active';
			return { ...t, ...extra };
		};
		const ptrs = (i: number, j: number) => [{ name: 'i', at: i }, ...(j < a.length ? [{ name: 'j', at: j, color: '#f5a524' }] : [])];
		let i = 0;
		steps.push({
			note: 'i marks the last unique value kept so far (grey = the clean prefix). j scans ahead looking for a value different from nums[i].',
			line: 1,
			array: { values: [...a], tone: tones(0, 1), pointers: ptrs(0, 1) },
			vars: { i: 0, j: 1, k: 1 },
			result: '1',
		});
		for (let j = 1; j < a.length; j++) {
			if (a[j] !== a[i]) {
				steps.push({
					note: `j = ${j}: nums[j] = ${a[j]} differs from nums[i] = ${a[i]}. A new value: move i to ${i + 1} and copy it there.`,
					line: 3,
					array: { values: [...a], tone: tones(i, j, { [i + 1]: 'warn', [j]: 'active' }), pointers: ptrs(i, j) },
					vars: { i, j, 'nums[i]': a[i], 'nums[j]': a[j] },
					result: String(i + 1),
				});
				i++;
				a[i] = a[j];
				steps.push({
					note: `nums[${i}] = ${a[j]}. The first ${i + 1} cells now hold the unique values in order.`,
					line: 5,
					array: { values: [...a], tone: tones(i, j, { [i]: 'match' }), pointers: ptrs(i, j) },
					vars: { i, j },
					result: String(i + 1),
				});
			} else {
				steps.push({
					note: `j = ${j}: nums[j] = ${a[j]} equals nums[i]. A duplicate: skip it, i stays at ${i}.`,
					line: 3,
					array: { values: [...a], tone: tones(i, j, { [j]: 'dim' }), pointers: ptrs(i, j) },
					vars: { i, j, 'nums[i]': a[i], 'nums[j]': a[j] },
					result: String(i + 1),
				});
			}
		}
		const fin: Record<number, Tone> = {};
		for (let k = 0; k < a.length; k++) fin[k] = k <= i ? 'match' : 'dim';
		steps.push({
			note: `Done. Return k = i + 1 = ${i + 1}. The cells after index ${i} are leftovers the judge ignores.`,
			line: 8,
			array: { values: [...a], tone: fin, pointers: [{ name: 'i', at: i }] },
			vars: { k: i + 1 },
			result: String(i + 1),
		});
		return steps;
	},
};
