//! Orbita de la maquina BB(6) 1RB1RF_0LC0RF_1RD1LC_---0LE_0RC1LF_1RA0LE.
//!
//! B(x, y) = 0^inf 1^(2x) F> 1^y 0^inf. Con n = 2x + y, una regla es
//!   4x <  n:            x' = 2x + 2,      n' = n + 1   (dobla)
//!   4x >= n, n par:     x' = n - 2x + 2,  n' = n + 4   (pliega)
//!   4x >= n, n impar:   x' = n - 2x + 3,  n' = n + 3   (pliega)
//! salvo cerca del centro, d = 4x - n = 2x - y: d = -1 SE DETIENE,
//! d = -2 -> B(2x+1, 0), d = 1 -> B(2, 4x-2).
//!
//! Bloques. Sin las constantes, z = 2x/n sigue el mapa tienda, y sus primeros
//! K digitos binarios b1 b2 ... dicen que hace cada regla: la k-esima dobla
//! si b_k = b_(k-1) (b_0 = 0) y pliega si no. Entonces, con
//! r = 2^K * 2x - Q*n (Q = los K digitos, 0 <= r < n), el resultado es
//!   2x_K = r + 2g  si b_K = 0,   2x_K = n - r + 2g  si b_K = 1,
//! donde g y n_K - n solo dependen de los digitos y de la paridad de n.
//!
//! Por que es exacto. Sea e_k el error de x tras k reglas (constantes que z no
//! ve). Una regla da |e_k| <= 2|e_(k-1)| + 4(k-1) + 3, luego e_0 = 0 y
//! |e_k| < 6 * 2^k. La regla k+1 compara 4x_k con n_k <= n + 4k. Si r esta a
//! 16*2^K o mas de 0 y de n, la distancia ideal de 4x_k a n es por lo menos
//! 32 * 2^k, y la real mas de 32*2^k - 24*2^k - 4k >= 4. Luego cada regla del
//! bloque es la que dicen los digitos y ninguna cae en |d| <= 3: el bloque no
//! puede saltarse un alto. Si el margen falla se prueba K = 24 y despues regla
//! por regla. Q sale de coma flotante, pero r se calcula en enteros: si Q
//! estuviera mal, r quedaria fuera de [0, n) y el margen fallaria.
use std::io::Write;

const T: u32 = 12;
const K: u32 = 3 * T;
const K2: u32 = 2 * T;
const fn margen(k: u32) -> u64 { 16 << k }

/// Un tramo de T reglas: paridad final, avance de n, y g.
#[derive(Clone, Copy, Default)]
struct E { g: i32, dn: i32 }

/// Indice: paridad de n (bit T+1), digito anterior (bit T), T digitos.
/// La paridad final es (paridad + dn) % 2.
fn tabla() -> Vec<E> {
    (0..4usize << T).map(|i| {
        let par = (i >> (T + 1)) as i64;
        let mut ant = i >> T & 1;
        // Si el digito anterior es 1, x esta reflejado: aqui solo importan
        // las constantes, que son las mismas para la palabra ya leida.
        let (mut g, mut dn) = (0i64, 0i64);
        for k in (0..T).rev() {
            let b = i >> k & 1;
            if b == ant { g = 2 * g + 2; dn += 1; }
            else if (par + dn) % 2 == 0 { g = dn - 2 * g + 2; dn += 4; }
            else { g = dn - 2 * g + 3; dn += 3; }
            ant = b;
        }
        E { g: g as i32, dn: dn as i32 }
    }).collect()
}

/// Coeficientes de un tramo aplicado a un error e y a un avance m previos:
/// x' = s*2^T*e + a*m + g. `s` es -1 si cambia la orientacion; `a` es el
/// numero (con signo) de veces que entra n.
fn coefs() -> Vec<(i32, i32)> {
    (0..2usize << T).map(|i| {
        let mut ant = i >> T & 1;
        let (mut s, mut a) = (1i64 << 0, 0i64);
        for k in (0..T).rev() {
            let b = i >> k & 1;
            if b == ant { s *= 2; a *= 2; } else { s *= -2; a = 1 - 2 * a; }
            ant = b;
        }
        (s as i32, a as i32)
    }).collect()
}

#[derive(Clone, Copy, PartialEq, Debug)]
struct St { x: u64, n: u64 }

/// Una regla; None es el alto.
fn regla(s: St) -> Option<St> {
    let St { x, n } = s;
    let d = 4 * x as i64 - n as i64;
    Some(match d {
        -1 => return None,
        -2 => St { x: 2 * x + 1, n: 4 * x + 2 },
        1 => St { x: 2, n: 4 * x + 2 },
        _ if d < 0 => St { x: 2 * x + 2, n: n + 1 },
        _ if n % 2 == 0 => St { x: n - 2 * x + 2, n: n + 4 },
        _ => St { x: n - 2 * x + 3, n: n + 3 },
    })
}

struct Motor { t: Vec<E>, c: Vec<(i32, i32)> }

impl Motor {
    fn new() -> Self { Motor { t: tabla(), c: coefs() } }

