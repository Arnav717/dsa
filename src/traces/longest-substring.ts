import type { Step, Tone, Trace } from './types';

const code = [
	'int lengthOfLongestSubstring(string s) {',
	'    vector<int> last(256, -1);   // last index of each char',
	'    int l = 0, best = 0;',
	'    for (int r = 0; r < s.size(); r++) {',
	'        if (last[s[r]] >= l)        // repeat inside the window',
	'            l = last[s[r]] + 1;     // jump past it',
	'        last[s[r]] = r;',
	'        best = max(best, r - l + 1);',
	'    }',
	'    return best;',
	'}',
];

export const longestSubstring: Trace = {
	title: 'Longest Substring Without Repeating Characters · sliding window',
	input: 'abcabcbb',
	hint: 'Any string up to 16 characters, e.g. pwwkew',
	code,
	run(input) {
		const s = input.replace(/^\s*(s\s*=\s*)?"?|"?\s*$/g, '');
		if (s.length > 16) throw new Error('keep it to 16 characters so it fits');
		const chars = [...s];
		const steps: Step[] = [];
		const last = new Map<string, number>();
		let l = 0, best = 0, bl = 0, br = -1;
		const ent = () => [...last.entries()].map(([k, v]) => [`'${k}'`, v] as [string, number]);
		steps.push({ note: 'Window [l, r] always holds distinct characters. The map remembers where each character was last seen.', line: 2, array: { values: chars }, map: { label: 'last seen', entries: [] }, vars: { l, best } , result: '0'});
		for (let r = 0; r < chars.length; r++) {
			const c = chars[r];
			const prev = last.get(c) ?? -1;
			const tone: Record<number, Tone> = {};
			let moved = false;
			if (prev >= l) {
				for (let k = l; k < r; k++) tone[k] = 'window';
				tone[prev] = 'bad';
				tone[r] = 'active';
				steps.push({
					note: `r = ${r}: '${c}' was last seen at ${prev}, which is inside the window (≥ l = ${l}). Repeat!`,
					line: 4,
					array: { values: chars, tone, window: [l, r - 1], pointers: [{ name: 'l', at: l }, { name: 'r', at: r, color: '#f5a524' }] },
					map: { label: 'last seen', entries: ent(), hot: `'${c}'` },
					vars: { l, r, best }, result: String(best),
				});
				l = prev + 1;
				moved = true;
			} else if (prev >= 0) {
				steps.push({
					note: `r = ${r}: '${c}' was seen at ${prev}, but that is left of l = ${l}, outside the window. Not a repeat; l stays.`,
					line: 4,
					array: { values: chars, tone: { [prev]: 'warn', [r]: 'active' }, window: [l, r - 1], pointers: [{ name: 'l', at: l }, { name: 'r', at: r, color: '#f5a524' }] },
					map: { label: 'last seen', entries: ent(), hot: `'${c}'` },
					vars: { l, r, best }, result: String(best),
				});
			}
			last.set(c, r);
			const len = r - l + 1;
			if (len > best) { best = len; bl = l; br = r; }
			const t2: Record<number, 'window'> = {};
			for (let k = l; k <= r; k++) t2[k] = 'window';
			steps.push({
				note: `${moved ? `Move l to ${l} (just past the old '${c}'). ` : ''}Window "${chars.slice(l, r + 1).join('')}" has length ${len}. best = ${best}.`,
				line: 7,
				array: { values: chars, tone: t2, window: [l, r], pointers: [{ name: 'l', at: l }, { name: 'r', at: r, color: '#f5a524' }] },
				map: { label: 'last seen', entries: ent(), hot: `'${c}'` },
				vars: { l, r, len, best }, result: String(best),
			});
		}
		const t3: Record<number, 'match'> = {};
		for (let k = bl; k <= br; k++) t3[k] = 'match';
		steps.push({ note: chars.length ? `Done. Longest window: "${chars.slice(bl, br + 1).join('')}", length ${best}.` : 'Empty string: answer 0.', line: 9, array: { values: chars, tone: t3 }, vars: { best }, result: String(best) });
		return steps;
	},
};
