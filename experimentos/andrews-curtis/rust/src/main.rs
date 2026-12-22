//! Busqueda greedy para Andrews-Curtis (2 generadores), copia fiel de ac_search.py.
//! Uso: ac_motor MAX_NODOS MAX_LARGO [HILOS] < casos > resultados
//! Entrada por linea:  id;r1;r2        (enteros separados por espacios)
//! Salida por linea:   id;nodos;segundos;movimientos  ("-" si no resolvio)

use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashSet};
use std::io::{BufRead, Write};
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::Mutex;
use std::time::Instant;

type Word = Vec<i8>;
type Rels = [Word; 2];

#[derive(Clone, Copy)]
enum Move {
    Mul(u8, u8, i8),
    Conj(u8, i8),
}

fn reduce_into(out: &mut Word, w: impl Iterator<Item = i8>) {
    for a in w {
        if out.last() == Some(&-a) {
            out.pop();
        } else {
            out.push(a);
        }
    }
}

fn inverse(w: &[i8]) -> Word {
    w.iter().rev().map(|a| -a).collect()
}

fn apply(rels: &Rels, m: Move) -> Rels {
    let mut new = rels.clone();
    match m {
        Move::Mul(i, j, s) => {
            let (i, j) = (i as usize, j as usize);
            let mut out = Vec::with_capacity(rels[i].len() + rels[j].len());
            reduce_into(&mut out, rels[i].iter().copied());
            if s == 1 {
                reduce_into(&mut out, rels[j].iter().copied());
            } else {
                reduce_into(&mut out, rels[j].iter().rev().map(|a| -a));
            }
            new[i] = out;
        }
        Move::Conj(i, g) => {
            let i = i as usize;
            let mut out = Vec::with_capacity(rels[i].len() + 2);
            let w = std::iter::once(g).chain(rels[i].iter().copied()).chain(std::iter::once(-g));
            reduce_into(&mut out, w);
            new[i] = out;
        }
    }
    new
}

fn cyclic_moves(mut rels: Rels, i: usize, moves: &mut Vec<Move>) -> Rels {
    while rels[i].len() >= 2 && rels[i][0] == -rels[i][rels[i].len() - 1] {
        let m = Move::Conj(i as u8, -rels[i][0]);
        rels = apply(&rels, m);
        moves.push(m);
    }
    rels
}

fn rotations(rels: &Rels, i: usize) -> Vec<(Rels, Vec<Move>)> {
    let mut out = Vec::new();
    let mut cur = rels.clone();
    let mut moves = Vec::new();
    for _ in 0..cur[i].len().max(1) {
        out.push((cur.clone(), moves.clone()));
        if cur[i].is_empty() {
            break;
        }
        let m = Move::Conj(i as u8, -cur[i][0]);
        cur = apply(&cur, m);
        moves.push(m);
    }
    out
}

/// Minimo entre las rotaciones de w y de su inverso.
fn canon(w: &[i8]) -> Word {
    let inv = inverse(w);
    let n = w.len();
    let mut best: (&[i8], usize) = (w, 0);
    for v in [w, &inv[..]] {
        for k in 0..n {
            let a = v[k..].iter().chain(&v[..k]);
            let b = best.0[best.1..].iter().chain(&best.0[..best.1]);
            if a.lt(b) {
                best = (v, k);
            }
        }
    }
    best.0[best.1..].iter().chain(&best.0[..best.1]).copied().collect()
}

/// Clave canonica empaquetada: los dos relatores ordenados, separados por 0.
fn key(rels: &Rels) -> Box<[i8]> {
    let (mut a, mut b) = (canon(&rels[0]), canon(&rels[1]));
    if b < a {
        std::mem::swap(&mut a, &mut b);
    }
    a.push(0);
    a.extend_from_slice(&b);
    a.into_boxed_slice()
}

fn cyclic_single(w: &[i8]) -> Option<i8> {
    let (mut a, mut b) = (0, w.len());
    while b - a >= 2 && w[a] == -w[b - 1] {
        a += 1;
        b -= 1;
    }
    (b - a == 1).then(|| w[a].abs())
}

fn is_trivial(rels: &Rels) -> bool {
    matches!(
        (cyclic_single(&rels[0]), cyclic_single(&rels[1])),
        (Some(x), Some(y)) if x != y
    )
}

