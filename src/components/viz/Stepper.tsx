import { useEffect, useMemo, useRef, useState } from 'react';
import { TRACES } from '../../traces';
import type { ArrayState, BarsState, GridState, ListState, Step, Tone } from '../../traces/types';

const TONE: Record<Tone, { bg: string; bd: string; fg: string }> = {
	active: { bg: '#52a8ff26', bd: '#52a8ff', fg: '#ededed' },
	window: { bg: '#a78bfa1f', bd: '#a78bfa', fg: '#ededed' },
	match: { bg: '#45c46b26', bd: '#45c46b', fg: '#ededed' },
	done: { bg: '#1a1a1a', bd: '#363636', fg: '#737373' },
	dim: { bg: 'transparent', bd: '#262626', fg: '#5c5c5c' },
	bad: { bg: '#ff616626', bd: '#ff6166', fg: '#ededed' },
	warn: { bg: '#f5a52426', bd: '#f5a524', fg: '#ededed' },
};
const PTR_COLORS = ['#52a8ff', '#f5a524', '#45c46b', '#a78bfa', '#ff6166', '#2fc3d6'];
const CELL = 42;

function ArrayView({ a }: { a: ArrayState }) {
	const n = a.values.length;
	const ptrs = a.pointers ?? [];
	// stack pointer labels that share an index
	const byIdx = new Map<number, { name: string; color: string }[]>();
	ptrs.forEach((p, k) => {
		if (p.at < 0 || p.at > n) return;
		const list = byIdx.get(p.at) ?? [];
		list.push({ name: p.name, color: p.color ?? PTR_COLORS[k % PTR_COLORS.length] });
		byIdx.set(p.at, list);
	});
	const rows = Math.max(1, ...[...byIdx.values()].map((l) => l.length));
	return (
		<div className="dv-block">
			{a.label && <div className="dv-label">{a.label}</div>}
			<div className="dv-scroll">
				<div style={{ display: 'inline-grid', gridTemplateColumns: `repeat(${Math.max(n, 1)}, ${CELL}px)`, gap: 4 }}>
					{a.values.map((v, i) => {
						const t = a.tone?.[i];
						const s = t ? TONE[t] : { bg: 'var(--sd-bg)', bd: 'var(--sd-line-strong)', fg: '#d4d4d4' };
						const inWin = a.window && i >= a.window[0] && i <= a.window[1];
						return (
							<div key={i} style={{ display: 'flex', flexDirection: 'column', alignItems: 'center', gap: 3 }}>
								<div
									className="dv-cell"
									style={{
										background: s.bg,
										borderColor: s.bd,
										color: s.fg,
										boxShadow: inWin ? 'inset 0 -3px 0 #a78bfa' : undefined,
									}}
								>
									{String(v)}
								</div>
								<span className="dv-idx">{i}</span>
							</div>
						);
					})}
					{n === 0 && <div className="dv-idx">(empty)</div>}
				</div>
				{ptrs.length > 0 && (
					<div
						style={{
							display: 'grid',
							gridTemplateColumns: `repeat(${n + 1}, ${CELL}px)`,
							columnGap: 4,
							height: rows * 18 + 14,
						}}
					>
						{Array.from({ length: n + 1 }, (_, i) => (
							<div key={i} style={{ display: 'flex', flexDirection: 'column', alignItems: 'center' }}>
								{(byIdx.get(i) ?? []).map((p, k) => (
									<span key={p.name} className="dv-ptr" style={{ color: p.color }}>
										{k === 0 ? '▲ ' : ''}
										{p.name}
									</span>
								))}
							</div>
						))}
					</div>
				)}
			</div>
		</div>
	);
}

function BarsView({ b }: { b: BarsState }) {
	const n = b.heights.length;
	const top = Math.max(1, ...b.heights.map((h, i) => h + (b.fill?.[i] ?? 0)));
	const unit = Math.min(26, 150 / top);
	const W = 34;
	const H = top * unit;
	const ptrs = b.pointers ?? [];
	return (
		<div className="dv-block dv-scroll">
			<svg width={n * W + 8} height={H + 52} style={{ display: 'block' }}>
				{b.heights.map((h, i) => {
					const f = b.fill?.[i] ?? 0;
					const t = b.tone?.[i];
					const x = 4 + i * W;
					return (
						<g key={i}>
							{f > 0 && (
								<rect x={x} y={H - (h + f) * unit + 4} width={W - 4} height={f * unit} fill="#52a8ff33" stroke="#52a8ff" strokeWidth={1} style={{ transition: 'all .25s' }} />
							)}
							<rect
								x={x}
								y={H - h * unit + 4}
								width={W - 4}
								height={h * unit}
								fill={t ? TONE[t].bg : '#2a2a2a'}
								stroke={t ? TONE[t].bd : '#4d4d4d'}
								style={{ transition: 'all .25s' }}
							/>
							<text x={x + (W - 4) / 2} y={H + 18} textAnchor="middle" className="dv-svgtext">
								{h}
							</text>
							{ptrs
								.filter((p) => p.at === i)
								.map((p, k) => (
									<text key={p.name} x={x + (W - 4) / 2} y={H + 34 + k * 13} textAnchor="middle" className="dv-svgptr" fill={p.color ?? PTR_COLORS[ptrs.indexOf(p) % PTR_COLORS.length]}>
										{p.name}
									</text>
								))}
						</g>
					);
				})}
				<line x1={0} x2={n * W + 8} y1={H + 4} y2={H + 4} stroke="#363636" />
			</svg>
		</div>
	);
}

