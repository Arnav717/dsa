/** Shared shapes for step-through visualizations. A trace turns an input into Step[]. */

export type Tone = 'active' | 'done' | 'window' | 'match' | 'dim' | 'bad' | 'warn';

export type Ptr = { name: string; at: number; color?: string };

export type ArrayState = {
	label?: string;
	values: (number | string)[];
	pointers?: Ptr[];
	/** index -> tone */
	tone?: Record<number, Tone>;
	/** inclusive window [l, r] drawn as a bracket under the cells */
	window?: [number, number];
};

export type BarsState = {
	heights: number[];
	/** water / fill drawn on top of each bar */
	fill?: number[];
	pointers?: Ptr[];
	tone?: Record<number, Tone>;
};

export type GridState = {
	cells: number[][];
	/** value -> [background, label] */
	palette: Record<number, [string, string]>;
	/** "r,c" -> tone */
	tone?: Record<string, Tone>;
	legend?: { color: string; label: string }[];
};

export type ListState = { label: string; items: (number | string)[]; tone?: Record<number, Tone> };

export type Step = {
	note: string;
	/** 0-based line in the trace's code to highlight */
	line?: number;
	vars?: Record<string, string | number | boolean>;
	array?: ArrayState;
	array2?: ArrayState;
	bars?: BarsState;
	grid?: GridState;
	/** vertical stack, top = last item */
	stack?: ListState;
	/** horizontal queue, front = first item */
	queue?: ListState;
	/** hash map / set contents */
	map?: { label: string; entries: [string, string | number][]; hot?: string };
	/** answer so far, shown prominently */
	result?: string;
};

export type Trace = {
	title: string;
	/** default input, editable by the reader */
	input: string;
	/** placeholder / help for the input box */
	hint: string;
	/** C++ lines shown next to the viz; step.line highlights one */
	code?: string[];
	/** throws Error with a readable message on bad input */
	run: (input: string) => Step[];
};

/* ---------- parsing helpers ---------- */

export function parseIntArray(s: string, name = 'array'): number[] {
	const m = s.match(/\[([^\]]*)\]/);
	const body = m ? m[1] : s;
	const parts = body.split(/[\s,]+/).filter(Boolean);
	const out = parts.map((p) => {
		const n = Number(p);
		if (!Number.isFinite(n) || !Number.isInteger(n)) throw new Error(`${name}: "${p}" is not an integer`);
		return n;
	});
	return out;
}

/** Reads `key = value` pairs, e.g. "nums = [2,7,11,15], target = 9". */
export function parseArgs(s: string): Record<string, string> {
	const out: Record<string, string> = {};
	const re = /(\w+)\s*=\s*(\[(?:[^\[\]]|\[[^\]]*\])*\]|"[^"]*"|[^,]+)/g;
	let m: RegExpExecArray | null;
	while ((m = re.exec(s))) out[m[1]] = m[2].trim();
	return out;
}

export function need(args: Record<string, string>, key: string): string {
	if (!(key in args)) throw new Error(`missing "${key} = ..."`);
	return args[key];
}

export function parseGrid(s: string): number[][] {
	const rows = [...s.matchAll(/\[([^\[\]]*)\]/g)].map((m) => parseIntArray(m[1], 'grid'));
	if (!rows.length) throw new Error('grid: write it like [[2,1,1],[1,1,0]]');
	if (rows.some((r) => r.length !== rows[0].length)) throw new Error('grid: all rows need the same length');
	return rows;
}

export function cap<T>(xs: T[], max: number, what: string): T[] {
	if (xs.length > max) throw new Error(`${what}: keep it to ${max} items so it fits on screen`);
	return xs;
}
