import { cap, need, parseArgs, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'int findBound(vector<int>& nums, int target, bool first) {',
	'    int lo = 0, hi = (int)nums.size() - 1, ans = -1;',
	'    while (lo <= hi) {',
	'        int mid = lo + (hi - lo) / 2;',
	'        if (nums[mid] == target) {',
	'            ans = mid;                  // found one, but maybe not the edge',
	'            if (first) hi = mid - 1;    // keep looking left',
	'            else lo = mid + 1;          // keep looking right',
	'        } else if (nums[mid] < target) {',
	'            lo = mid + 1;',
	'        } else {',
	'            hi = mid - 1;',
	'        }',
	'    }',
	'    return ans;',
	'}',
	'vector<int> searchRange(vector<int>& nums, int target) {',
	'    int first = findBound(nums, target, true);',
	'    if (first == -1) return {-1, -1};',
	'    return {first, findBound(nums, target, false)};',
	'}',
];

export const findFirstLast: Trace = {
	title: 'First and Last Position · two binary searches',
	input: 'nums = [2,4,6,8,8,8,11,13], target = 8',
	hint: 'Format: nums = [5,7,7,8,8,10], target = 8. Sorted, up to 16 numbers.',
	code,
	run(input) {
		const a = parseArgs(input);
		const nums = cap(parseIntArray(need(a, 'nums'), 'nums'), 16, 'nums');
		const target = Number(need(a, 'target'));
		if (!Number.isInteger(target)) throw new Error('target must be an integer');
		for (let i = 1; i < nums.length; i++) if (nums[i] < nums[i - 1]) throw new Error('nums must be sorted in increasing order');
		const steps: Step[] = [];
		const found: number[] = [];

		const bound = (first: boolean): number => {
			const which = first ? 'first' : 'last';
			let lo = 0, hi = nums.length - 1, ans = -1;
			const view = (mid?: number, t?: Tone) => {
				const tone: Record<number, Tone> = {};
				nums.forEach((_, i) => (tone[i] = i < lo || i > hi ? 'dim' : 'window'));
				found.forEach((f) => (tone[f] = 'match'));
				if (ans >= 0) tone[ans] = 'match';
				if (mid !== undefined && t) tone[mid] = t;
				const p: { name: string; at: number; color?: string }[] = [{ name: 'lo', at: lo }];
				if (mid !== undefined) p.push({ name: 'mid', at: mid, color: '#45c46b' });
				p.push({ name: 'hi', at: hi, color: '#f5a524' });
				return { label: `nums (searching for the ${which} ${target})`, values: nums, tone, pointers: p.filter((x) => x.at >= 0 && x.at < nums.length) };
			};
			steps.push({ note: `Search for the ${which} ${target}. lo = 0, hi = ${hi}, ans = -1.`, line: first ? 17 : 19, array: view(), vars: { lo, hi, ans, first } });
			while (lo <= hi) {
				const mid = lo + Math.floor((hi - lo) / 2);
				if (nums[mid] === target) {
					ans = mid;
					if (first) hi = mid - 1; else lo = mid + 1;
					steps.push({
						note: `mid = ${mid}, nums[mid] = ${target}: a match. Save ans = ${mid}, but there may be another ${target} further ${first ? 'left' : 'right'}, so ${first ? `hi = ${hi}` : `lo = ${lo}`}.`,
						line: first ? 6 : 7,
						array: view(mid, 'match'),
						vars: { lo, mid, hi, ans },
					});
				} else if (nums[mid] < target) {
					lo = mid + 1;
					steps.push({ note: `mid = ${mid}, nums[mid] = ${nums[mid]} < ${target}: go right, lo = ${lo}.`, line: 9, array: view(mid, 'bad'), vars: { lo, mid, hi, ans } });
				} else {
					hi = mid - 1;
					steps.push({ note: `mid = ${mid}, nums[mid] = ${nums[mid]} > ${target}: go left, hi = ${hi}.`, line: 11, array: view(mid, 'bad'), vars: { lo, mid, hi, ans } });
				}
			}
			steps.push({ note: `lo > hi, this search is over. ${which} = ${ans}.`, line: 14, array: view(), vars: { lo, hi, ans } });
			return ans;
		};

		const first = bound(true);
		if (first === -1) {
			steps.push({ note: `${target} never appeared, so return [-1, -1] without a second search.`, line: 18, array: { label: 'nums', values: nums }, result: '[-1, -1]' });
			return steps;
		}
		found.push(first);
		const last = bound(false);
		const tone: Record<number, Tone> = {};
		for (let i = first; i <= last; i++) tone[i] = 'match';
		steps.push({ note: `Both edges found: ${target} sits at indexes ${first} to ${last} (${last - first + 1} copies).`, line: 19, array: { label: 'nums', values: nums, tone }, vars: { first, last }, result: `[${first}, ${last}]` });
		return steps;
	},
};