function GridView({ g }: { g: GridState }) {
	const cols = g.cells[0]?.length ?? 0;
	return (
		<div className="dv-block">
			<div className="dv-scroll">
				<div style={{ display: 'inline-grid', gridTemplateColumns: `repeat(${cols}, ${CELL}px)`, gap: 4 }}>
					{g.cells.flatMap((row, r) =>
						row.map((v, c) => {
							const [bg, label] = g.palette[v] ?? ['var(--sd-bg)', String(v)];
							const t = g.tone?.[`${r},${c}`];
							return (
								<div
									key={`${r},${c}`}
									className="dv-cell"
									title={`(${r}, ${c})`}
									style={{
										background: bg,
										borderColor: t ? TONE[t].bd : 'var(--sd-line-strong)',
										borderWidth: t ? 2 : 1,
										fontSize: 18,
									}}
								>
									{label}
								</div>
							);
						}),
					)}
				</div>
			</div>
			{g.legend && (
				<div className="dv-legend">
					{g.legend.map((l) => (
						<span key={l.label}>
							<i style={{ background: l.color }} /> {l.label}
						</span>
					))}
				</div>
			)}
		</div>
	);
}

function StackView({ s }: { s: ListState }) {
	return (
		<div className="dv-block">
			<div className="dv-label">{s.label} (top ↑)</div>
			<div className="dv-stack">
				{s.items.length === 0 && <div className="dv-idx">empty</div>}
				{s.items
					.map((v, i) => ({ v, i }))
					.reverse()
					.map(({ v, i }) => {
						const t = s.tone?.[i];
						return (
							<div key={i} className="dv-cell dv-wide" style={t ? { background: TONE[t].bg, borderColor: TONE[t].bd } : undefined}>
								{String(v)}
							</div>
						);
					})}
			</div>
		</div>
	);
}

function QueueView({ q }: { q: ListState }) {
	return (
		<div className="dv-block">
			<div className="dv-label">{q.label} (front →)</div>
			<div className="dv-scroll">
				<div style={{ display: 'flex', gap: 4, minHeight: CELL }}>
					{q.items.length === 0 && <div className="dv-idx" style={{ alignSelf: 'center' }}>empty</div>}
					{q.items.map((v, i) => {
						const t = q.tone?.[i];
						return (
							<div key={i} className="dv-cell dv-wide" style={t ? { background: TONE[t].bg, borderColor: TONE[t].bd } : undefined}>
								{String(v)}
							</div>
						);
					})}
				</div>
			</div>
		</div>
	);
}

function MapView({ m }: { m: NonNullable<Step['map']> }) {
	return (
		<div className="dv-block">
			<div className="dv-label">{m.label}</div>
			<div className="dv-map">
				{m.entries.length === 0 && <span className="dv-idx">empty</span>}
				{m.entries.map(([k, v]) => (
					<span key={k} className="dv-kv" style={m.hot === k ? { borderColor: '#45c46b', background: '#45c46b1f' } : undefined}>
						<b>{k}</b>
						<span>→</span>
						{String(v)}
					</span>
				))}
			</div>
		</div>
	);
}

