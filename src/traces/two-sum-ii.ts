import { cap, need, parseArgs, parseIntArray, type Step, type Tone, type Trace } from './types';

const code = [
	'vector<int> twoSum(vector<int>& numbers, int target) {',
	'    int l = 0, r = numbers.size() - 1;',
	'    while (l < r) {',
	'        int sum = numbers[l] + numbers[r];',
	'        if (sum == target) return {l + 1, r + 1};   // 1-indexed',
	'        if (sum < target) l++;                     // need bigger: drop the smallest',
	'        else r--;                                  // need smaller: drop the largest',
	'    }',
	'    return {};',
	'}',
];

export const twoSumII: Trace = {
	title: 'Two Sum II · two pointers on a sorted array',
	input: 'numbers = [1,3,4,6,8,11], target = 10',
	hint: 'Format: numbers = [2,7,11,15], target = 9 (sorted, up to 16 numbers)',
	code,
	run(input) {
		const a = parseArgs(input);
		const nums = cap(parseIntArray(need(a, 'numbers'), 'numbers'), 16, 'numbers');
		const target = Number(need(a, 'target'));
		if (!Number.isInteger(target)) throw new Error('target must be an integer');
		if (nums.length < 2) throw new Error('numbers: need at least 2 values');
		for (let i = 1; i < nums.length; i++)
			if (nums[i] < nums[i - 1]) throw new Error('numbers must be sorted smallest first');
		const steps: Step[] = [];
		let l = 0, r = nums.length - 1;
		const tone = (extra: Record<number, Tone> = {}) => {
			const t: Record<number, Tone> = {};
			for (let k = 0; k < nums.length; k++) if (k < l || k > r) t[k] = 'done';
			return { ...t, ...extra };
		};
		const ptrs = () => [{ name: 'l', at: l }, { name: 'r', at: r, color: '#f5a524' }];
		steps.push({
			note: `l starts at the smallest value, r at the largest. Target = ${target}.`,
			line: 1,
			array: { values: nums, pointers: ptrs(), tone: tone() },
			vars: { l, r, target },
		});
		while (l < r) {
			const sum = nums[l] + nums[r];
			const hot = { [l]: 'active', [r]: 'active' } as Record<number, Tone>;
			if (sum === target) {
				steps.push({
					note: `${nums[l]} + ${nums[r]} = ${sum} = target. Return the 1-indexed positions [${l + 1}, ${r + 1}].`,
					line: 4,
					array: { values: nums, pointers: ptrs(), tone: tone({ [l]: 'match', [r]: 'match' }) },
					vars: { l, r, sum, target },
					result: `[${l + 1}, ${r + 1}]`,
				});
				return steps;
			}
			if (sum < target) {
				steps.push({
					note: `${nums[l]} + ${nums[r]} = ${sum} < ${target}. Even the largest partner is not enough for ${nums[l]}, so drop it: l++.`,
					line: 5,
					array: { values: nums, pointers: ptrs(), tone: tone(hot) },
					vars: { l, r, sum, target },
				});
				l++;
			} else {
				steps.push({
					note: `${nums[l]} + ${nums[r]} = ${sum} > ${target}. Even the smallest partner is too much for ${nums[r]}, so drop it: r--.`,
					line: 6,
					array: { values: nums, pointers: ptrs(), tone: tone(hot) },
					vars: { l, r, sum, target },
				});
				r--;
			}
		}
		steps.push({
			note: 'l met r: no pair adds up to the target.',
			line: 8,
			array: { values: nums, tone: tone() },
			vars: { l, r, target },
			result: '[]',
		});
		return steps;
	},
};
