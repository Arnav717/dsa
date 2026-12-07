import { cap, need, parseArgs, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'int search(vector<int>& nums, int target) {',
	'    int lo = 0, hi = (int)nums.size() - 1;',
	'    while (lo <= hi) {',
	'        int mid = lo + (hi - lo) / 2;',
	'        if (nums[mid] == target) return mid;',
	'        if (nums[lo] <= nums[mid]) {                        // left half [lo..mid] is sorted',
	'            if (nums[lo] <= target && target < nums[mid])',
	'                hi = mid - 1;                               // target inside it',
	'            else',
	'                lo = mid + 1;                               // target in the other half',
	'        } else {                                            // right half [mid..hi] is sorted',
	'            if (nums[mid] < target && target <= nums[hi])',
	'                lo = mid + 1;                               // target inside it',
	'            else',
	'                hi = mid - 1;',
	'        }',
	'    }',
	'    return -1;',
	'}',
];

export const searchRotated: Trace = {
	title: 'Search in Rotated Sorted Array · find the sorted half',
	input: 'nums = [4,5,6,7,0,1,2], target = 0',
	hint: 'Format: nums = [5,6,0,1,2,3,4], target = 0. Distinct values, a rotated sorted array, up to 16 numbers.',
	code,
	run(input) {
		const a = parseArgs(input);
		const nums = cap(parseIntArray(need(a, 'nums'), 'nums'), 16, 'nums');
		const target = Number(need(a, 'target'));
		if (!nums.length) throw new Error('nums must not be empty');
		if (!Number.isInteger(target)) throw new Error('target must be an integer');
		if (new Set(nums).size !== nums.length) throw new Error('values must be distinct');
		let drops = 0;
		for (let i = 0; i < nums.length; i++) if (nums[i] > nums[(i + 1) % nums.length]) drops++;
		if (nums.length > 1 && drops !== 1) throw new Error('nums must be a sorted array rotated at some point, like [4,5,6,7,0,1,2]');
		const steps: Step[] = [];
		let lo = 0, hi = nums.length - 1;
		const view = (mid?: number, sorted?: [number, number], t?: Tone) => {
			const tone: Record<number, Tone> = {};
			nums.forEach((_, i) => (tone[i] = i < lo || i > hi ? 'dim' : 'window'));
			if (sorted) for (let i = sorted[0]; i <= sorted[1]; i++) tone[i] = 'warn';
			if (mid !== undefined && t) tone[mid] = t;
			const p: { name: string; at: number; color?: string }[] = [{ name: 'lo', at: lo }];
			if (mid !== undefined) p.push({ name: 'mid', at: mid, color: '#45c46b' });
			p.push({ name: 'hi', at: hi, color: '#f5a524' });
			return { label: 'nums', values: nums, tone, window: sorted, pointers: p.filter((x) => x.at >= 0 && x.at < nums.length) };
		};
		steps.push({ note: `Search all of it: lo = 0, hi = ${hi}.`, line: 1, array: view(), vars: { lo, hi, target } });
		while (lo <= hi) {
			const mid = lo + Math.floor((hi - lo) / 2);
			if (nums[mid] === target) {
				steps.push({ note: `mid = ${mid}, nums[mid] = ${target}. Found, return ${mid}.`, line: 4, array: view(mid, undefined, 'match'), vars: { lo, mid, hi }, result: String(mid) });
				return steps;
			}
			if (nums[lo] <= nums[mid]) {
				const inside = nums[lo] <= target && target < nums[mid];
				const L = lo, H = hi;
				if (inside) hi = mid - 1; else lo = mid + 1;
				steps.push({
					note: `mid = ${mid} (${nums[mid]}). nums[lo] = ${nums[L]} ≤ ${nums[mid]}, so the left half [${L}..${mid}] is sorted (orange). Is ${nums[L]} ≤ ${target} < ${nums[mid]}? ${inside ? `Yes, keep the left: hi = ${hi}.` : `No, ${target} must be on the other side: lo = ${lo}.`}`,
					line: inside ? 7 : 9,
					array: { ...view(mid, [L, mid], 'active'), pointers: [{ name: 'lo', at: L }, { name: 'mid', at: mid, color: '#45c46b' }, { name: 'hi', at: H, color: '#f5a524' }] },
					vars: { lo, mid, hi },
				});
			} else {
				const inside = nums[mid] < target && target <= nums[hi];
				const L = lo, H = hi;
				if (inside) lo = mid + 1; else hi = mid - 1;
				steps.push({
					note: `mid = ${mid} (${nums[mid]}). nums[lo] = ${nums[L]} > ${nums[mid]}, so the break is on the left and the right half [${mid}..${H}] is sorted (orange). Is ${nums[mid]} < ${target} ≤ ${nums[H]}? ${inside ? `Yes, keep the right: lo = ${lo}.` : `No, go left: hi = ${hi}.`}`,
					line: inside ? 12 : 14,
					array: { ...view(mid, [mid, H], 'active'), pointers: [{ name: 'lo', at: L }, { name: 'mid', at: mid, color: '#45c46b' }, { name: 'hi', at: H, color: '#f5a524' }] },
					vars: { lo, mid, hi },
				});
			}
		}
		steps.push({ note: `lo > hi: nothing left to search. ${target} is not in the array.`, line: 17, array: view(), vars: { lo, hi }, result: '-1' });
		return steps;
	},
};
