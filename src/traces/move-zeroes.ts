import { cap, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'void moveZeroes(vector<int>& nums) {',
	'    int j = 0;                               // next slot for a non-zero',
	'    for (int i = 0; i < nums.size(); i++) {',
	'        if (nums[i] != 0) {',
	'            swap(nums[i], nums[j]);',
	'            j++;',
	'        }',
	'    }',
	'}',
];

export const moveZeroes: Trace = {
	title: 'Move Zeroes · two pointers with swap',
	input: 'nums = [0,1,0,3,12]',
	hint: 'Up to 14 numbers, e.g. nums = [4,0,-2,0,0,5]',
	code,
	run(input) {
		const a = [...cap(parseIntArray(input, 'nums'), 14, 'nums')];
		if (!a.length) throw new Error('nums needs at least one number');
		const steps: Step[] = [];
		const tones = (j: number, extra: Record<number, Tone> = {}) => {
			const t: Record<number, Tone> = {};
			for (let k = 0; k < j; k++) t[k] = 'done';
			return { ...t, ...extra };
		};
		const ptrs = (i: number, j: number) => [
			...(i < a.length ? [{ name: 'i', at: i }] : []),
			{ name: 'j', at: j, color: '#f5a524' },
		];
		let j = 0;
		steps.push({
			note: 'j = where the next non-zero belongs. Everything left of j (grey) is already the non-zeros, in their original order.',
			line: 1,
			array: { values: [...a], pointers: ptrs(0, 0) },
			vars: { j },
		});
		for (let i = 0; i < a.length; i++) {
			if (a[i] !== 0) {
				const same = i === j;
				steps.push({
					note: same
						? `i = ${i}: nums[i] = ${a[i]} is non-zero and i == j, so the swap changes nothing. j moves to ${j + 1}.`
						: `i = ${i}: nums[i] = ${a[i]} is non-zero. Swap it with nums[j] = ${a[j]} (a zero), then j moves to ${j + 1}.`,
					line: 4,
					array: { values: [...a], tone: tones(j, { [i]: 'active', [j]: same ? 'active' : 'warn' }), pointers: ptrs(i, j) },
					vars: { i, j, 'nums[i]': a[i] },
				});
				[a[i], a[j]] = [a[j], a[i]];
				j++;
				steps.push({
					note: `After the swap: ${a.slice(0, j).join(', ')} sit at the front.`,
					line: 5,
					array: { values: [...a], tone: tones(j, { [j - 1]: 'match' }), pointers: ptrs(i, j) },
					vars: { i, j },
				});
			} else {
				steps.push({
					note: `i = ${i}: nums[i] is 0. Leave it; j stays at ${j} so the next non-zero lands on this kind of gap.`,
					line: 3,
					array: { values: [...a], tone: tones(j, { [i]: 'bad' }), pointers: ptrs(i, j) },
					vars: { i, j, 'nums[i]': 0 },
				});
			}
		}
		const fin: Record<number, Tone> = {};
		for (let k = 0; k < a.length; k++) fin[k] = k < j ? 'match' : 'dim';
		steps.push({
			note: `Done. ${j} non-zero value(s) at the front in their original order, ${a.length - j} zero(s) at the end.`,
			line: 8,
			array: { values: [...a], tone: fin },
			vars: { j },
			result: `[${a.join(', ')}]`,
		});
		return steps;
	},
};
