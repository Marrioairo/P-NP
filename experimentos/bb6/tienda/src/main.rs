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
//! puede saltarse un alto. Si el margen falla se prueba K = 27 y despues regla
//! por regla. Q sale de coma flotante, pero r se calcula en enteros: si Q
//! estuviera mal, r quedaria fuera de [0, n) y el margen fallaria.
use std::io::Write;

const T: u32 = 9;
const K: u32 = 4 * T;
const K2: u32 = 3 * T;
const fn margen(k: u32) -> u64 { 16 << k }
const M: usize = (1 << T) - 1;

/// Efecto de T reglas dadas: si x = ideal + e y n = n0 + m antes, despues
/// x = ideal' + s*e + a*m + g y n = n0 + m + dn.
#[derive(Clone, Copy)]
struct E { g: i16, dn: i16, s: i16, a: i16 }

/// Indice: paridad de n (bit T) y T bits, 1 donde la regla pliega.
fn tabla() -> Vec<E> {
    (0..2usize << T).map(|i| {
        let par = (i >> T) as i16;
        let (mut g, mut dn, mut s, mut a) = (0i16, 0i16, 1i16, 0i16);
        for k in (0..T).rev() {
            if i >> k & 1 == 0 {
                (g, s, a, dn) = (2 * g + 2, 2 * s, 2 * a, dn + 1);
            } else {
                let imp = (par + dn) % 2;
                (g, s, a, dn) = (dn - 2 * g + 2 + imp, -2 * s, 1 - 2 * a, dn + 4 - imp);
            }
        }
        E { g, dn, s, a }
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

struct Motor { t: Vec<E> }

impl Motor {
    fn new() -> Self { Motor { t: tabla() } }

    /// Aplica un bloque de C = 36 o 27 reglas, o None si no hay margen.
    /// `inv` es 2^C / n, aproximado.
    #[inline(always)]
    fn bloque<const C: u32>(&self, s: St, inv: f64) -> Option<St> {
        let q = ((2 * s.x) as i64 as f64 * inv) as i64 as u64;
        let r = ((2 * s.x) << C).wrapping_sub(q.wrapping_mul(s.n));
        if r.wrapping_sub(margen(C)) > s.n - 2 * margen(C) { return None; }
        // Bit j de w: la regla con digito j pliega. La paridad de n es 0 tras
        // plegar y cambia al doblar, asi que en cada punto es la cantidad de
        // ceros desde el ultimo 1; el bit extra representa la inicial.
        let w = q ^ (q >> 1) | 1 << (C as u64 + (s.n & 1));
        let e = |j: u32| {
            let v = w >> (j * T);
            let par = (v >> T).trailing_zeros() as usize & 1;
            // El indice es menor que 2^(T+1), el largo de la tabla.
            unsafe { *self.t.get_unchecked(par << T | v as usize & M) }
        };
        // Compone dos tramos seguidos.
        let une = |p: [i64; 4], q: [i64; 4]| {
            [q[2] * p[0] + q[3] * p[1] + q[0], p[1] + q[1], p[2] * q[2], q[2] * p[3] + q[3]]
        };
        let l = |e: E| [e.g as i64, e.dn as i64, e.s as i64, e.a as i64];
        let alto = if C == K { une(l(e(3)), l(e(2))) } else { l(e(2)) };
        let [g, dn, ..] = une(alto, une(l(e(1)), l(e(0))));
        let f = 0u64.wrapping_sub(q & 1);
        let dx = (r ^ f).wrapping_sub(f).wrapping_add(s.n & f); // r, o n - r
        Some(St { x: (dx >> 1).wrapping_add(g as u64), n: s.n + dn as u64 })
    }
}

/// Llegadas cerca del centro: (regla, x, y, d) con y impar, x >= 16 y
/// |d| <= 16, donde d = y - (2x + 1); d = 0 seria el alto.
type Cerca = Vec<(u64, u64, u64, i64)>;

#[inline(always)]
fn anota(s: St, i: u64, cer: &mut Cerca) {
    let d = s.n.wrapping_sub(4 * s.x) as i64 - 1;
    if d.unsigned_abs() <= 16 && s.n % 2 == 1 && s.x >= 16 {
        cer.push((i, s.x, s.n - 2 * s.x, d));
    }
}

/// Avanza hasta la regla `fin`. Devuelve true si se detuvo.
fn correr(m: &Motor, s: &mut St, i: &mut u64, fin: u64, cer: &mut Cerca, sueltas: &mut u64) -> bool {
    let (e36, e27) = ((1u64 << K) as f64, (1u64 << K2) as f64);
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
            if let Some(z) = m.bloque::<K2>(*s, e27 / s.n as f64) {
                *s = z; *i += K2 as u64; anota(*s, *i, cer);
                continue;
            }
        }
        for _ in 0..12 {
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

/// tienda REGISTRO FIN CADA [X Y REGLA]
///
/// REGISTRO tiene una linea "regla x y" cada CADA reglas; se retoma desde la
/// ultima. Los casi-altos y el alto se anotan en REGISTRO.cerca.
fn main() {
    let v: Vec<String> = std::env::args().skip(1).collect();
    let num = |i: usize| v[i].parse::<u64>().unwrap();
    let (fin, cada) = (num(1), num(2));
    let previo = std::fs::read_to_string(&v[0]).unwrap_or_default();
    let ultima = previo[..previo.rfind('\n').map_or(0, |k| k + 1)].lines().last()
        .map(|l| l.split(' ').map(|c| c.parse().unwrap()).collect::<Vec<u64>>());
    let (x, y, mut i) = match ultima {
        Some(u) => (u[1], u[2], u[0]),
        None if v.len() > 5 => (num(3), num(4), num(5)),
        None => (1, 0, 0),
    };
    let mut s = St { x, n: 2 * x + y };
    let abre = |p: &str| std::fs::OpenOptions::new().append(true).create(true).open(p).unwrap();
    let mut reg = abre(&v[0]);
    let mut cerca = abre(&format!("{}.cerca", v[0]));
    if previo.is_empty() { writeln!(reg, "{i} {x} {y}").unwrap(); }
    let m = Motor::new();
    while i < fin {
        assert!(s.n < 1 << 52, "n deja de ser exacto en f64");
        let (mut cer, mut sue) = (Vec::new(), 0);
        let meta = ((i / cada + 1) * cada).min(fin);
        let alto = correr(&m, &mut s, &mut i, meta, &mut cer, &mut sue);
        let y = s.n - 2 * s.x;
        for (j, x, y, d) in cer { writeln!(cerca, "{j} {x} {y} {d}").unwrap(); }
        if alto {
            writeln!(cerca, "ALTO {i} {} {y}", s.x).unwrap();
            println!("ALTO en la regla {i}, B({}, {y})", s.x);
            return;
        }
        writeln!(reg, "{i} {} {y}", s.x).unwrap();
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
    fn bloque_27() { probar::<K2>() }
}