struct Node {
    rels: Rels,
    parent: usize,
    moves: Vec<Move>,
}

fn path(nodes: &[Node], mut at: usize) -> Vec<Move> {
    let mut parts = Vec::new();
    loop {
        parts.push(&nodes[at].moves);
        if at == 0 {
            break;
        }
        at = nodes[at].parent;
    }
    parts.iter().rev().flat_map(|p| p.iter().copied()).collect()
}

fn search(start: Rels, max_nodes: usize, max_len: usize) -> (Option<Vec<Move>>, usize) {
    let mut prefix = Vec::new();
    let mut rels = start;
    for i in 0..2 {
        let mut r = Vec::with_capacity(rels[i].len());
        reduce_into(&mut r, rels[i].iter().copied());
        rels[i] = r;
    }
    for i in 0..2 {
        rels = cyclic_moves(rels, i, &mut prefix);
    }
    let mut visited = HashSet::new();
    visited.insert(key(&rels));
    let mut heap = BinaryHeap::new();
    heap.push(Reverse((rels[0].len() + rels[1].len(), 0usize)));
    let mut nodes = vec![Node { rels, parent: 0, moves: prefix }];
    let mut expanded = 0;

    while expanded < max_nodes {
        let Some(Reverse((_, at))) = heap.pop() else { break };
        let rels = nodes[at].rels.clone();
        if is_trivial(&rels) {
            return (Some(path(&nodes, at)), expanded);
        }
        expanded += 1;
        let mut seen: HashSet<Rels> = HashSet::new();
        for i in 0..2 {
            let j = 1 - i;
            for (base_i, mi) in rotations(&rels, i) {
                for (base, mj) in rotations(&base_i, j) {
                    for s in [1i8, -1] {
                        let m = Move::Mul(i as u8, j as u8, s);
                        let mut red = Vec::new();
                        let new = cyclic_moves(apply(&base, m), i, &mut red);
                        if new[i].len() > max_len || !seen.insert(new.clone()) {
                            continue;
                        }
                        if !visited.insert(key(&new)) {
                            continue;
                        }
                        let mut moves = mi.clone();
                        moves.extend_from_slice(&mj);
                        moves.push(m);
                        moves.extend(red);
                        let score = new[0].len() + new[1].len();
                        let done = is_trivial(&new);
                        nodes.push(Node { rels: new, parent: at, moves });
                        let idx = nodes.len() - 1;
                        if done {
                            return (Some(path(&nodes, idx)), expanded);
                        }
                        heap.push(Reverse((score, idx)));
                    }
                }
            }
        }
    }
    (None, expanded)
}

fn word(s: &str) -> Word {
    s.split_whitespace().map(|x| x.parse().expect("entero")).collect()
}

fn show(moves: &[Move]) -> String {
    moves
        .iter()
        .map(|m| match *m {
            Move::Mul(i, j, s) => format!("m {i} {j} {s}"),
            Move::Conj(i, g) => format!("c {i} {g}"),
        })
        .collect::<Vec<_>>()
        .join(",")
}

fn main() {
    let args: Vec<usize> = std::env::args().skip(1).map(|a| a.parse().expect("numero")).collect();
    assert!(args.len() >= 2, "uso: ac_motor MAX_NODOS MAX_LARGO [HILOS]");
    let threads = args.get(2).copied().unwrap_or(4);
    let cases: Vec<(String, Rels)> = std::io::stdin()
        .lock()
        .lines()
        .map(|l| {
            let l = l.expect("lectura");
            let p: Vec<&str> = l.split(';').collect();
            (p[0].to_string(), [word(p[1]), word(p[2])])
        })
        .collect();
    let next = AtomicUsize::new(0);
    let out = Mutex::new(std::io::stdout());
    std::thread::scope(|sc| {
        for _ in 0..threads {
            sc.spawn(|| loop {
                let k = next.fetch_add(1, Ordering::Relaxed);
                let Some((id, rels)) = cases.get(k) else { break };
                let t = Instant::now();
                let (moves, expanded) = search(rels.clone(), args[0], args[1]);
                let secs = t.elapsed().as_secs_f64();
                let text = moves.map_or("-".to_string(), |m| show(&m));
                let mut o = out.lock().unwrap();
                writeln!(o, "{id};{expanded};{secs:.4};{text}").unwrap();
                o.flush().unwrap();
            });
        }
    });
}
