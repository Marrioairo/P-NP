//! Orbita de A(a, b) para la maquina BB(6) 8084.
//!
//! Idea: con S = a + b, cada visita normal hace a -> 2a (mod S) mas una
//! constante chica, y S crece 3 o 4. Por eso k visitas dependen solo de los k
//! primeros bits de a/S y de dos paridades. Se avanzan 36 (o 24) visitas con
//! una division y tablas de 12 bits.
//!
//! Por que es exacto. Sea 2^k a = q S + r con 0 <= r < S. Si a_i es el valor
//! real tras i visitas e y_i = 2^i a mod S, entonces |a_i - y_i| <= 4 * 2^i
//! y S_i - S <= 4i. Si 16*2^k <= r <= S - 16*2^k, ningun y_i (i < k) esta
//! a menos de 16*2^i de S/2, ni a menos de 16*2^i de 0 o de S. Con eso las
//! comparaciones a_i >= b_i salen de los bits de q y ningun caso especial
//! (b <= 3, 1 <= b - a <= 3) puede ocurrir dentro del bloque. Si r no cumple,
//! se avanza de una en una con las reglas completas.

use std::io::Write;
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::Mutex;

mod simd;

type I = i64;

/// Una visita con las reglas completas. None = se detiene.
/// Devuelve (a', b', pasos).
#[inline(always)]
fn regla(a: I, b: I) -> Option<(I, I, u128)> {
    let (x, y) = (a as u128, b as u128);
    if b == 3 {
        return None;
    }
    if b == 2 {
        return Some((a - 3, 7, 25));
    }
    if a >= b {
        return Some((a - b + 1, 2 * b + 3, 2 * y * y + y + 5));
    }
    let q = 2 * x * x;
    match b - a {
        1 => Some((4, 2 * a + 4, q + 5 * x + 7)),
        2 => Some((1, 2 * a + 7, q + 9 * x + 23)),
        3 if a & 1 == 1 => Some((2 * a + 1, 9, q + 12 * x + 39)),
        _ if a & 1 == 0 => Some((2 * a + 4, b - a - 1, q + 12 * x - 1)),
        _ => Some((2 * a + 3, b - a, q + 12 * x + 13)),
    }
}

const K: usize = 12;

/// Efecto de 12 visitas normales: a' = 2^12 a - bits*S + c, S' = S + s.
#[derive(Clone, Copy, Default)]
struct Salto {
    c: i32,
    s: i16,
    /// paridades (a impar) + 2*(b impar) al terminar, ya multiplicado por 4096
    sig: i16,
}

/// Pasos de esas 12 visitas como forma cuadratica en (a, S).
#[derive(Clone, Copy, Default)]
struct Forma {
    aa: i64,
    asu: i64,
    ss: i64,
    a: i64,
    s: i64,
    u: i64,
}

fn tablas() -> (Vec<Salto>, Vec<Forma>) {
    let n = 4 << K;
    let (mut t, mut f) = (vec![Salto::default(); n], vec![Forma::default(); n]);
    for par in 0..4usize {
        for bits in 0..(1usize << K) {
            // a_i = p a + q S + c ; S_i = S + d
            let (mut p, mut q, mut c, mut d) = (1i64, 0i64, 0i64, 0i64);
            let (mut pa, mut pb) = (par & 1, par >> 1);
            let mut w = Forma::default();
            for i in 0..K {
                let uno = bits >> (K - 1 - i) & 1 == 1;
                // m = min(a_i, b_i); dT = 2 m^2 + l m + e
                let (mp, mq, mc, l, e);
                if uno {
                    (mp, mq, mc, l, e) = (-p, 1 - q, d - c, 1, 5);
                } else {
                    (mp, mq, mc, l, e) = (p, q, c, 12, if pa == 0 { -1 } else { 13 });
                }
                w.aa += 2 * mp * mp;
                w.asu += 4 * mp * mq;
                w.ss += 2 * mq * mq;
                w.a += 4 * mp * mc + l * mp;
                w.s += 4 * mq * mc + l * mq;
                w.u += 2 * mc * mc + l * mc + e;
                if uno {
                    // a' = 2a - S + 1, b' = 2b + 3
                    (p, q, c) = (2 * p, 2 * q - 1, 2 * c - d + 1);
                    d += 4;
                    pa = (pa + pb + 1) & 1;
                    pb = 1;
                } else if pa == 0 {
                    (p, q, c) = (2 * p, 2 * q, 2 * c + 4);
                    d += 3;
                    pb ^= 1;
                } else {
                    (p, q, c) = (2 * p, 2 * q, 2 * c + 3);
                    d += 3;
                    pb ^= 1;
                }
            }
            assert_eq!((p, q), (1 << K, -(bits as i64)));
            let j = par << K | bits;
            t[j] = Salto { c: c as i32, s: d as i16, sig: ((pa | pb << 1) << K) as i16 };
            f[j] = w;
        }
    }
    (t, f)
}

