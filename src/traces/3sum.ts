import { cap, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'vector<vector<int>> threeSum(vector<int>& nums) {',
	'    sort(nums.begin(), nums.end());',
	'    int n = nums.size();',
	'    vector<vector<int>> res;',
	'    for (int i = 0; i + 2 < n; i++) {',
	'        if (i > 0 && nums[i] == nums[i - 1]) continue;   // same first number as before',
	'        if (nums[i] > 0) break;                          // smallest is positive: no more zeros',
	'        int l = i + 1, r = n - 1;',
	'        while (l < r) {',
	'            int sum = nums[i] + nums[l] + nums[r];',
	'            if (sum < 0) l++;',
	'            else if (sum > 0) r--;',
	'            else {',
	'                res.push_back({nums[i], nums[l], nums[r]});',
	'                l++;',
	'                r--;',
	'                while (l < r && nums[l] == nums[l - 1]) l++;   // skip duplicate l',
	'                while (l < r && nums[r] == nums[r + 1]) r--;   // skip duplicate r',
	'            }',
	'        }',
	'    }',
	'    return res;',
	'}',
];

export const threeSum: Trace = {
	title: '3Sum · sort + fix one + two pointers',
	input: '[-1,0,1,2,-1,-4]',
	hint: 'Integers, e.g. [-2,0,0,2,2] or [0,0,0,0]. 3 to 12 numbers.',
	code,
	run(input) {
		const raw = cap(parseIntArray(input, 'nums'), 12, 'nums');
		if (raw.length < 3) throw new Error('nums: need at least 3 numbers');
		const a = [...raw].sort((x, y) => x - y);
		const n = a.length;
		const res: string[] = [];
		const steps: Step[] = [];
		const found = (hot?: number) => ({
			label: 'triplets found',
			items: [...res],
			tone: hot === undefined ? undefined : ({ [hot]: 'match' } as Record<number, Tone>),
		});
		const view = (i: number, l: number, r: number, extra: Record<number, Tone> = {}) => {
			const tone: Record<number, Tone> = {};
			for (let k = 0; k < i; k++) tone[k] = 'done';
			tone[i] = 'warn';
			if (l >= 0) { tone[l] = 'active'; tone[r] = 'active'; }
			const pointers = [{ name: 'i', at: i, color: '#f5a524' }];
			if (l >= 0) pointers.push({ name: 'l', at: l, color: '#52a8ff' }, { name: 'r', at: r, color: '#a78bfa' });
			return { values: a, tone: { ...tone, ...extra }, pointers };
		};
		steps.push({
			note: `Sort first: [${raw.join(', ')}] → [${a.join(', ')}]. Equal values are now neighbours, which makes skipping duplicates easy.`,
			line: 1,
			array: { values: a },
			queue: found(),
		});
		for (let i = 0; i + 2 < n; i++) {
			if (i > 0 && a[i] === a[i - 1]) {
				steps.push({
					note: `i = ${i}: nums[i] = ${a[i]} equals the previous first number. Every triplet starting with ${a[i]} was already found. Skip.`,
					line: 5,
					array: view(i, -1, -1, { [i]: 'dim' }),
					queue: found(),
					vars: { i },
				});
				continue;
			}
			if (a[i] > 0) {
				steps.push({
					note: `nums[i] = ${a[i]} > 0: all remaining numbers are positive, no triplet can reach 0. Stop.`,
					line: 6,
					array: view(i, -1, -1),
					queue: found(),
					vars: { i },
				});
				break;
			}
			let l = i + 1, r = n - 1;
			steps.push({
				note: `Fix nums[i] = ${a[i]}. Now look for a pair in i+1 … ${n - 1} that sums to ${-a[i]}.`,
				line: 7,
				array: view(i, l, r),
				queue: found(),
				vars: { i, l, r, need: -a[i] },
			});
			while (l < r) {
				const sum = a[i] + a[l] + a[r];
				if (sum < 0) {
					steps.push({
						note: `${a[i]} + ${a[l]} + ${a[r]} = ${sum} < 0. Need a bigger sum: l++.`,
						line: 10,
						array: view(i, l, r),
						queue: found(),
						vars: { i, l, r, sum },
					});
					l++;
				} else if (sum > 0) {
					steps.push({
						note: `${a[i]} + ${a[l]} + ${a[r]} = ${sum} > 0. Need a smaller sum: r--.`,
						line: 11,
						array: view(i, l, r),
						queue: found(),
						vars: { i, l, r, sum },
					});
					r--;
				} else {
					res.push(`[${a[i]},${a[l]},${a[r]}]`);
					steps.push({
						note: `${a[i]} + ${a[l]} + ${a[r]} = 0. Record [${a[i]}, ${a[l]}, ${a[r]}], then move both pointers.`,
						line: 13,
						array: view(i, l, r, { [i]: 'match', [l]: 'match', [r]: 'match' }),
						queue: found(res.length - 1),
						vars: { i, l, r, sum },
						result: `${res.length} triplet${res.length === 1 ? '' : 's'}`,
					});
					l++;
					r--;
					let skipped = 0;
					while (l < r && a[l] === a[l - 1]) { l++; skipped++; }
					while (l < r && a[r] === a[r + 1]) { r--; skipped++; }
					if (skipped > 0) {
						steps.push({
							note: `Skipped ${skipped} duplicate value${skipped === 1 ? '' : 's'} next to the ones just used, so the same triplet is not recorded twice.`,
							line: 16,
							array: view(i, l, r),
							queue: found(),
							vars: { i, l, r },
						});
					}
				}
			}
		}
		steps.push({
			note: res.length ? `Done. ${res.length} unique triplet${res.length === 1 ? '' : 's'}.` : 'Done. No triplet sums to 0.',
			line: 21,
			array: { values: a },
			queue: found(),
			result: res.length ? res.join(' ') : '[]',
		});
		return steps;
	},
};