export default function Stepper({ trace, input: initial }: { trace: string; input?: string }) {
	const T = TRACES[trace];
	const [text, setText] = useState(initial ?? T?.input ?? '');
	const [applied, setApplied] = useState(text);
	const [i, setI] = useState(0);
	const [playing, setPlaying] = useState(false);
	const [speed, setSpeed] = useState(900);
	const codeRef = useRef<HTMLDivElement>(null);

	const { steps, error } = useMemo(() => {
		if (!T) return { steps: [] as Step[], error: `unknown trace "${trace}"` };
		try {
			const s = T.run(applied);
			return { steps: s, error: s.length ? '' : 'nothing to show' };
		} catch (e) {
			return { steps: [] as Step[], error: (e as Error).message };
		}
	}, [T, applied, trace]);

	useEffect(() => setI(0), [steps]);
	useEffect(() => {
		if (!playing) return;
		if (i >= steps.length - 1) {
			setPlaying(false);
			return;
		}
		const id = setTimeout(() => setI((x) => x + 1), speed);
		return () => clearTimeout(id);
	}, [playing, i, steps.length, speed]);

	const step = steps[Math.min(i, steps.length - 1)];
	useEffect(() => {
		const el = codeRef.current?.querySelector<HTMLElement>('[data-hot="1"]');
		const box = codeRef.current;
		if (el && box) {
			const top = el.offsetTop - box.clientHeight / 2 + el.clientHeight / 2;
			box.scrollTo({ top, behavior: 'smooth' });
		}
	}, [step?.line]);

	if (!T) return <div className="viz">Missing trace: {trace}</div>;
	const last = steps.length - 1;
	const go = (n: number) => {
		setPlaying(false);
		setI(Math.max(0, Math.min(last, n)));
	};

	return (
		<div className="viz dv not-content">
			<div className="viz-head">
				<span>{T.title}</span>
				<span>{steps.length ? `step ${i + 1} / ${steps.length}` : ''}</span>
			</div>
			<form
				className="dv-input"
				onSubmit={(e) => {
					e.preventDefault();
					setPlaying(false);
					setApplied(text);
				}}
			>
				<input type="text" value={text} onChange={(e) => setText(e.target.value)} aria-label="Input" spellCheck={false} />
				<button type="submit">Run</button>
				<button
					type="button"
					onClick={() => {
						setText(T.input);
						setApplied(T.input);
					}}
					title="Reset to the example"
				>
					Reset
				</button>
			</form>
			<div className="dv-hint">{T.hint}</div>
			{error ? (
				<div className="viz-body dv-error">{error}</div>
			) : (
				<div className={T.code ? 'dv-split' : undefined}>
					<div className="viz-body dv-stage">
						{step.result !== undefined && (
							<div className="dv-result">
								answer <b>{step.result}</b>
							</div>
						)}
						{step.array && <ArrayView a={step.array} />}
						{step.array2 && <ArrayView a={step.array2} />}
						{step.bars && <BarsView b={step.bars} />}
						{step.grid && <GridView g={step.grid} />}
						<div className="dv-side">
							{step.stack && <StackView s={step.stack} />}
							{step.queue && <QueueView q={step.queue} />}
							{step.map && <MapView m={step.map} />}
						</div>
						{step.vars && (
							<div className="dv-vars">
								{Object.entries(step.vars).map(([k, v]) => (
									<span key={k}>
										<b>{k}</b> = {String(v)}
									</span>
								))}
							</div>
						)}
					</div>
					{T.code && (
						<div className="dv-code" ref={codeRef}>
							{T.code.map((ln, k) => (
								<div key={k} data-hot={k === step.line ? '1' : undefined} className={k === step.line ? 'hot' : undefined}>
									<span className="ln">{k + 1}</span>
									{ln || ' '}
								</div>
							))}
						</div>
					)}
				</div>
			)}
			<div className="viz-foot dv-foot">
				<div className="dv-note">{step?.note}</div>
				<div className="row dv-controls">
					<button type="button" onClick={() => go(0)} disabled={!steps.length || i === 0} aria-label="First step">
						«
					</button>
					<button type="button" onClick={() => go(i - 1)} disabled={!steps.length || i === 0}>
						← Prev
					</button>
					<button
						type="button"
						className="primary"
						disabled={!steps.length}
						onClick={() => {
							if (i >= last) setI(0);
							setPlaying((p) => !p);
						}}
					>
						{playing ? 'Pause' : i >= last && steps.length > 1 ? 'Replay' : 'Play'}
					</button>
					<button type="button" onClick={() => go(i + 1)} disabled={!steps.length || i >= last}>
						Next →
					</button>
					<button type="button" onClick={() => go(last)} disabled={!steps.length || i >= last} aria-label="Last step">
						»
					</button>
					<label className="hint" style={{ display: 'flex', alignItems: 'center', gap: 6, marginLeft: 'auto' }}>
						speed
						<input type="range" min={150} max={1800} step={50} value={1950 - speed} onChange={(e) => setSpeed(1950 - Number(e.target.value))} />
					</label>
				</div>
				{steps.length > 1 && (
					<input
						className="dv-scrub"
						type="range"
						min={0}
						max={last}
						value={i}
						onChange={(e) => go(Number(e.target.value))}
						aria-label="Scrub steps"
					/>
				)}
			</div>
		</div>
	);
}