#[inline(always)]
fn pasos(f: &Forma, a: I, s: I) -> u128 {
    // Aritmetica modulo 2^128: la suma real es menor que 2^128 para S < 2^60.
    let (x, y) = (a as i128, s as i128);
    let v = x.wrapping_mul(x.wrapping_mul(f.aa as i128).wrapping_add(y.wrapping_mul(f.asu as i128)))
        .wrapping_add(y.wrapping_mul(y).wrapping_mul(f.ss as i128))
        .wrapping_add(x.wrapping_mul(f.a as i128))
        .wrapping_add(y.wrapping_mul(f.s as i128))
        .wrapping_add(f.u as i128);
    v as u128
}

#[derive(Clone, Default)]
struct Tramo {
    n: usize,
    i: u64,
    fin: u64,
    /// el tramo completo llega hasta aqui; `fin` es el siguiente guardado
    meta: u64,
    a: I,
    b: I,
    ini: (u64, I, I),
    lo: u128,
    hi: u128,
    cerca: Vec<(u64, I, I)>,
    alto: bool,
    sueltas: u64,
}

impl Tramo {
    #[inline(always)]
    fn sumar(&mut self, t: u128) {
        let (l, c) = self.lo.overflowing_add(t);
        self.lo = l;
        self.hi += c as u128;
    }

    /// Una visita suelta. Falso si el tramo termino.
    fn suelta(&mut self) -> bool {
        if self.i == self.fin || self.alto {
            return false;
        }
        self.sueltas += 1;
        let g = self.b - self.a;
        if (1..=8).contains(&g) {
            self.cerca.push((self.i, self.a, self.b));
        }
        match regla(self.a, self.b) {
            None => {
                self.sumar(11);
                self.alto = true;
                return false;
            }
            Some((a, b, t)) => {
                (self.a, self.b) = (a, b);
                self.sumar(t);
                self.i += 1;
            }
        }
        true
    }

    /// Bloque de 12*P visitas; falso si el margen no alcanza.
    #[inline(always)]
    fn bloque<const P: usize, const T: bool>(&mut self, t: &[Salto], f: &[Forma]) -> bool {
        let k = P * K;
        let s0 = self.a + self.b;
        let m = 16i64 << k;
        if self.i + k as u64 > self.fin {
            return false;
        }
        // q aproximado en coma flotante; r se calcula exacto y se comprueba.
        let q = (self.a as f64 * (1u64 << k) as f64 / s0 as f64) as i64;
        let r = (self.a << k).wrapping_sub(q.wrapping_mul(s0));
        if r < m || r > s0 - m {
            return false;
        }
        let (mut a, mut s) = (self.a, s0);
        let mut par = ((self.a & 1 | (self.b & 1) << 1) << K) as usize;
        for j in 0..P {
            let bits = (q >> (K * (P - 1 - j)) & ((1 << K) - 1)) as usize;
            let x = t[(par | bits) & ((4 << K) - 1)];
            if T {
                let dt = pasos(&f[(par | bits) & ((4 << K) - 1)], a, s);
                self.sumar(dt);
            }
            a = (a << K).wrapping_sub((bits as i64).wrapping_mul(s)).wrapping_add(x.c as i64);
            s += x.s as i64;
            par = x.sig as usize;
        }
        self.a = a;
        self.b = s - a;
        self.i += k as u64;
        true
    }

    #[inline(always)]
    fn avanzar<const T: bool>(&mut self, t: &[Salto], f: &[Forma]) -> bool {
        let s = self.a + self.b;
        if s >= 1 << 42 && self.bloque::<3, T>(t, f) {
            return true;
        }
        if s >= 1 << 30 && self.bloque::<2, T>(t, f) {
            return true;
        }
        self.suelta()
    }
}