    /// Aplica un bloque de k = 36 o 24 reglas, o None si no hay margen.
    /// `inv` es 2^k / n, aproximado.
    #[inline(always)]
    fn bloque<const C: u32>(&self, s: St, inv: f64) -> Option<St> {
        const M: usize = (1 << T) - 1;
        let q = ((2 * s.x) as i64 as f64 * inv) as i64 as u64;
        let r = ((2 * s.x) << C).wrapping_sub(q.wrapping_mul(s.n));
        if r.wrapping_sub(margen(C)) > s.n - 2 * margen(C) { return None; }
        let (i1, i2, i3) = if C == K {
            ((q >> (2 * T)) as usize & M, (q >> T) as usize & (2 * M + 1), q as usize & (2 * M + 1))
        } else {
            (0, (q >> T) as usize & M, q as usize & (2 * M + 1))
        };
        let par = (s.n & 1) as i32;
        let e = |p: i32, i: usize| self.t[(((p & 1) as usize) << (T + 1) | i) & (4 * M + 3)];
        let e1 = if C == K { e(par, i1) } else { E::default() };
        let e2 = e(par + e1.dn, i2);
        let e3 = e(par + e1.dn + e2.dn, i3);
        let (c2, c3) = (self.c[i2 & (2 * M + 1)], self.c[i3 & (2 * M + 1)]);
        let m2 = (e1.dn + e2.dn) as i64;
        let g2 = c2.0 as i64 * e1.g as i64 + c2.1 as i64 * e1.dn as i64 + e2.g as i64;
        let g3 = c3.0 as i64 * g2 + c3.1 as i64 * m2 + e3.g as i64;
        let f = 0u64.wrapping_sub(q & 1);
        let dx = (r ^ f).wrapping_sub(f).wrapping_add(s.n & f); // r, o n - r
        Some(St { x: (dx >> 1).wrapping_add(g3 as u64), n: s.n + (m2 + e3.dn as i64) as u64 })
    }
}

/// Cuenta de llegadas cerca del centro: y impar, x >= 16, |y - (2x+1)| <= 16.
type Cerca = [u64; 33];

fn anota(s: St, i: u64, cer: &mut Cerca) {
    let dd = s.n as i64 - 4 * s.x as i64 - 1;
    if s.n % 2 == 1 && s.x >= 16 && dd.abs() <= 16 {
        cer[(dd + 16) as usize] += 1;
        if dd.abs() <= 4 { println!("cerca regla {i} B({}, {}) d {dd}", s.x, s.n - 2 * s.x); }
    }
}

/// Avanza hasta la regla `fin`. Devuelve true si se detuvo.
fn correr(m: &Motor, s: &mut St, i: &mut u64, fin: u64, cer: &mut Cerca, sueltas: &mut u64) -> bool {
    let (e36, e24) = ((1u64 << K) as f64, (1u64 << K2) as f64);
    while *i < fin {
        if s.n > 4 * margen(K) {
            // 2^K/n se divide una vez cada 64 bloques y entre tanto se corrige
            // a primer orden; el error relativo queda por debajo de 10^-18.
            'b: while *i + 64 * K as u64 <= fin {
                let (n0, inv0) = (s.n, e36 / s.n as f64);
                let pend = inv0 / n0 as f64;
                for _ in 0..64 {
                    let inv = (-((s.n - n0) as i64 as f64)).mul_add(pend, inv0);
                    match m.bloque::<K>(*s, inv) {
                        Some(z) => { *s = z; *i += K as u64; anota(*s, *i, cer); }
                        None => break 'b,
                    }
                }
            }
        }
        if s.n > 4 * margen(K2) && *i + K2 as u64 <= fin {
            if let Some(z) = m.bloque::<K2>(*s, e24 / s.n as f64) {
                *s = z; *i += K2 as u64; anota(*s, *i, cer);
                continue;
            }
        }
        for _ in 0..T {
            if *i >= fin { break; }
            *sueltas += 1;
            match regla(*s) {
                None => return true,
                Some(z) => { *s = z; *i += 1; anota(*s, *i, cer); }
            }
        }
    }
    false
}

fn main() {
    let v: Vec<u64> = std::env::args().skip(1).map(|a| a.parse().unwrap()).collect();
    // tienda REGLAS CADA [X Y I]
    let (fin, cada) = (v[0], v[1]);
    let (mut s, mut i) = if v.len() > 4 { (St { x: v[2], n: 2 * v[2] + v[3] }, v[4]) } else { (St { x: 1, n: 2 }, 0) };
    let m = Motor::new();
    let (mut cer, mut sue) = ([0; 33], 0);
    let t = std::time::Instant::now();
    while i < fin {
        let meta = ((i / cada + 1) * cada).min(fin);
        let alto = correr(&m, &mut s, &mut i, meta, &mut cer, &mut sue);
        let y = s.n - 2 * s.x;
        if alto { println!("ALTO en la regla {i} desde B({}, {y})", s.x); return; }
        println!("regla {i} B({}, {y}) sueltas {sue} {:.1}s cerca {:?}", s.x, t.elapsed().as_secs_f64(), cer);
        std::io::stdout().flush().unwrap();
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    /// Bloques al azar, la mitad pegados al borde del margen.
    fn probar<const C: u32>() {
        let m = Motor::new();
        let (mut sem, mut ok) = (1u64, 0);
        let mut az = || { sem ^= sem << 13; sem ^= sem >> 7; sem ^= sem << 17; sem };
        for j in 0..1_000_000u32 {
            let n = 4 * margen(C) + (az() >> 4) % (margen(C) << (j % 8));
            let mut x = az() % (n / 2);
            if j % 2 == 0 {
                let q = az() >> (64 - C);
                x = ((q as u128 * n as u128) >> (C + 1)) as u64 + az() % 40;
            }
            if 2 * x > n { continue; }
            let s = St { x, n };
            if let Some(z) = m.bloque::<C>(s, (1u64 << C) as f64 / n as f64) {
                let mut w = s;
                for _ in 0..C {
                    assert!((4 * w.x as i64 - w.n as i64).abs() > 3);
                    w = regla(w).unwrap();
                }
                assert_eq!(w, z, "{s:?}");
                ok += 1;
            }
        }
        assert!(ok > 500_000, "{ok}");
    }
    #[test]
    fn bloque_36() { probar::<K>() }
    #[test]
    fn bloque_24() { probar::<K2>() }
}
