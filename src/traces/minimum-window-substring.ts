import { need, parseArgs, type Step, type Tone, type Trace } from './types';

const code = [
	'string minWindow(string s, string t) {',
	'    vector<int> need(128, 0), have(128, 0);',
	'    for (char c : t) need[c]++;',
	'    int required = 0;                              // distinct chars in t',
	'    for (int c = 0; c < 128; c++) if (need[c] > 0) required++;',
	'    int formed = 0, l = 0, best = INT_MAX, start = 0;',
	'    for (int r = 0; r < s.size(); r++) {',
	'        char c = s[r];',
	'        have[c]++;',
	'        if (need[c] > 0 && have[c] == need[c]) formed++;     // c just satisfied',
	'        while (formed == required) {                         // valid: shrink',
	'            if (r - l + 1 < best) { best = r - l + 1; start = l; }',
	'            char d = s[l];',
	'            have[d]--;',
	'            if (need[d] > 0 && have[d] < need[d]) formed--;  // d not satisfied now',
	'            l++;',
	'        }',
	'    }',
	'    return best == INT_MAX ? "" : s.substr(start, best);',
	'}',
];

const unq = (x: string) => x.trim().replace(/^"|"$/g, '');

export const minimumWindowSubstring: Trace = {
	title: 'Minimum Window Substring · expand until valid, shrink while valid',
	input: 's = "ADOBECODEBANC", t = "ABC"',
	hint: 'Format: s = "ADOBECODEBANC", t = "ABC". s up to 16 characters.',
	code,
	run(input) {
		const a = parseArgs(input);
		const s = [...unq(need(a, 's'))];
		const t = [...unq(need(a, 't'))];
		if (s.length > 16) throw new Error('s: keep it to 16 characters so it fits');
		if (!t.length) throw new Error('t must not be empty');
		if (t.length > 10) throw new Error('t: keep it to 10 characters');
		const needM = new Map<string, number>();
		for (const c of t) needM.set(c, (needM.get(c) ?? 0) + 1);
		const have = new Map<string, number>();
		const required = needM.size;
		const ent = () => [...needM.entries()].map(([k, v]) => [`'${k}'`, `${have.get(k) ?? 0} / ${v}`] as [string, string]);
		const label = 'have / need';
		let formed = 0, l = 0, best = Infinity, start = 0;
		const ans = () => (best === Infinity ? '""' : `"${s.slice(start, start + best).join('')}"`);
		const view = (l: number, r: number, tone: Tone, extra: Record<number, Tone> = {}) => {
			const tt: Record<number, Tone> = {};
			for (let i = l; i <= r; i++) tt[i] = tone;
			return { values: s, tone: { ...tt, ...extra }, window: r >= l ? ([l, r] as [number, number]) : undefined, pointers: [{ name: 'l', at: l }, { name: 'r', at: r, color: '#f5a524' }] };
		};
		const steps: Step[] = [];
		steps.push({ note: `Count what t needs. required = ${required} distinct characters must reach their counts. formed counts how many already do.`, line: 5, array: { values: s }, map: { label, entries: ent() }, vars: { formed, required }, result: ans() });
		for (let r = 0; r < s.length; r++) {
			const c = s[r];
			have.set(c, (have.get(c) ?? 0) + 1);
			const needed = needM.get(c) ?? 0;
			const sat = needed > 0 && have.get(c) === needed;
			if (sat) formed++;
			steps.push({
				note: `r = ${r}: add '${c}'. ${needed === 0 ? `t does not need '${c}'.` : sat ? `'${c}' now has ${needed}/${needed}: formed = ${formed}.` : `'${c}' has ${have.get(c)}/${needed}${(have.get(c) ?? 0) > needed ? ' (extra copy)' : ''}.`}${formed === required ? ' All requirements met: the window is valid.' : ''}`,
				line: 9,
				array: view(l, r, 'window', { [r]: 'active' }),
				map: { label, entries: ent(), hot: needed ? `'${c}'` : undefined },
				vars: { l, r, formed, required, best: best === Infinity ? '∞' : best },
				result: ans(),
			});
			while (formed === required) {
				const len = r - l + 1;
				const rec = len < best;
				if (rec) { best = len; start = l; }
				const d = s[l];
				steps.push({
					note: `Valid window "${s.slice(l, r + 1).join('')}" (length ${len}). ${rec ? `Shortest so far: record it.` : `Not shorter than ${best}.`} Try dropping '${d}' from the left.`,
					line: 11,
					array: view(l, r, 'match'),
					map: { label, entries: ent() },
					vars: { l, r, formed, required, best },
					result: ans(),
				});
				have.set(d, (have.get(d) ?? 0) - 1);
				const nd = needM.get(d) ?? 0;
				const broke = nd > 0 && (have.get(d) ?? 0) < nd;
				if (broke) formed--;
				l++;
				steps.push({
					note: broke ? `Dropped '${d}': now only ${have.get(d)}/${nd}. formed = ${formed}, window invalid, go back to expanding.` : `Dropped '${d}': ${nd ? `still ${have.get(d)}/${nd}` : 'not needed'}. Still valid, keep shrinking.`,
					line: 14,
					array: view(l, r, broke ? 'window' : 'match', { [l - 1]: broke ? 'bad' : 'dim' }),
					map: { label, entries: ent(), hot: nd ? `'${d}'` : undefined },
					vars: { l, r, formed, required, best },
					result: ans(),
				});
			}
		}
		const tt: Record<number, Tone> = {};
		if (best !== Infinity) for (let i = start; i < start + best; i++) tt[i] = 'match';
		steps.push({ note: best === Infinity ? 'No window contains all of t. Return "".' : `Done. Answer ${ans()}, starting at ${start}.`, line: 18, array: { values: s, tone: tt }, map: { label, entries: ent() }, vars: { start, best: best === Infinity ? '∞' : best }, result: ans() });
		return steps;
	},
};
