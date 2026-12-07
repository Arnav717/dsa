import { cap, need, parseArgs, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'int maxSubarraySum(vector<int>& arr, int k) {',
	'    int sum = 0;',
	'    for (int i = 0; i < k; i++) sum += arr[i];   // first window',
	'    int best = sum;',
	'    for (int r = k; r < arr.size(); r++) {',
	'        sum += arr[r];        // new element enters on the right',
	'        sum -= arr[r - k];    // oldest element leaves on the left',
	'        best = max(best, sum);',
	'    }',
	'    return best;',
	'}',
];

function win(l: number, r: number): Record<number, Tone> {
	const t: Record<number, Tone> = {};
	for (let i = l; i <= r; i++) t[i] = 'window';
	return t;
}

export const maximumSumSubarrayOfSizeK: Trace = {
	title: 'Maximum Sum Subarray of Size K · fixed sliding window',
	input: 'arr = [2,1,5,1,3,2], k = 3',
	hint: 'Format: arr = [1,4,2,10,23,3,1,0,20], k = 4 (up to 16 numbers)',
	code,
	run(input) {
		const a = parseArgs(input);
		const arr = cap(parseIntArray(need(a, 'arr'), 'arr'), 16, 'arr');
		const k = Number(need(a, 'k'));
		if (!arr.length) throw new Error('arr must have at least one number');
		if (!Number.isInteger(k) || k < 1 || k > arr.length) throw new Error(`k must be between 1 and ${arr.length}`);
		const steps: Step[] = [];
		let sum = 0;
		for (let i = 0; i < k; i++) sum += arr[i];
		let best = sum, bl = 0;
		steps.push({
			note: `Add up the first k = ${k} elements: sum = ${sum}. This is the first window, so best = ${best}.`,
			line: 3,
			array: { values: arr, tone: win(0, k - 1), window: [0, k - 1], pointers: [{ name: 'l', at: 0 }, { name: 'r', at: k - 1, color: '#f5a524' }] },
			vars: { k, sum, best },
			result: String(best),
		});
		for (let r = k; r < arr.length; r++) {
			const out = r - k;
			const t = win(out + 1, r - 1);
			t[r] = 'active';
			t[out] = 'bad';
			steps.push({
				note: `Slide right: ${arr[r]} (index ${r}) comes in, ${arr[out]} (index ${out}) goes out. sum = ${sum} + ${arr[r]} − ${arr[out]} = ${sum + arr[r] - arr[out]}.`,
				line: 6,
				array: { values: arr, tone: t, window: [out, r], pointers: [{ name: 'out', at: out, color: '#ff6166' }, { name: 'r', at: r, color: '#f5a524' }] },
				vars: { k, sum: `${sum} → ${sum + arr[r] - arr[out]}`, best },
				result: String(best),
			});
			sum += arr[r] - arr[out];
			const better = sum > best;
			if (better) { best = sum; bl = out + 1; }
			steps.push({
				note: better ? `Window [${out + 1}..${r}] sums to ${sum}, the best so far.` : `Window [${out + 1}..${r}] sums to ${sum}; best stays ${best}.`,
				line: 7,
				array: { values: arr, tone: win(out + 1, r), window: [out + 1, r], pointers: [{ name: 'l', at: out + 1 }, { name: 'r', at: r, color: '#f5a524' }] },
				vars: { k, sum, best },
				result: String(best),
			});
		}
		const t: Record<number, Tone> = {};
		for (let i = bl; i < bl + k; i++) t[i] = 'match';
		steps.push({ note: `Done. Best window is [${bl}..${bl + k - 1}] with sum ${best}.`, line: 9, array: { values: arr, tone: t }, vars: { best }, result: String(best) });
		return steps;
	},
};
