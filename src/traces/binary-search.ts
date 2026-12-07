import { cap, need, parseArgs, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'int search(vector<int>& nums, int target) {',
	'    int lo = 0, hi = (int)nums.size() - 1;',
	'    while (lo <= hi) {',
	'        int mid = lo + (hi - lo) / 2;      // same as (lo + hi) / 2, but cannot overflow',
	'        if (nums[mid] == target) return mid;',
	'        if (nums[mid] < target) lo = mid + 1;   // target is to the right of mid',
	'        else hi = mid - 1;                      // target is to the left of mid',
	'    }',
	'    return -1;   // lo passed hi: nothing left to search',
	'}',
];

export const binarySearch: Trace = {
	title: 'Binary Search · iterative',
	input: 'nums = [3,4,6,7,9,12,16,17], target = 6',
	hint: 'Format: nums = [-1,0,3,5,9,12], target = 9. Sorted, up to 16 numbers.',
	code,
	run(input) {
		const a = parseArgs(input);
		const nums = cap(parseIntArray(need(a, 'nums'), 'nums'), 16, 'nums');
		const target = Number(need(a, 'target'));
		if (!Number.isInteger(target)) throw new Error('target must be an integer');
		for (let i = 1; i < nums.length; i++) if (nums[i] < nums[i - 1]) throw new Error('nums must be sorted in increasing order');
		const steps: Step[] = [];
		let lo = 0, hi = nums.length - 1;
		const tones = (mid?: number, t?: Tone) => {
			const o: Record<number, Tone> = {};
			nums.forEach((_, i) => (o[i] = i < lo || i > hi ? 'dim' : 'window'));
			if (mid !== undefined && t) o[mid] = t;
			return o;
		};
		const ptrs = (mid?: number) => {
			const p: { name: string; at: number; color?: string }[] = [{ name: 'lo', at: lo }];
			if (mid !== undefined) p.push({ name: 'mid', at: mid, color: '#45c46b' });
			p.push({ name: 'hi', at: hi, color: '#f5a524' });
			return p.filter((x) => x.at >= 0 && x.at < nums.length);
		};
		steps.push({
			note: `Search the whole array: lo = 0, hi = ${hi}. Purple cells are still possible places for ${target}.`,
			line: 1,
			array: { label: 'nums', values: nums, tone: tones(), pointers: ptrs() },
			vars: { lo, hi, target },
		});
		while (lo <= hi) {
			const mid = lo + Math.floor((hi - lo) / 2);
			steps.push({
				note: `lo = ${lo} ≤ hi = ${hi}, so the range is not empty. mid = ${lo} + (${hi} − ${lo}) / 2 = ${mid}, nums[mid] = ${nums[mid]}.`,
				line: 3,
				array: { label: 'nums', values: nums, tone: tones(mid, 'active'), pointers: ptrs(mid) },
				vars: { lo, mid, hi, 'nums[mid]': nums[mid], target },
			});
			if (nums[mid] === target) {
				steps.push({
					note: `nums[${mid}] = ${target}. Found it, return ${mid}.`,
					line: 4,
					array: { label: 'nums', values: nums, tone: tones(mid, 'match'), pointers: ptrs(mid) },
					vars: { lo, mid, hi },
					result: String(mid),
				});
				return steps;
			}
			if (nums[mid] < target) {
				lo = mid + 1;
				steps.push({
					note: `${nums[mid]} < ${target}: mid and everything left of it are too small. Throw them away: lo = ${lo}.`,
					line: 5,
					array: { label: 'nums', values: nums, tone: tones(mid, 'bad'), pointers: ptrs() },
					vars: { lo, hi },
				});
			} else {
				hi = mid - 1;
				steps.push({
					note: `${nums[mid]} > ${target}: mid and everything right of it are too big. Throw them away: hi = ${hi}.`,
					line: 6,
					array: { label: 'nums', values: nums, tone: tones(mid, 'bad'), pointers: ptrs() },
					vars: { lo, hi },
				});
			}
		}
		steps.push({
			note: `lo = ${lo} > hi = ${hi}: the range is empty, every cell was ruled out. ${target} is not in the array, return -1.`,
			line: 8,
			array: { label: 'nums', values: nums, tone: tones() },
			vars: { lo, hi },
			result: '-1',
		});
		return steps;
	},
};