/// u256 (hi, lo) a decimal.
fn dec(hi: u128, lo: u128) -> String {
    let mut w: Vec<u64> = vec![(hi >> 64) as u64, hi as u64, (lo >> 64) as u64, lo as u64];
    let mut out = Vec::new();
    while w.iter().any(|&x| x != 0) {
        let mut r = 0u128;
        for x in w.iter_mut() {
            let v = r << 64 | *x as u128;
            *x = (v / 10) as u64;
            r = v % 10;
        }
        out.push(b'0' + r as u8);
    }
    if out.is_empty() {
        out.push(b'0');
    }
    out.reverse();
    String::from_utf8(out).unwrap()
}

fn linea(z: &Tramo, con_pasos: bool) -> String {
    let cerca: Vec<String> = z.cerca.iter().map(|c| format!("[{},{},{}]", c.0, c.1, c.2)).collect();
    format!(
        "{{\"tramo\":{},\"ini\":[{},{},{}],\"fin\":[{},{},{}],\"alto\":{},\"pasos\":{},\"sueltas\":{},\"cerca\":[{}]}}",
        z.n, z.ini.0, z.ini.1, z.ini.2, z.i, z.a, z.b, z.alto,
        if con_pasos { format!("\"{}\"", dec(z.hi, z.lo)) } else { "null".into() },
        z.sueltas, cerca.join(",")
    )
}

const CARRILES: usize = 8;

/// Cada cuantas visitas se escribe una linea.
const PARCIAL: u64 = 50_000_000_000;

fn trabajar<const T: bool>(
    cola: &[Tramo], sig: &AtomicUsize, sal: &Mutex<std::fs::File>, t: &[Salto], f: &[Forma],
    col: Option<&simd::Columnas>,
) {
    // Varios tramos a la vez por hilo: mientras uno espera la division, avanza otro.
    let tomar = || cola.get(sig.fetch_add(1, Ordering::SeqCst)).cloned();
    let mut c: Vec<Tramo> = (0..CARRILES).filter_map(|_| tomar()).collect();
    while !c.is_empty() {
        let j = match col {
            Some(col) if c.len() == CARRILES => unsafe { simd::correr::<T>(&mut c, t, f, col) },
            _ => 'v: loop {
                for (j, z) in c.iter_mut().enumerate() {
                    if !z.avanzar::<T>(t, f) {
                        break 'v j;
                    }
                }
            },
        };
        {
            let mut g = sal.lock().unwrap();
            writeln!(g, "{}", linea(&c[j], T)).unwrap();
            g.flush().unwrap();
        }
        let z = &c[j];
        if !z.alto && z.i < z.meta {
            // Guardado parcial: la linea ya quedo escrita, sigue desde ahi.
            c[j] = Tramo {
                n: z.n, i: z.i, a: z.a, b: z.b, ini: (z.i, z.a, z.b),
                fin: z.meta.min(z.i + PARCIAL), meta: z.meta, ..Default::default()
            };
            continue;
        }
        match tomar() {
            Some(z) => c[j] = z,
            None => {
                c.swap_remove(j);
            }
        }
    }
}

/// uso: orbita ENTRADA SALIDA HILOS [sin-pasos] [escalar]
/// ENTRADA: lineas "n i0 a0 b0 i1". SALIDA: se le agregan lineas JSON, una
/// cada PARCIAL visitas; `cadena.py` comprueba que encajan una tras otra.
fn main() {
    let v: Vec<String> = std::env::args().collect();
    let cola: Vec<Tramo> = std::fs::read_to_string(&v[1]).unwrap().lines()
        .filter(|l| !l.trim().is_empty())
        .map(|l| {
            let x: Vec<u64> = l.split_whitespace().map(|p| p.parse().unwrap()).collect();
            Tramo {
                n: x[0] as usize, i: x[1], a: x[2] as I, b: x[3] as I,
                fin: x[4].min(x[1] + PARCIAL), meta: x[4],
                ini: (x[1], x[2] as I, x[3] as I), ..Default::default()
            }
        }).collect();
    let sal = Mutex::new(std::fs::OpenOptions::new().create(true).append(true).open(&v[2]).unwrap());
    let hilos: usize = v[3].parse().unwrap();
    let sin = v.iter().any(|x| x == "sin-pasos");
    let (t, f) = tablas();
    let col = (simd::disponible() && !v.iter().any(|x| x == "escalar"))
        .then(|| simd::Columnas::nueva(&t, &f));
    let sig = AtomicUsize::new(0);
    std::thread::scope(|e| {
        for _ in 0..hilos {
            e.spawn(|| if sin { trabajar::<false>(&cola, &sig, &sal, &t, &f, col.as_ref()) }
                       else { trabajar::<true>(&cola, &sig, &sal, &t, &f, col.as_ref()) });
        }
    });
}

#[cfg(test)]
mod tests {
    use super::*;

    /// Bloques contra visitas de una en una, desde estados al azar.
    #[test]
    fn bloques_iguales_a_reglas() {
        let (t, f) = tablas();
        let mut x = 88172645463325252u64;
        let mut azar = || { x ^= x << 13; x ^= x >> 7; x ^= x << 17; x };
        let mut n = [0u32; 2];
        for v in 0..400_000 {
            let bits = 30 + azar() % 20;
            let s = (1i64 << bits) + (azar() % (1 << bits)) as i64;
            let mut a = 4 + (azar() % (s as u64 - 8)) as i64;
            if v % 2 == 0 {
                // Cerca de un racional diadico: donde el margen importa.
                let d = 1 + azar() % 30;
                let c = (azar() % (1 << d)) as i128;
                a = ((c * s as i128) >> d) as i64 + (azar() % 4001) as i64 - 2000;
                if a < 4 || a > s - 4 { continue; }
            }
            let base = Tramo { a, b: s - a, fin: 36, ..Default::default() };
            for p in 0..2 {
                let mut z = base.clone();
                let ok = if p == 0 { z.bloque::<2, true>(&t, &f) }
                         else { s >= 1 << 42 && z.bloque::<3, true>(&t, &f) };
                if !ok { continue; }
                n[p] += 1;
                let mut y = base.clone();
                while y.i < z.i { assert!(y.suelta()); }
                assert_eq!((y.a, y.b, y.hi, y.lo), (z.a, z.b, z.hi, z.lo));
                assert!(y.cerca.is_empty());
            }
        }
        assert!(n[0] > 100_000 && n[1] > 50_000, "{n:?}");
    }

    /// AVX-512 contra escalar, incluidos los pasos y el inicio de la orbita.
    #[test]
    fn simd_igual_a_escalar() {
        if !simd::disponible() { return; }
        let (t, f) = tablas();
        let col = simd::Columnas::nueva(&t, &f);
        let mut v: Vec<Tramo> = (0..8u64).map(|n| {
            let s = (1i64 << (41 + n)) + 12345 * n as i64;
            let a = (s as f64 * (0.1234567 + 0.1 * n as f64)) as i64;
            Tramo { n: n as usize, a, b: s - a, fin: 20_000_000 + 1000 * n, ..Default::default() }
        }).collect();
        (v[0].a, v[0].b) = (2, 9);
        let mut w = v.clone();
        for x in w.iter_mut() { while x.avanzar::<true>(&t, &f) {} }
        let mut n = 0;
        while v.iter().any(|x| x.i < x.fin) {
            let j = unsafe { simd::correr::<true>(&mut v, &t, &f, &col) };
            if v[j].i == v[j].fin && v[j].hi | v[j].lo != 0 {
                let (x, y) = (&v[j], &w[v[j].n]);
                assert_eq!((x.i, x.a, x.b, x.hi, x.lo, &x.cerca), (y.i, y.a, y.b, y.hi, y.lo, &y.cerca));
                n += 1;
                // Reemplaza el carril terminado para que los demas sigan.
                v[j] = Tramo { n: 0, a: 1 << 45, b: 3 << 45, fin: 1 << 40, ..Default::default() };
            }
            if n == 8 { break; }
        }
        assert_eq!(n, 8);
    }

    #[test]
    fn decimal() {
        assert_eq!(dec(1, 0), "340282366920938463463374607431768211456");
        assert_eq!(dec(0, 0), "0");
    }
}
